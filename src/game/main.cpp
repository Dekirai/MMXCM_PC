// main.o: startup, main loop, soft reset and disc error handling.
#include "game/ar_codes.h"
#include "game/game.h"
#include "platform/cheats.h"
#include "platform/host.h"
#include "platform/music_shuffle.h"
#include "platform/perf.h"

#include "game/mdlware.h"
#include "game/sound.h"
#include "game/subsystems.h"

namespace {
// __init_cpp: the C++ static initializers listed in .ctors (0x802430A0,
// zero-terminated). They fill effect model/texture id tables, ring points
// and the battle world's random angles. On the console they run before
// main(); here once the subsystems they call (name2id, get_cos) are set up.
void run_static_initializers() {
    for (u32 a = 0x802430A0u;; a += 4) {
        const u32 fn = mem<u32>(a);
        if (!fn) break;
        if (void* p = resolve_fn(fn)) {
            reinterpret_cast<void (*)()>(p)();
            x87_drop_results();
        }
    }
}

// Drive keep-alive: about every 52 frames a 32-byte read from the start of
// data/tuto.arc. The state starts at 0 with the BSS and nothing else in
// main.dol writes these variables, so it runs from boot for good (states 4
// and up or below 0 would stop it, but are never set). With --dvd-timing the
// reads move the drive head and refill the read-ahead buffer between the
// game's loads, as on the console.
MMX_BSS(u8[32], g_keepAliveBuf, 0x8051DAA0);
MMX_BSS(DVDFileInfo, g_keepAliveFile, 0x8051DAC0);
MMX_BSS(s32, g_keepAliveState, 0x805ABCB8);  // 0 boot wait, 1 open + read, 2 reading, 3 pause
MMX_BSS(volatile s32, g_keepAliveDone, 0x805ABCBC);
MMX_BSS(s32, g_keepAliveCount, 0x805ABCC0);

// 80023AD4 sub_80023AD4: callback of the keep-alive read
void keep_alive_done(s32, DVDFileInfo*) { g_keepAliveDone = 1; }

// 800239B4 sub_800239B4: the drive keep-alive, called every logic frame
void dvd_keep_alive() {
    const s32 state = g_keepAliveState;
    if (state == 2) {
        if (g_keepAliveDone == 1) {
            DVDClose(&g_keepAliveFile);
            g_keepAliveCount = 0;
            ++g_keepAliveState;
        }
    } else if (state > 2) {
        if (state < 4 && ++g_keepAliveCount > 50) {
            g_keepAliveState = 1;
            g_keepAliveCount = 0;
        }
    } else if (state == 0) {
        if (++g_keepAliveCount > 60) {
            g_keepAliveCount = 0;
            g_keepAliveState = state + 1;
        }
    } else if (state > 0) {  // 1; a negative state does nothing
        if (DVDOpen("data/tuto.arc", &g_keepAliveFile) == 1) {
            g_keepAliveDone = 0;
            DVDReadAsyncPrio(&g_keepAliveFile, g_keepAliveBuf, 32, 0, keep_alive_done, 2);
            ++g_keepAliveState;
        }
    }
}
}  // namespace

void init() {
    OSInit();
    init_memory();
    init_file();
    init_graphics();
    init_3d();
    init_control();
    init_cmd();
    init_task();
    ARAMInit();
    SoundInit();
    init_card();
    init_arc();
    init_sub();
    run_static_initializers();
    if (host_config().debugText) g_debugFont = 1;  // port: developer prints
    init_fade();
    init_flash();
    init_mdl();
    init_obj();
    init_emd();
    init_eob();
    init_chr();
    init_scl();
    init_scm();
    init_sprite3d();
    init_lens();
    init_clg();
    init_clg_rect();
    init_clg_circle();
    init_kaiwa();
    init_mes();
    init_dic();
    init_string();
    init_minimap();
    init_clp();
    g_frameCount = 0;
    g_gameFrames = 0;
    g_skipFrames = 0;
    g_resetRequest = 0;
    g_resetHold = 0;
    g_resetButton = 0;
    g_resetCombo = 0;
    g_resetState = 0;
    g_word390C = 0;
    g_word3910 = 0;
    g_word3914 = 1;
    g_discError = 0;
    // The console starts in PAL 50 Hz (0) and switches with the EuRGB60
    // prompt; the port runs the 60 Hz timing from the start unless
    // --console-boot asks for the console's boot (comparison runs).
    g_mode60Hz = host_config().consoleBoot ? 0 : 1;
    g_language = -1;
    g_errorCount = 0;
    g_bootTarget = host_config().bootTarget;
    g_word219C = 0;
    g_word2090 = 0;
    g_dispMode = 0;
    g_gameDisp1 = 0;
    g_gameDisp2 = 0;
    g_word21A0 = 1;
    g_word21B8 = 0;
    g_word21BC = 0;
    g_textSpeed = 1;
    g_vibrationOff = 0;
    g_soundMode = 0;
    if (!OSGetSoundMode()) {
        g_soundMode = 2;
        Sound_OutputMode(0);
    }
    g_bgmVolume = 100;
    g_seVolume = 127;
    g_option21C5 = 2;
    g_option21C6 = 0;
    g_option21C7 = 0;
    game_srand(951752974);
    init_gbaradar();
    make_system();
    // Built-in textures of main.dol (system font sprites).
    set_texture(gc<u8>(0x8028CCA0), 38528, 987654321, 268);
    set_texture(gc<u8>(0x80296320), 38528, 987654322, 269);
    set_texture(gc<u8>(0x8029F9A0), 38528, 987654323, 270);
}

