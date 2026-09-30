// THP movie player: native replacement of the game's movie library
// (movie.a / THPPlayer). Video frames are Motion-JPEG, audio is DSP ADPCM.
#pragma once

#include "common/types.h"

// Player states as THPPlayerGetState reports them.
enum MovieState { MOVIE_STOP = 0, MOVIE_PREPARE = 1, MOVIE_PLAY = 2, MOVIE_PLAYED = 3, MOVIE_ERROR = 4 };

s32 movie_init();
// Opens the file (the original does this on a thread; movie_open_check
// reports completion).
s32 movie_open(const char* discPath);
s32 movie_open_check();
s32 movie_get_video_info(u32* width, u32* height);
// Audio track to play (a random one when the file has several).
u32 movie_get_audio_info();
s32 movie_get_need_memory();
s32 movie_set_buffer(u8* buffer);
// Starts playback at `offset` frames; `loop` repeats; volume 0..127.
s32 movie_kick(s32 offset, s32 loop, s32 audioTrack, s32 volume);
s32 movie_get_status();
s32 movie_stop();
s32 movie_close();
// Draws the current frame into the EFB rectangle; returns its number or -1.
s32 movie_write(void* renderMode, s32 x, s32 y, s32 w, s32 h);
void movie_draw_done();
