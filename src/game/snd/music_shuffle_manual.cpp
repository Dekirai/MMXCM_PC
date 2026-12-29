// The game side of the music shuffle (platform/music_shuffle.h): the calls in Stream_Start
// (sound_test.cpp), Stream_Load_Task_Stereo and Stream_FadeOut_Stereo (slib.cpp) and before the starts
// that keep their song.
#include "game/snd/snd.h"
#include "platform/music_shuffle.h"

void music_start_original() { music_shuffle::next_start(music_shuffle::Start::Original); }
void music_start_again() { music_shuffle::next_start(music_shuffle::Start::Keep); }
void music_start(s16 song) { music_shuffle::started(song); }
void music_fade_out() { music_shuffle::fade_out(); }
bool music_other_file(s16 song) { return music_shuffle::must_reload(song); }
s32 music_file(s16 song) { return music_shuffle::load(song); }
