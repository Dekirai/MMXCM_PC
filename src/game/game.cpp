// game.o: game flow task (logo -> title -> game main), event flags.
#include "game/game.h"

#include "game/mdlware.h"
#include "game/sound.h"
#include "game/subsystems.h"
#include "game/field.h"
#include "game/battle/battle.h"
#include "game/menu/menu_manual.h"
#include "platform/axl_forms.h"
#include "platform/bossrush.h"
#include "platform/challenge.h"
#include "platform/host.h"
#include "platform/leave_game.h"
#include "platform/new_game_plus.h"
#include "platform/party_options.h"
#include "platform/quicksave.h"
#include "platform/equip_sets.h"
#include "platform/randomizer.h"
#include "platform/run_code.h"

s32 check_flag(s16 flag) { return (g_flags[flag / 32] & (1u << (flag % 32))) != 0; }
void flag_off(s16 flag) { g_flags[flag / 32] &= ~(1u << (flag % 32)); }
void flag_on(s16 flag) { g_flags[flag / 32] |= 1u << (flag % 32); }

namespace {
void logo(task_st* t) {
    s8 m = t->mode;
    if (m == 1) {
        if (!arc_sync(0)) {
            set_fade_in();
            t->at<s32>(32) = 0;
            t->mode = 2;
        }
    } else if (m >= 1) {
        if (m == 3) {
            if (!check_fade()) {
                g_word3910 = 0;
                t->parent->child_done = 1;
                kill_task(t);
                return;
            }
        } else if (m < 3) {
            if (t->at<s32>(32)++ == 99 || (g_pad[0].trig & BTN_START)) {
                set_fade_out();
                ++t->mode;
            }
        }
    } else if (m == -1) {
        if (t->at<s32>(32)++ == 59) ++t->mode;
    } else if (m >= -1) {
        load_arc(19);
        ++t->mode;
    }
    auto* v = static_cast<POLY_DIRECT*>(alloc_coord_buf(96));
    v[0] = {0.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f};
    v[1] = {640.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f};
    v[2] = {0.0f, 448.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f};
    v[3] = {640.0f, 448.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 1.0f};
    if (t->mode >= 2) {
        disp_free_sprite(v, 1, name2id("cap_logo"), 17, -1);
        if (g_word3910) print_dfont(32, 424, make_str("%s", g_serial), 0xC0A0A0FFu, 17, 2);
    }
}
}  // namespace

void game_task(task_st* t) {
    if (t->mode < 4) {
        g_word390C = 0;
        if (g_resetRequest) {
            g_gameMode2 = 0;
            set_fade_out();
            t->mode = 5;
        }
    }
    switch (t->mode) {
    case 0:
        if (g_gameMode2 == -2) {
            t->child_done = 0;
            task_st* c = make_task(title_task, t, 0x23000000u);
            c->at<s16>(42) = 0;
            c->at<s16>(44) = 0;
            c->at<s32>(32) = 0;
            c->at<s32>(36) = 0;
            c->mode = -2;
            t->mode = 3;
        } else {
            t->child_done = 0;
            task_st* c = make_task(logo, t, 0x22000000u);
            c->mode = 0;
            c->at<s32>(32) = 0;
            c->mode = -1;
            ++t->mode;
        }
        break;
    case 1:
        if (t->child_done) {
            t->child_done = 0;
            make_movie(t, 0);
            ++t->mode;
        }
        break;
    case 2:
        if ((g_pad[0].trig & BTN_START) && !t->child_done) t->child_done = 1;
        if (t->child_done == 2) {
            t->child_done = 0;
            task_st* c = make_task(title_task, t, 0x23000000u);
            c->at<s16>(42) = 0;
            c->at<s16>(44) = 0;
            c->at<s32>(32) = 0;
            c->at<s32>(36) = 0;
            c->mode = -2;
            ++t->mode;
        }
        break;
    case 3:
        if (t->child_done == 2) {
            t->child_done = 0;
            make_gamemain(t);
            ++t->mode;
        } else if (t->child_done == 1) {
            t->mode = 0;
        }
        break;
    case 4:
        if (t->child_done) t->mode = 0;
        break;
    case 5:
        if (!check_fade()) {
            ex_kill_task(0x21000000u, 0x2F000000u);
            ex_kill_task(0x20000001u, 0x20000001u);
            Stream_Stop_All();
            vibration_stop();
            DVDCancelAll();
            Se_Off_Grp(-1);
            while (static_cast<s16>(Serch_PushARAM()) != 1) Se_Pop();
            movie_stop();
            movie_close();
            t->mode = 0;
        }
        break;
    default: break;
    }
}

