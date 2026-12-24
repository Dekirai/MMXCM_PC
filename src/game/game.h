// Global game state shared by the reconstructed game modules (main.o,
// system.o, game.o, ...). All of it lives at the original addresses.
#pragma once

#include "game/engine.h"

// MASTER_WORK (0x804A2060): the persistent game state (saved to the memory
// card). Fields are accessed by their original addresses; named references
// exist for the fields that are understood.
constexpr u32 kMasterWork = 0x804A2060;
// port: title_task's mode while the Challenges window is open (challenge_select), a mode the game
// never uses
constexpr s8 kTitleModeChallenges = 12;
// ... and while it asks whether to leave the game (menu/leave_game_manual.cpp)
constexpr s8 kTitleModeLeave = 13;
MMX_BSS(s32, g_frameCount, 0x804A2060);    // frames since boot
MMX_BSS(u32, g_gameFrames, 0x804A2064);    // frames while not paused (play time)
MMX_BSS(s32, g_skipFrames, 0x804A2068);
MMX_BSS(s32, g_errorCount, 0x804A206C);
MMX_BSS(s32, g_pauseCount, 0x804A2070);
MMX_BSS(s32, g_gameMode, 0x804A2088);
MMX_BSS(s32, g_gameMode2, 0x804A208C);
MMX_BSS(s32, g_word2090, 0x804A2090);
MMX_BSS(u32[64], g_flags, 0x804A2094);     // event flags
MMX_BSS(s32, g_bootTarget, 0x804A2194);    // 0 = game, 1 = play, 4 = battle ...
MMX_BSS(s32, g_word2198, 0x804A2198);
MMX_BSS(s32, g_word219C, 0x804A219C);
MMX_BSS(s32, g_word21A0, 0x804A21A0);
MMX_BSS(s32, g_dispMode, 0x804A21A4);      // 2/3 = sub window modes
MMX_BSS(s16, g_gameDisp1, 0x804A21A8);
MMX_BSS(s16, g_gameDisp2, 0x804A21AA);
MMX_BSS(s32, g_word21B8, 0x804A21B8);
MMX_BSS(s32, g_word21BC, 0x804A21BC);
MMX_BSS(u8, g_textSpeed, 0x804A21C0);      // message speed option
MMX_BSS(u8, g_vibrationOff, 0x804A21C1);
MMX_BSS(u8, g_soundMode, 0x804A21C2);      // 0 stereo, 1 ?, 2 mono
MMX_BSS(u8, g_bgmVolume, 0x804A21C3);
MMX_BSS(u8, g_seVolume, 0x804A21C4);
MMX_BSS(u8, g_option21C5, 0x804A21C5);
MMX_BSS(u8, g_option21C6, 0x804A21C6);
MMX_BSS(u8, g_option21C7, 0x804A21C7);

// main.o
MMX_BSS(s32, g_resetRequest, 0x804A38F8);
MMX_BSS(s32, g_resetHold, 0x804A38FC);
MMX_BSS(s32, g_resetButton, 0x804A3900);
MMX_BSS(s32, g_resetCombo, 0x804A3904);
MMX_BSS(s32, g_resetState, 0x804A3908);
MMX_BSS(s32, g_word390C, 0x804A390C);
MMX_BSS(s32, g_word3910, 0x804A3910);
MMX_BSS(s32, g_word3914, 0x804A3914);
// gbaradar.o: the Game Boy Advance treasure radar on a controller port (menu_manual.cpp)
MMX_BSS(s32, g_gbaStatus, 0x804A3918);   // 0 off, 1 sending the program, 2 just activated, 3 was on (on: >= 2)
MMX_BSS(s32, g_gbaPort, 0x804A391C);     // channel 1..3 (sockets 2..4), -1 none; 4 ends a search
MMX_BSS(s32, g_gbaSearch, 0x804A3920);   // frames on the socket being searched (100 each)
MMX_BSS(s32, g_gbaLost, 0x804A3924);     // frames without a working link (25: off)
MMX_BSS(s32, g_gbaRequest, 0x804A3928);  // 0 keep the link, 1 the menu asks to start, 2 searching
MMX_BSS(s32, g_gbaNoProbe, 0x804A392C);  // 1: an idle channel is not probed
MMX_BSS(s32, g_discError, 0x804A3930);
MMX_BSS(s32, g_language, 0x804A3934);      // 0 English, 1 French, 2 German, -1 ask
MMX_BSS(s32, g_mode60Hz, 0x804A3938);
MMX_BSS(char[64], g_serial, 0x804A3940);   // contents of data/sr.bin

int game_main();
void init();
s32 soft_reset_check(s32 inGame);
void disp_errfont(s32 error);
void load_serial(s8* state);

// game.o flags
s32 check_flag(s16 flag);
void flag_off(s16 flag);
void flag_on(s16 flag);
