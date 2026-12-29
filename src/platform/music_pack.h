// Music packs: the player's own files that play instead of the game's music (music_pack,
// music_folder). The game plays its music as streams of the BGM table (slib Stream_*_Stereo: the
// table at 0x803D48F0, a song id is its index). A file in the folder named by a song id (013.ogg)
// or by the stream's name (zako_battle.ogg) replaces that song: the game still plays its stream
// (so it runs exactly as without the pack) but muted, and the file plays with that stream's volume
// at every moment, so it starts, fades, stops and pauses where the original does and follows the
// game's own music volume option. Formats: Ogg Vorbis, FLAC, WAV, MP3 (miniaudio and stb_vorbis in
// third_party/). An optional <name>.txt sets the loop (comments after ; or #):
//     loop_start = 441000      ; samples of the file, or seconds: 10.0s (or 10.0)
//     loop_end = 5292000       ; default: the end of the file
//     loop = off               ; play once (default on: the whole file loops)
//     volume = 80              ; percent
// Nothing is ever loaded in automated runs, unless --music-pack DIR names a folder.
#pragma once

#include "common/types.h"

#include <filesystem>
#include <string>

struct AxTap;

namespace music_pack {

// After the DOL is loaded: reads the folder.
void init();
// music_pack or music_folder changed (settings menu, Open, Rescan): reads the folder again. A
// replacement that plays goes on if its song keeps the same file.
void rescan();
// The folder in use, the number of song ids that have a file, and a status line (settings menu).
std::filesystem::path folder();
int song_count();
std::string status();

// One 5 ms block of the game's sound (snd_manual.cpp salCtrlDsp), on the game thread:
// `song` (the BGM table entry the game plays, -1: none) has a file to play instead.
bool replaces(int song);
// Mixes the file of `song` into `stereo` (interleaved PCM16, `frames` frames at the DSP's rate):
// `instance` names the game's stream (a new one starts the file again; the file is read and its
// decoder opened on a thread of its own, the muted stream plays on meanwhile; automated runs open
// it at once), `left` / `right` are the muted stream voices whose volumes the file takes, `gain`
// the music volume (1 = as the game's).
void mix(int song, u32 instance, const AxTap& left, const AxTap& right, float gain, s16* stereo, int frames);
// No replaced song plays: the file in use closes.
void idle();

// The song ids with their stream names and where the game plays them, as a text file (settings menu: kListFile in
// the folder; the folder scan reads a .txt only beside a music file of the same name). False: not written.
inline constexpr const char* kListFile = "music_list.txt";
bool write_list(const std::filesystem::path& file);
// --list-music [FILE]: prints that list, or writes it to FILE.
int list_command(const std::string& file);

}  // namespace music_pack