s32 soft_reset_check(s32 inGame) {
    g_resetRequest = 0;
    if (g_resetButton) {
        if (!OSGetResetButtonState()) {
            g_resetRequest = 1;
            g_resetButton = 0;
            g_resetHold = 0;
        }
    } else {
        g_resetButton = OSGetResetButtonState() != 0;
    }
    // B + X + START held for 30 frames.
    if ((g_pad[0].held & BTN_B) && (g_pad[0].held & BTN_X) && (g_pad[0].held & BTN_START)) {
        if (!g_resetCombo && g_resetHold++ == 29) {
            g_resetRequest = 1;
            g_resetButton = 0;
            g_resetHold = 0;
            g_resetCombo = 1;
        }
    } else {
        g_resetHold = 0;
        g_resetCombo = 0;
    }
    switch (g_resetState) {
    case 1:
    case 5:
        if (g_resetRequest) {
            g_resetRequest = 0;
            g_resetState |= 4;
        }
        break;
    case 3: g_resetState = 0; break;
    case 7:
        g_resetRequest = 1;
        g_resetState = 0;
        break;
    default: break;
    }
    // The system task handles the reset request (it restarts the boot flow).
    return g_resetRequest;
}

void disp_errfont(s32 error) {
    static POLY_DIRECT v[4];  // 0x804A3980
    const be_f32* t = gc<be_f32>(g_language > 0 ? 0x802A9074 : 0x802A9020) + 3 * error;
    f32 v0 = t[3], v1 = t[4], v2 = t[5];
    // single-precision ops as the original's fadds/fdivs
    f32 top = ppc_fdivs(v1, 640.0f), bottom = ppc_fdivs(ppc_fadds(v1, v2), 640.0f);
    f32 y1 = ppc_fadds(v0, v2);
    v[0] = {80.0f, v0, 0.0f, 0xFFFFFFFFu, 0.0f, top};
    v[1] = {560.0f, v0, 0.0f, 0xFFFFFFFFu, 1.0f, top};
    v[2] = {80.0f, y1, 0.0f, 0xFFFFFFFFu, 0.0f, bottom};
    v[3] = {560.0f, y1, 0.0f, 0xFFFFFFFFu, 1.0f, bottom};
    u64 tex = g_language <= 0 ? 987654321 : (g_language == 1 ? 987654322 : 987654323);
    disp_free_sprite(v, 1, tex, 17, 0);
}

void load_serial(s8* state) {
    if (*state == 1) {
        if (!load_sync(0)) {
            for (int i = 0; i < 64; ++i)
                if (g_serial[i] == '\r') {
                    g_serial[i] = 0;
                    break;
                }
            ++*state;
        }
    } else if (*state == 0) {
        std::memset(g_serial, 0, sizeof(g_serial));
        load_file("data/sr.bin", g_serial);
        ++*state;
    }
}

int game_main() {
    init();
    for (;;) {
        get_control();
        vibration_control();
        for (;;) {
            soft_reset_check(1);
            if (g_discError <= 1) {
                game_rand();
                task_loop();
                music_shuffle::change_song();  // port: the song that plays follows the options
                fade_proc();
                flash_proc();
                gbaradar();
                ++g_frameCount;
                if (!g_pauseCount) ++g_gameFrames;
            }
            // Also called in the 420-frame wait of the disc error branch,
            // which the port does not have: its drive never reports an error.
            dvd_keep_alive();
            if (g_mode60Hz) break;
            if (g_frameCount % 6) break;
            // 50 Hz: every sixth logic frame is not drawn.
            exec_cmd(0);
            g_pad[0].trig = g_pad[0].repeat = 0;
            g_pad[1].trig = g_pad[1].repeat = 0;
        }
        perf::phase(perf::kDraw);  // (port: --perf-log)
        disp_section();
        exec_cmd(g_dispMode < 2 ? 1 : 2);
        perf::phase(perf::kCopyDisp);
        vsync();
        // test aid: the same random numbers every frame, like an AR code
        // writing the seed in Dolphin, so runs with different load times match
        if (host_config().forceSeed >= 0) game_srand(static_cast<u32>(host_config().forceSeed));
        // test aid: Action Replay codes (--ar), where Dolphin runs them
        if (!host_config().arFile.empty()) {
            static bool loaded = ar_load(host_config().arFile);
            if (loaded) ar_run();
        }
        // the codes switched on in the settings menu's Cheats tab, at the same point
        if (cheats::active()) cheats::run();
    }
}
