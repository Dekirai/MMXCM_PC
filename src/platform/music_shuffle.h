// Music shuffle (music_shuffle, music_shuffle_seed): the areas, the normal battles and the boss
// battles play another song of the game than their own. An audio setting: it changes no other part
// of the game, no save and no code.
//
// The game goes on as if it played its own song: the song number it keeps (0x805AC4FA), the volume
// and every start, stop and fade are its own. Only the two stream files of a song are taken from
// another entry of the BGM table (slib Stream_Load_Task_Stereo), and a music pack is asked for the
// file of that song. One drawing (kept by its seed) gives each of the 29 songs of the areas and
// battles another one, so every place that shares a song in the game shares the drawn one: "the same
// song goes on" between two areas, into an event battle and back from a menu as in the game.
//
// The songs are drawn from three pools, areas among area songs, normal battles among battle songs,
// boss battles among boss songs, only full songs that loop (no jingles, silence, short menu loops, nor
// the songs written for one scene), and no song is drawn twice.
//
// A start keeps the original song where the caller says so (next_start): the cut scenes, the title
// screen, the escape countdown and the songs chosen in the Sky Room's music list. Every other song the
// game starts by itself (results, chapter title, game over, staff roll, saving, dispatches) is in no
// pool and stays as it is anyway.
#pragma once

#include "common/types.h"

#include <string>

namespace music_shuffle {

enum class Start {
    Place,     // an area or a battle: may be shuffled (any start whose caller says nothing)
    Original,  // the game's own song
    Keep,      // as this song was started before (it comes back after the save screen)
};

// ---- the hooks of the game code (game/snd/music_shuffle_manual.cpp for the generated modules)

// Before Stream_Start: what the next start is.
void next_start(Start kind);
// Stream_Start(song).
void started(int song);
// Stream_FadeOut_Stereo: the game ends the music.
void fade_out();
// Stream_Load_Task_Stereo: the game asks for the song it plays already. True when it plays from
// another file than it should now (another drawing, or a scene with the area's own song), so it has to
// load it again.
bool must_reload(int song);
// Stream_Load_Task_Stereo opens the stream files: the BGM table entry whose files `song` plays.
int load(int song);

// The song heard while the game plays `song` (music packs).
int heard(int song);

// ---- settings

// After the settings were read and the DOL is loaded: a seed for a shuffle switched on without one.
void init();
// Draws again: a new seed that gives every place another song than now.
void shuffle_again();
// "song 008 (s09) instead of 005 (s06)" while another song than the place's own plays, else an empty string.
std::string now_playing();

// Every frame after the game's tasks (game_main): after a change of the settings the song that plays fades
// out and starts from its new file. The game's own starts, stops and fades end such a change.
void change_song();
// Between two frames (host_frame): the test switch --test-music-shuffle.
void frame();

// --list-music-shuffle SEED: every place that starts a song, with the song drawn for it.
int list_command(int seed);

}  // namespace music_shuffle