// ------------------------------------------------------------------ title

namespace {
constexpr s16 kTitleExitRow = 3;  // port: "Exit game" below New Game, Load Game and Options (HostConfig::titleExit)
s16 title_last_row() { return host_config().titleExit ? kTitleExitRow : 2; }

void title_layer(const char* tex, s16 y) {
    auto* v = static_cast<POLY_DIRECT*>(alloc_coord_buf(96));
    f32 y0 = static_cast<f32>(y), y1 = static_cast<f32>(y + 448);
    v[0] = {0.0f, y0, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f};
    v[1] = {640.0f, y0, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f};
    v[2] = {0.0f, y1, 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f};
    v[3] = {640.0f, y1, 0.0f, 0xFFFFFFFFu, 1.0f, 1.0f};
    disp_free_sprite(v, 1, name2id(tex), 17, -1);
}

void title_draw(task_st* t) {
    s8 m = t->mode;
    if (m == 7 || m == 11) return;
    s16& scrollA = t->ref<s16>(42);
    s16& scrollB = t->ref<s16>(44);
    scrollA = static_cast<s16>(scrollA - 4);
    if (scrollA <= -672) scrollA = static_cast<s16>(scrollA + 672);
    scrollB = static_cast<s16>(scrollB + 3);
    if (scrollB >= 672) scrollB = static_cast<s16>(scrollB - 672);
    title_layer("title_0", 0);
    title_layer("title_b", 0);
    title_layer("title_b1", scrollA);
    title_layer("title_b1", static_cast<s16>(scrollA + 672));
    title_layer("title_b2", scrollB);
    title_layer("title_b2", static_cast<s16>(scrollB - 672));
    s32 n = t->at<s32>(36)++;
    s32 pulse = static_cast<s8>(gc<u8>(0x8024BC00)[n % 80]);
    u32 level = static_cast<u32>(255 - 4 * pulse);
    u32 bright = (level << 8) | (level << 24) | (level << 16) | 0xFF;
    s16 dxStart = 0, dxNew = 0, dxLoad = 0, dxOpt = 0;
    if (g_language == 1) {
        dxStart = -35;
        dxNew = -40;
        dxLoad = -50;
    } else if (g_language == 2) {
        dxStart = -15;
        dxNew = -12;
        dxLoad = -8;
        dxOpt = -7;
    }
    s16 sel = t->at<s16>(40);
    if (t->mode == kTitleModeChallenges || t->mode == kTitleModeLeave) {
        // port: a window covers the menu (challenge_select_manual.cpp, leave_game_manual.cpp draw it)
    } else if (t->mode >= 3) {
        const s16 up = host_config().titleExit ? kTitleExitUp : 0;  // port: room for the fourth entry
        const s16 yNew = static_cast<s16>(312 - up), yLoad = static_cast<s16>(340 - up), yOpt = static_cast<s16>(368 - up);
        if (sel)
            disp_sprite(static_cast<s16>(dxNew + 249), yNew, 66, 0x808080FFu, 17, 2, nullptr);
        else
            disp_sprite(static_cast<s16>(dxNew + 249), yNew, 66, bright, 18, 2, nullptr);
        if (sel == 1)
            disp_sprite(static_cast<s16>(dxLoad + 247), yLoad, 67, bright, 18, 2, nullptr);
        else
            disp_sprite(static_cast<s16>(dxLoad + 247), yLoad, 67, 0x808080FFu, 17, 2, nullptr);
        if (sel == 2)
            disp_sprite(static_cast<s16>(dxOpt + 264), yOpt, 68, bright, 18, 2, nullptr);
        else
            disp_sprite(static_cast<s16>(dxOpt + 264), yOpt, 68, 0x808080FFu, 17, 2, nullptr);
        if (up) leave_game_title_entry(static_cast<s16>(396 - up), sel == kTitleExitRow ? level : 0x80);  // port
    } else {
        disp_sprite(static_cast<s16>(dxStart + 240), 320, 70, bright, 17, 2, nullptr);
    }
}

void start_new_game() {
    Se_On(0, 34, nullptr);
    randomizer::new_game();  // port: the randomizer's tables for the new game (or the original ones), before X's equipment
    battle_status_init();
    haken_status_init();
    heya_status_init();
    for (auto& f : g_flags) f = 0;
    std::memset(&G<u8>(kMasterWork + 0x170), 0, 640);
    reset_toon_texture();
    g_skipFrames = 0;
    g_word21B8 = 0;
    g_word21BC = 0;
    G<s32>(0x804A2078) = -1;
    G<s32>(0x804A21B4) = 0;
    G<s32>(0x804A2084) = 1;
    if (g_pad[1].held & BTN_START) {  // debug start from the second controller
        g_gameMode = 9;
        g_gameMode2 = 999;
    } else {
        g_gameMode2 = 0;
        g_gameMode = (g_pad[1].held & BTN_L) ? 3 : 4;
    }
    Stream_FadeOut_Stereo(500);
    set_fade_out();
    equip_sets::new_game();  // port: a new game has no equipment sets
    challenge::new_game();   // port: the rules the Challenges window chose (none without it)
    run_code::new_game();    // port: the code of what this game starts with
}

// port: the Challenges window (challenge_select) before a new game: New Game opens it instead of
// starting, and so does a New Game+ the F1 Extras tab asked for (its source save was read already). A run code
// chosen for the next new game (run_code) always opens it: the player confirms there what it holds.
bool g_challengeNgPlus = false;
bool challenges_first() { return host_config().challengeSelect || run_code::chosen(); }

// port: the title waits for the player (the question whether to leave the game then gives way)
bool title_waits(const task_st* t) { return t->mode == 1 || t->mode == 3 || t->mode == kTitleModeLeave; }

void begin_new_game(task_st* t, bool ngPlus) {
    run_code::starting(ngPlus);
    start_new_game();
    if (ngPlus && ngplus::apply())  // (what a cheat gave the source game is carried over)
        challenge::mark(challenge::kMarkCheat, "the New Game+ source save was made in a game with a cheat");
    party_options::fighter_joins();  // port: Solo battles: the chosen fighter is in the party from the start
    challenge_party_start();  // port: no Force Metals: the party starts without them (New Game+)
    axl_forms::start();       // port: ... with Axl: the forms he has to learn first
    t->mode = 5;
}
}  // namespace

