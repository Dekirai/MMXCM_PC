// Replacement sound effects (sound_pack, sound_folder): the player's own files play instead of the
// game's sound effects.
//
// A file in the folder is named by the number of the sound it replaces (180.wav, 180.ogg,
// "180 menu cursor.flac": Ogg Vorbis, FLAC, WAV or MP3). The number is the sample's id in the game's
// sound bank, 2 to 516 in the bank that is always loaded (a_core); the samples of another bank count
// from 1000 times the bank's number, so no number means two sounds.
//
// The file takes the place of the voice's samples inside the mixer (dsp_ax.h AxSound): it starts,
// stops and loops with them and keeps the game's volume, position and reverb. The game's own sample
// goes on unheard, so the game runs as without the option. A file that is longer than a sample that
// plays once goes on after it, unless the game stops the sound (dsp_ax.h, the tails).
//
// The files are decoded into memory on a thread of their own. A file that is too long, too large or
// cannot be read is named in mmxcm.log and the game's sound plays.
#pragma once

#include "common/types.h"

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace sound_pack {

// After the settings were read. Automated runs never load a folder unless --sound-pack names one.
void init();
// Reads the folder again (Rescan, the option switched on or off).
void rescan();
std::filesystem::path folder();
// "12 sounds replaced", "Off", "No folder ..." for the settings menu.
std::string status();

// ---- the sound driver's side (game/snd/sound_pack_manual.cpp)

using Pcm = std::shared_ptr<const std::vector<s16>>;  // mono at the DSP's rate, never empty

// The sound `number` starts on a voice whose parameter block is `pb` (dsp_ax.h kAxPbWords words);
// `samples`: its length, `loops`: it repeats until the game stops it. Returns the file that plays
// instead, or null.
Pcm start(int number, const u16* pb, u32 samples, bool loops);

// ---- the list of the sounds heard last (settings menu)

struct Heard {
    int number = 0;
    float seconds = 0.0f;  // the length of the game's sample
    bool loops = false;
    std::string file;      // the file in use now, empty: none
};
// The newest first, each sound once.
std::vector<Heard> last_sounds();
// Plays the sound again (its file, or the game's sample) over the paused game.
void play_again(int number);

// Test switches, between two frames: --test-sound-pack.
void frame();

}  // namespace sound_pack
