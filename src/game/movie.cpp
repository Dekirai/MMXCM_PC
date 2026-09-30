// Movie playback task (movie.o) and its draw command (Mdlware.o). The player
// itself is the platform's THP player (platform/movie.h).
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/subsystems.h"
#include "platform/movie.h"

namespace {
// Movie table: {disc path, start frame offset, volume} per movie.
constexpr u32 kMovieTable = 0x80311138;
// GXRenderModeObj the movie is centred in (fbWidth at +4, efbHeight at +6).
constexpr u32 kRenderMode = 0x8028BF68;

MMX_BSS(s32, g_movieSkipFrame, 0x805ABD70);

u32 movie_entry(const task_st* t, int word) { return mem<u32>(kMovieTable + 4 * (3 * t->at<s32>(76) + word)); }
}  // namespace

// 800240A8 draw_movie__FP6cmd_st
void draw_movie(cmd_st* c) {
    if (!c->at<u32>(8)) {
        movie_draw_done();
        return;
    }
    set_render_state(1);
    set_render_state(17);
    set_render_state(10);
    mem<s32>(c->at<u32>(28)) = movie_write(reinterpret_cast<void*>(static_cast<std::uintptr_t>(c->at<u32>(8))),
                                           c->at<s32>(12), c->at<s32>(16), c->at<s32>(20), c->at<s32>(24));
    movie_draw_done();
    set_render_state(11);
    set_render_state(10);
    set_texel_offset(0.1f, 0.1f);
    set_texel_offset(0.0f, 0.0f);
    set_render_state(16);
    set_render_state(14);
}

// 80024158 disp_movie__FP16_GXRenderModeObjiiiiPi
void disp_movie(u32 renderMode, s32 x, s32 y, s32 w, s32 h, s32* frameOut) {
    cmd_st* c = alloc_cmd();
    c->func = draw_movie;
    c->at<u32>(8) = renderMode;
    c->at<s32>(12) = x;
    c->at<s32>(16) = y;
    c->at<s32>(20) = w;
    c->at<s32>(24) = h;
    c->at<u32>(28) = addr(frameOut);
    entry_cmd(c, 22);
}

namespace {
void disp(task_st* t, bool withMode) {
    disp_movie(withMode ? t->at<u32>(72) : 0, t->at<s32>(44), t->at<s32>(48), t->at<s32>(56), t->at<s32>(60),
               &t->at<s32>(64));
}
}  // namespace

// 8009C58C movie__FP7task_st
void movie(task_st* t) {
    if (g_movieSkipFrame) {
        g_movieSkipFrame = 0;
        return;
    }
    switch (t->mode) {
    case 0:
        set_fade_in_fast();
        ++t->mode;
        break;
    case 1:
        if (!check_fade()) ++t->mode;
        break;
    case 2:
        t->at<u32>(72) = kRenderMode;
        movie_init();
        ++t->mode;
        break;
    case 3:
        movie_open(ptr<const char>(movie_entry(t, 0)));
        ++t->mode;
        break;
    case 4:
        if (movie_open_check()) {
            disp(t, false);
            ++t->mode;
        }
        break;
    case 5: {
        u32 w = 0, h = 0;
        movie_get_video_info(&w, &h);
        t->at<u32>(56) = w;
        t->at<u32>(60) = h;
        t->at<u32>(68) = movie_get_audio_info();
        t->at<s32>(44) = (static_cast<s32>(mem<u16>(t->at<u32>(72) + 4)) - t->at<s32>(56)) / 2;
        t->at<s32>(48) = (static_cast<s32>(mem<u16>(t->at<u32>(72) + 6)) - t->at<s32>(60)) / 2;
        t->at<s32>(40) = movie_get_need_memory();
        u8* buffer = alloc_arc_memory(g_gameMode == 3 ? 2 : 1, t->at<s32>(40));
        t->at<u32>(52) = addr(buffer);
        if (!buffer) OSPanic("movie.cpp", 111, "cannot allocate");
        movie_set_buffer(buffer);
        movie_kick(static_cast<s32>(movie_entry(t, 1)), 0, t->at<s32>(68),
                   g_bgmVolume * static_cast<s32>(movie_entry(t, 2)) / 100);
        disp(t, false);
        ++t->mode;
        break;
    }
    case 6:
        disp(t, true);
        if (t->parent->child_done == 1) {
            set_fade_out_fast();
            t->mode = 100;
        } else if (movie_get_status() == MOVIE_PLAYED) {
            movie_stop();
            movie_close();
            set_fade_out_fast();
            t->mode = 50;
        }
        break;
    case 50:
        if (!check_fade()) {
            t->parent->child_done = 2;
            kill_task(t);
        }
        break;
    case 100:
        disp(t, true);
        if (movie_get_status() == MOVIE_PLAYED) {
            movie_stop();
            movie_close();
            t->mode = 50;
        } else if (!check_fade()) {
            movie_stop();
            movie_close();
            t->parent->child_done = 2;
            kill_task(t);
        }
        break;
    default: break;
    }
}

// 8009C53C make_movie__FP7task_sti
task_st* make_movie(task_st* parent, s32 which) {
    task_st* t = make_task(movie, parent, parent->prio + 1);
    t->at<s32>(76) = which;
    t->mode = 0;
    return t;
}