void title_task(task_st* t) {
    leave_game::forget();  // port: the next game starts here, whichever way (also a quick load)
    s16& sel = t->ref<s16>(40);
    s32& timer = t->ref<s32>(32);
    // port: a quick load (platform/quicksave.h) or a boss rush (platform/bossrush.h) on the title
    // screen goes into the game the way the title's Load does after the memory card screen loaded a
    // save (mode 5). A boss rush and a New Game+ also take the place of an open Challenges window.
    const auto ready = [t] { return title_waits(t) || t->mode == kTitleModeChallenges; };
    if ((title_waits(t) && quicksave::title_load()) || (ready() && bossrush::title_start())) {
        Stream_FadeOut_Stereo(500);
        set_fade_out();
        t->mode = 5;
    }
    // port: New Game+ (platform/new_game_plus.h) starts as the title's New Game does, then carries
    // the cleared game's data over onto the new game's before the first frame of the game
    if (ready() && ngplus::title_start()) {
        if (challenges_first()) {
            g_challengeNgPlus = true;
            challenge_select_open(true);
            t->mode = kTitleModeChallenges;
        } else {
            begin_new_game(t, true);
        }
    }
    switch (static_cast<u8>(t->mode)) {
    case 0xFE:
        randomizer::title();  // port: the original tables until a new game starts or a save is loaded
        equip_sets::title();  // port: no equipment sets until a save is loaded
        challenge::title();   // port: no challenge rules until a new game chooses them or a save brings them
        run_code::title();
        walk_notice_title();
        load_arc(g_language == 0 ? 20 : (g_language == 1 ? 21 : 22));
        ++t->mode;
        break;
    case 0xFF:
        if (!arc_sync(0)) {
            if (g_gameMode2 == -2 && quicksave::title_load()) {
                // port: a quick load from the field came back here as a game over's Continue does;
                // the loaded save data set g_gameMode and g_gameMode2
                t->mode = 5;
            } else if (g_gameMode2 == -2 && bossrush::title_return()) {
                // port: a boss rush came back as a game over's Continue does; the title shows its
                // menu again instead of the memory card's load screen
                g_gameMode2 = 0;
                sel = 0;
                ++t->mode;
                music_start_original();  // port: music shuffle (the title keeps its song)
                Stream_Start(16);
                set_fade_in();
            } else if (g_gameMode2 == -2) {
                g_gameMode2 = 0;
                sel = 1;
                t->child_done = 0;
                make_memcard(2, t);
                t->mode = 11;
            } else {
                sel = 0;
                ++t->mode;
                music_start_original();  // port: music shuffle (the title keeps its song)
                Stream_Start(16);
                set_fade_in();
            }
        }
        break;
    case 0:
        if (timer++ == 29) ++t->mode;
        break;
    case 1:
        if (g_pad[0].trig & BTN_START) {
            Se_On(0, 1, nullptr);
            t->at<s32>(36) = 0;
            t->mode = static_cast<s8>(t->mode + 2);
        } else if (timer++ == 2879) {
            Stream_FadeOut_Stereo(500);
            set_fade_out();
            ++t->mode;
        }
        break;
    case 2:
        if (!check_fade()) {
            Stream_Stop_All();
            t->parent->child_done = 1;
            kill_task(t);
            return;
        }
        break;
    case 3:
        if (g_pad[0].repeat & BTN_UP) {
            Se_On(0, 0, nullptr);
            if (--sel < 0) sel = title_last_row();
            timer = 0;
            t->at<s32>(36) = 0;
        } else if (g_pad[0].repeat & BTN_DOWN) {
            Se_On(0, 0, nullptr);
            if (++sel > title_last_row()) sel = 0;
            timer = 0;
            t->at<s32>(36) = 0;
        } else if (g_pad[0].trig & BTN_A) {
            if (sel == 2) {
                Se_On(0, 1, nullptr);
                set_fade_out();
                t->mode = 6;
            } else if (sel == 1) {
                Se_On(0, 1, nullptr);
                heya_status_init();
                Stream_FadeOut_Stereo(500);
                set_fade_out();
                t->mode = 10;
            } else if (sel == 0 && challenges_first()) {
                Se_On(0, 1, nullptr);  // port: the Challenges window first
                g_challengeNgPlus = false;
                challenge_select_open(false);
                t->mode = kTitleModeChallenges;
            } else if (sel == 0) {
                start_new_game();
                t->mode = static_cast<s8>(t->mode + 2);
            } else if (sel == kTitleExitRow) {
                Se_On(0, 1, nullptr);  // port: asks first
                leave_game_ask(false);
                t->mode = kTitleModeLeave;
            }
        } else if (timer++ == 2879) {
            Stream_FadeOut_Stereo(500);
            set_fade_out();
            ++t->mode;
        }
        break;
    case 4:
        if (!check_fade()) {
            Stream_Stop_All();
            t->parent->child_done = 1;
            kill_task(t);
            return;
        }
        break;
    case 5:
        if (!check_fade()) {
            Stream_Stop_All();
            t->parent->child_done = 2;
            kill_task(t);
            return;
        }
        break;
    case 6:
        if (!check_fade()) {
            t->child_done = 0;
            make_config(t);
            ++t->mode;
        }
        break;
    case 7:
        if (t->child_done) {
            timer = 0;
            t->at<s32>(36) = 0;
            t->mode = 3;
            set_fade_in();
        }
        break;
    case 10:
        if (!check_fade()) {
            Stream_Stop_All();
            t->child_done = 0;
            make_memcard(2, t);
            ++t->mode;
        }
        break;
    case kTitleModeChallenges: {
        const s32 r = challenge_select_frame();
        if (r > 0) {
            begin_new_game(t, g_challengeNgPlus);
        } else if (r < 0) {
            timer = 0;
            t->at<s32>(36) = 0;
            t->mode = 3;
        }
        break;
    }
    case kTitleModeLeave: {  // port
        const s16 sound = leave_game_input();
        if (sound >= 0) Se_On(0, sound, nullptr);
        if (leave_game_asking()) {
            leave_game_draw();
        } else {
            timer = 0;
            t->at<s32>(36) = 0;
            t->mode = 3;
        }
        break;
    }
    case 11:
        if (t->child_done == 2) {
            t->mode = 5;
        } else if (t->child_done == 1) {
            timer = 0;
            t->at<s32>(36) = 0;
            t->mode = 3;
            music_start_original();  // port: music shuffle (the title keeps its song)
            Stream_Start(16);
            set_fade_in();
        }
        break;
    default: break;
    }
    title_draw(t);
}

