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
void make_movie(task_st* parent, s32) {
    log_once("movie: not implemented yet");
    completing_child(parent, 2);
}
void movie_stop() {}
void movie_close() {}
void do_anten() {}

// Parent tasks wait for child_done; these finish immediately.
namespace {
void done_task(task_st* t, const char* what) {
    log_once("%s: not implemented yet", what);
    t->parent->child_done = 1;
    kill_task(t);
}
}  // namespace
void make_lockon(task_st*) {}
void make_stage_name(task_st*) {}
void make_dbgwin(task_st*) {}
void entry_lockon(s16*, f32*, f32*, f32*, s32*) {}

// Helpers for the generated placeholders in stubs_auto.cpp.
void stub_log(const char* name) { log_once("%s: not implemented yet", name); }
void stub_complete(task_st* parent) {
    if (parent) completing_child(parent, 1);
}
void log_missing_function(u32 address) { log_once("call to unported function at %08X", address); }
