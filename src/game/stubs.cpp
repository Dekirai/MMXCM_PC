// Temporary stand-ins for modules that are not reconstructed yet. Each one
// keeps the calling task flow working (children report completion).
#include "game/game.h"

#include "common/log.h"
#include "game/mdlware.h"
#include "game/sound.h"
#include "game/subsystems.h"

namespace {
void finish_child(task_st* t) {
    t->parent->child_done = t->at<s32>(32);
    kill_task(t);
}
task_st* completing_child(task_st* parent, s32 value) {
    task_st* t = make_task(finish_child, parent, parent->prio + 1);
    t->at<s32>(32) = value;
    return t;
}
}  // namespace

void init_card() {}
void make_memcard(u32 mode, task_st* parent) {
    log_once("memcard: not implemented yet (mode %u)", mode);
    completing_child(parent, 1);
}
void init_gbaradar() {}
void gbaradar() {}
void load_gba_image(s8* state) { *state = 2; }
void init_minimap() {}
void battle_status_init() {}
void make_battle(task_st* parent) { completing_child(parent, 1); }
void make_play(task_st* parent) { completing_child(parent, 1); }
void make_gamemain(task_st* parent) { log_once("gamemain: not implemented yet"); (void)parent; }
void make_movie(task_st* parent, s32) {
    log_once("movie: not implemented yet");
    completing_child(parent, 2);
}
void movie_stop() {}
void movie_close() {}
void lens_flare() {}
void do_anten() {}

void get_ts_offset(s16, f32* u, f32* v) {
    *u = 0.0f;
    *v = 0.0f;
}
void get_ta_offset(s16, s16* frame) { *frame = 0; }

// slib
void SoundInit() {}
void Sound_OutputMode(s32) {}
void set_pool(u8*, u32) {}
void set_proj(u8*, u32) {}
void set_sdir(u8*, u32) {}
void set_sdt(u8*, u32) {}
void set_samp(u8*, u32, const char*) {}
u16 Serch_PushARAM() { return 1; }
void Se_Pop() {}
s32 Se_On(s32, s32, void*) { return -1; }
void Se_Off(s32) {}
void Se_Off_Grp(s32) {}
void Se_PanChange(s32, s32) {}
void Se_Change(s32, s32, s32) {}
void Se_Master_Vol(s32) {}
void Stream_Stop_All() {}
void Stream_Start(s32) {}
void Stream_FadeOut_Stereo(s32) {}
void make_config(task_st* parent) { completing_child(parent, 1); }
void haken_status_init() {}
void heya_status_init() {}
void Set_Stream_Status(s32) {}
s32 Check_Stream_Status(s32) { return 0; }