// ------------------------------------------------------------ debug play

namespace {
void flags_on(s16 first, s16 end) {
    for (s16 f = first; f < end; ++f) flag_on(f);
}

// Event flags of the scenarios before the chosen debug start scenario.
}  // namespace

void set_flag_on() {
    switch (g_scenario) {
    default: break;
    case 10:
        for (s16 f = 1202; f < 1221; ++f) flag_off(f);
        flags_on(1139, 1187);
        g_flags[37] &= ~4u;
        g_flags[36] &= ~0x400u;
        [[fallthrough]];
    case 9:
        flags_on(1087, 1137);
        if (g_scenario == 9) g_flags[36] |= 0x10u | 0x1E0u;
        set_hakensaki(7);
        [[fallthrough]];
    case 8:
        flags_on(1001, 1052);
        if (g_scenario == 8) g_flags[34] |= 0x8000000u | 0x100u;
        set_hakensaki(6);
        [[fallthrough]];
    case 7:
        flags_on(951, 979);
        set_hakensaki(5);
        [[fallthrough]];
    case 6:
        flags_on(919, 940);
        if (g_scenario == 6) {
            g_flags[30] |= 0x1000000u | 0x20000000u;
            g_flags[31] |= 8u | 0x40u;
        }
        set_hakensaki(4);
        [[fallthrough]];
    case 5:
        flags_on(848, 915);
        if (g_scenario == 5) g_flags[29] |= 0x800u;
        set_hakensaki(3);
        [[fallthrough]];
    case 4:
        flags_on(768, 821);
        set_hakensaki(0);
        set_hakensaki(1);
        set_hakensaki(2);
        [[fallthrough]];
    case 3:
        flags_on(41, 382);
        if (g_scenario == 3) g_flags[24] |= 0x40000u | 0x84480u;
        g_flags[50] |= 0x800000u;
        g_flags[11] &= 0xFFFEFFBDu;
        g_flags[50] |= 0xF000000u;
        [[fallthrough]];
    case 2:
        flags_on(5, 40);
        if (g_scenario == 2) {
            g_flags[8] |= 0x1000000u | 0x16000000u;
            g_flags[9] |= 0x2000000u;
            g_flags[10] |= 0x700u;
            g_flags[11] |= 0x10002u;
        }
        break;
    }
    reset_toon_texture();
}

