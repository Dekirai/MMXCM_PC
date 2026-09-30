// Temporary stand-ins for modules that are not reconstructed yet. Each one
// keeps the calling task flow working (children report completion).
#include "game/game.h"

#include "common/log.h"
#include "game/mdlware.h"
#include "game/sound.h"
#include "game/gimmick.h"
#include "game/subsystems.h"
#include "game/script.h"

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
void Se_Off(s32, s32) {}
void Se_Off_Grp(s32) {}
void Se_PanChange(s32, s32, void*) {}
void Se_Change(s32, s32, s32, s32, s32) {}
void Se_Master_Vol(s32) {}
void Stream_Stop_All() {}
void Stream_Start(s32) {}
void Stream_FadeOut_Stereo(s32) {}
void make_config(task_st* parent) { completing_child(parent, 1); }
void haken_status_init() {}
void heya_status_init() {}
void Set_Stream_Status(s32) {}
s32 Check_Stream_Status(s32) { return 0; }

// Parent tasks wait for child_done; these finish immediately.
namespace {
void done_task(task_st* t, const char* what) {
    log_once("%s: not implemented yet", what);
    t->parent->child_done = 1;
    kill_task(t);
}
}  // namespace
void s_title(task_st* t) { g_gameMode = 4; done_task(t, "s_title"); }
void s_result(task_st* t) { g_gameMode = 0; done_task(t, "s_result"); }
void thankyou(task_st* t) { g_gameMode = 0; done_task(t, "thankyou"); }
void mdemo(task_st* t) { g_gameMode = 0; done_task(t, "mdemo"); }
void staff(task_st* t) { g_gameMode = 2; done_task(t, "staff"); }
void gameover(task_st* t) { g_gameMode = 11; done_task(t, "gameover"); }
void make_demo(task_st* parent) {
    log_once("demo: not implemented yet");
    g_gameMode = 7;
    g_gameMode2 = 0x010041;
    completing_child(parent, 1);
}
void disp_loading() {}
void make_demoview(task_st* parent) { log_once("demoview: not implemented yet"); completing_child(parent, 1); }
void check_target_data(s32) {}
void make_worldmap(task_st* parent) { log_once("worldmap: not implemented yet"); completing_child(parent, 1); }
void clear_minimap_tbl() {}
void minimap_flag_on(s16) {}
void last_door_flg_clear() {}
void make_minimap(task_st*) {}
void make_blockmap(task_st* parent) { completing_child(parent, 1); G<s32>(0x804A2070) = 0; }
void make_lockon(task_st*) {}
void make_stage_name(task_st*) {}
void make_cockpit(task_st* parent) { (void)parent; G<s32>(0x804A2070) = 0; }
void make_dbgwin(task_st*) {}
void make_efc(s16, MATRIX*, s32, s32, task_st*, f32, f32, f32, f32) {}
void init_particle(task_st*, u32) {}
void make_muffler(task_st*) {}
void disp_scl_mdl(u8*, s16) {}
void set_hakensaki(s32) {}
void init_gbaradar_status() {}
void b_pl_recover_bed() {}
s32 b_get_range(s32 range) { return range; }
void make_conline(task_st* parent) { completing_child(parent, 1); }
void make_trans(u8*, task_st*) {}
void make_npc0(u8*, task_st*) {}
void make_gadget(u8*, task_st*) {}
void clear_texscroll() {}
void make_texscroll(u8*, task_st*) {}
void make_part_effect(u8*, task_st*) {}
void disp_stage_name(f32, f32, f32, f32, s16) {}
s32 item_add(s32) { return 1; }
void entry_gba_item(f32, f32) {}
void remove_minimap_tbl(u8*) {}
void entry_minimap_tbl(u8*) {}
void last_door_flg_on() {}
void entry_lockon(s16*, f32*, f32*, f32*, s32*) {}
void disp_sprite_custom3(POLY_DIRECT*, s16, s16, s16, s16, s16, s16, s16, u32, s16) {}
void set_string_num(s32, s32) {}
void make_eparts(s16, f32, f32, f32, f32, MATRIX*, s32*, void*, task_st*) {}
void make_npc_face(s16, u64, s8*, u32, task_st* parent) { completing_child(parent, 1); }
void make_particle(s16, f32, f32, f32, f32, MATRIX*, s32*, void*, task_st*) {}
void make_vender_sys(s32, task_st* parent, u8*) { completing_child(parent, 1); }
s32 vender_flag_check(u32*, s32, s32) { return 1; }
void pl_add(s32) {}
void pl_del(s32) {}
void disp_wire_chr(f32, f32, s16) {}
void minimap_flag_on2(s16, s16) {}
void make_help(task_st* parent, s32, s32) { completing_child(parent, 1); }
void set_metto(s32) {}
void make_shop(task_st* parent, s16, s16) { completing_child(parent, 1); }
void last_door_flg_seton(s32) {}
void dv_flag_on(u32*, s16, s16) {}
s32 dv_check_flag(u32*, s16, s16) { return 0; }
void make_terminal(task_st* parent) { completing_child(parent, 1); }
void make_rackfile(task_st* parent) { completing_child(parent, 1); }
void make_poster(task_st* parent) { completing_child(parent, 1); }
void make_haken(task_st* parent) { completing_child(parent, 1); }
void make_figure(task_st* parent) { completing_child(parent, 1); }
void make_design(task_st* parent) { completing_child(parent, 1); }
void make_bgmplayer(task_st* parent) { completing_child(parent, 1); }