namespace {
// Debug stage select: stage / area / start position / scenario / battles.
void play(task_st* t) {
    s32& stage = t->ref<s32>(44);
    s32& area = t->ref<s32>(48);
    s32& pos = t->ref<s32>(52);
    s16& row = t->ref<s16>(40);
    s8 m = t->mode;
    if (m == 2) {
        if (t->child_done) {
            t->parent->child_done = 1;
            kill_task(t);
            return;
        }
    } else if (m >= 2) {
        if (m < 4 && !check_fade()) {
            t->parent->child_done = 1;
            kill_task(t);
            return;
        }
    } else if (m == 1) {
        if (!check_fade()) {
            haken_status_init();
            heya_status_init();
            for (auto& f : g_flags) f = 0;
            std::memset(&G<u8>(0x804A21D0), 0, 640);
            g_prevStage = -1;
            g_areaTimer = 0;
            set_flag_on();
            run_code::debug_start();
            randomizer::new_game();  // port: a debug start is a new game for the randomizer
            equip_sets::new_game();
            challenge::new_game();  // (no window: no rules but a run code's)
            run_code::new_game();
            party_options::fighter_joins();  // (--test-challenge HEX:ID)
            axl_forms::start();              // (... :forms)
            if (area) {
                g_gameMode = 7;
                g_gameMode2 = (pos + 65) | (stage << 16) | (area << 8);
            } else {
                static const s32 demos[] = {0, 0, 5, 18, 27, 38, 45, 56, 62, 74};
                if (g_scenario >= 1 && g_scenario <= 9) {
                    g_gameMode = 4;
                    g_gameMode2 = demos[g_scenario];
                    g_area = 0;
                } else if (g_scenario == 10) {
                    g_gameMode = 7;
                    g_gameMode2 = 137040;
                    g_area = 0;
                }
            }
            t->child_done = 0;
            make_gamemain(t);
            ++t->mode;
        }
    } else if (m == 0) {
        if (g_resetRequest) {
            set_fade_out();
            t->mode = 3;
        }
        u16 rep = g_pad[0].repeat;
        if (rep & BTN_UP) {
            if (--row < 0) row = 4;
        } else if (rep & BTN_DOWN) {
            if (++row > 4) row = 0;
        } else if (rep & (BTN_LEFT | BTN_RIGHT)) {
            s32 d = (rep & BTN_LEFT) ? -1 : 1;
            switch (row) {
            case 0:
                stage = (stage + d + 128) % 128;
                pos = 0;
                break;
            case 1:
                area = (area + d + 32) % 32;
                pos = 0;
                break;
            case 2: pos = (pos + d + 26) % 26; break;
            case 3: g_scenario = (g_scenario + d + 128) % 128; break;
            case 4: g_word21A0 = 1 - g_word21A0; break;
            default: break;
            }
        } else if (g_pad[0].trig & BTN_A) {
            set_fade_out();
            ++t->mode;
        }
        if (g_scenario < stage) g_scenario = stage;
    }
    if (static_cast<s8>(t->mode) >= 2) return;
    g_stage = stage;
    g_area = area;
    // Skip to a start position the area defines.
    constexpr u32 kGrey = 0x808080FFu, kValid = 0xFF80C0FFu;
    u32 posColor = kGrey, areaColor = kGrey;
    for (s32 tries = 0; tries < 26; ++tries) {
        u8* info = area_info(stage, area);
        if (info) {
            areaColor = kValid;
            const u8* sp = ptr<u8>(rd32(info + 8));
            for (s16 n = rds16(info + 12); n > 0; --n, sp += 24)
                if (static_cast<u32>(pos + 65) == rd32(sp)) posColor = kValid;
        } else {
            areaColor = kGrey;
        }
        if (posColor == kValid) break;
        if (g_pad[0].repeat & BTN_LEFT) {
            if (--pos < 0) pos = 26;
        } else if (++pos == 26) {
            pos = 0;
        }
    }
    print_dfont(208, static_cast<s16>(32 * row + 96), "*", 0xFFFFFFFFu, 17, 2);
    print_dfont(224, 96, make_str("STAGE     %3d", stage), areaColor, 17, 2);
    print_dfont(224, 128, make_str("AREA      %3d", area), areaColor, 17, 2);
    print_dfont(224, 160, make_str("START POS   %c", pos + 65), posColor, 17, 2);
    u32 scenColor = 0x8080FFFFu;
    if (area) scenColor = (g_scenario == 8 || g_scenario >= 10) ? 0xFFFFFFFFu : kValid;
    print_dfont(224, 192, make_str("SCENARIO  %3d", g_scenario), scenColor, 17, 2);
    print_dfont(224, 224, g_word21A0 ? "BATTLE     ON" : "BATTLE    OFF", 0xFFFFFFFFu, 17, 2);
    disp_stage_name(192.0f, 288.0f, 0.0f, 48.0f, 255);
}
}  // namespace

void make_play(task_st* parent) {
    task_st* t = make_task(play, parent, 0x20000000u);
    g_scenario = 2;
    t->at<s16>(40) = 0;
    t->at<s32>(44) = 2;
    t->at<s32>(48) = 2;
    t->at<s32>(52) = 0;
    t->mode = 0;
    set_fade_in();
}

void make_game(task_st* parent) {
    task_st* t = make_task(game_task, parent, 0x20000000u);
    t->mode = 0;
}
