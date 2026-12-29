// Host application services: window, frame pacing, input and settings.
#pragma once

#include "common/types.h"
#include "platform/input.h"

#include <filesystem>
#include <string>
#include <utility>
#include <vector>

constexpr int kNoWindowPos = -0x7FFFFFFF;  // window_x / window_y not set

struct HostConfig {
    std::filesystem::path gameRoot;  // extracted disc root (contains files/ and sys/)
    int renderScale = 2;
    bool fullscreen = false;
    bool stretch = false;
    bool deflicker = false;    // the console's vertical filter on the display copy
    bool dvdTiming = false;    // disc reads and memory card transfers take as long as on the console
    bool consoleBoot = false;  // boot in PAL 50 Hz like the console until the EuRGB60 prompt (comparison runs)
    int language = 0;          // OSGetLanguage value: 0 English, 1 German, 2 French
    int windowWidth = 1280;
    int windowHeight = 960;
    bool turbo = false;        // run without frame pacing
    int autoExitFrames = 0;    // exit after this many frames (0 = never)
    std::string screenshotPath;  // write a screenshot when exiting
    std::string inputScript;   // scripted input file for automated runs
    int shotEvery = 0;         // write shots/frame_N.png every N frames
    int shotFrom = 0;          // ... starting at frame N (--shot-from)
    int traceTasks = 0;        // log the task list every N frames (debugging)
    int traceDraw = -1;        // log the models requested in frame N (debugging)
    int traceGx = -1;          // log every GX draw of frame N with its state (debugging)
    long long forceSeed = -1;  // reset the game's rand state every frame (comparison runs)
    std::string arFile;        // --ar FILE: Action Replay codes run every frame (comparison runs)
    std::string dumpAudio;     // write the mixed sound output to this WAV file (debugging)
    std::vector<int> dumpRamFrames;  // write the game memory window after these frames (debugging)
    int bootTarget = 0;        // 0 = normal boot, 1 = debug stage select
    bool debugText = false;    // show the developer debug prints
    bool hidden = false;       // no window on screen and no sound output (automated runs:
                               // --frames, unless --show)

    // Settings menu options (settings.ini; the defaults are the original presentation). Automated
    // runs ignore these keys and use the defaults (settings.cpp).
    int fullscreenMode = 0;      // fullscreen=1 as 0 borderless (desktop) or 1 exclusive
    std::string fullscreenRes;   // exclusive mode "WxH@Hz"; empty = the desktop mode
    bool integerScale = false;   // 4:3 picture at a whole multiple (or divisor) of the internal height
    int screenFilter = 0;        // window output: 0 bilinear, 1 nearest, 2 area (mipmapped downscale)
    int brightness = 100;        // window output, percent (50..150)
    int gamma = 100;             // window output, percent of 1.0 (50..200)
    int anisotropy = 1;          // forced anisotropic texture filtering (1 = off)
    int hdFont = 0;              // the game's font pages rebuilt at the internal resolution (gx_hdfont.h): 0
                                 // off, 1 on (a texture pack's font pages win), 2 over_pack (the HD font wins)
    int msaa = 1;                // multisample anti-aliasing of the EFB: 1 (off), 2, 4 or 8 samples
    int widescreen = 0;          // native widescreen (Hor+, HostWide): the 3D view wider, the 2D centred
                                 // (gx_present.h); 0 off (4:3)
    // Accessibility (accessibility.h): a colour vision filter of the window picture (0 off, 1
    // protanopia, 2 deuteranopia, 3 tritanopia) and its strength in percent, the settings menu's
    // size in percent of the display's scale (100..200), the game's full-screen flashes dimmed.
    int colorFilter = 0;
    int colorFilterStrength = 100;
    int menuScale = 100;
    bool reduceFlashing = false;
    // Action Triggers and Final Strikes: more time for the timed presses, percent of the original one
    // (100 off, 150, 200; btl_trigger_time_manual.cpp)
    int actionTriggerTime = 100;
    int widescreenHud = 0;       // widescreen HUD: 0 centred in the 4:3 picture, 1 at the screen edges, 2 at
                                 // the edges of a centred 16:9 area (gx.h)
    int vsync = 0;               // 0 off, 1 on, 2 adaptive (late frames are not held back)
    // HD texture packs and dumping in Dolphin's custom texture format (texture_pack.h): the pack's
    // images replace the game's textures (folder empty: "textures" beside the exe); every texture
    // is written once to textures_dump/<GameID>/ beside the exe
    bool texturePack = false;
    std::string textureFolder;
    // The pack's images are read in the background and the original texture is shown until its image is
    // there (off: the game waits for each file); off in automated runs but --texture-pack-async.
    bool texturePackAsync = true;
    // The compiled GX programs are kept in shader_cache.bin (gx_shadercache.h); off in automated runs
    // but --shader-cache.
    bool shaderCache = true;
    // The programs the game is known to need are compiled ahead of time on a thread of their own
    // (gx_shaderwarm.h); off in automated runs but --shader-warmup.
    bool shaderWarmup = true;
    bool textureDump = false;
    // Frame interpolation (gx_present.h gx_interp_*): in-between pictures of the last two game frames
    // on displays faster than 60 Hz, at most interpRate a second (0: the display's refresh rate)
    bool frameInterpolation = false;
    int interpRate = 0;
    // ... also during the input phases of Action Triggers and Final Strikes (game_state.h
    // input_phase); off: the newest frame is shown at once there, as without frame interpolation
    bool interpTimedInputs = false;
    bool showFps = false;        // frame rate on screen
    bool notifications = true;   // short on-screen messages (screenshot saved, controller connected...)
    bool menuHint = true;        // "F1: settings" at start until the menu was opened once
    input::Bindings controls;    // keyboard, controller and hotkey bindings (input.h)
    int volume = 100;            // master volume, percent (0..100)
    // Volumes of the parts of the game's sound, percent (0..100) on top of the master volume
    // (snd_manual.cpp sets them per MusyX voice): the music (the BGM streams, and music packs),
    // the sound effects, the voices (the spoken streams of battles and cut scenes) and the THP
    // movies' sound (audio.cpp). At 100 the mix is the original one.
    int musicVolume = 100;
    int sfxVolume = 100;
    int voiceVolume = 100;
    int movieVolume = 100;
    bool musicPack = true;       // replacement music from musicFolder (music_pack.h; not in automated runs)
    std::string musicFolder;     // empty: "music" beside the exe
    bool soundPack = true;       // replacement sound effects from soundFolder (sound_pack.h; not in automated runs)
    std::string soundFolder;     // empty: "sounds" beside the exe
    bool musicShuffle = false;   // areas and battles play another song of the game (music_shuffle.h) ...
    int musicShuffleSeed = 0;    // ... as this number draws them (1..999999; 0: none drawn yet)
    bool muteInBackground = false;   // no sound while the window does not have the focus
    bool muteFastForward = false;    // no sound while fast-forwarding
    int ffMode = 0;              // the fast-forward key: 0 hold, 1 toggle
    int ffSpeed = 0;             // fast-forward speed: 0 unlimited, else 2, 3 or 4 times
    int battleSpeed = 100;       // the game's speed while a battle is on screen, percent: 100, 150, 200 or 300
    int textSpeed = 0;           // message windows: 0 as the game sets it, 1 fast, 2 instant (mdlware_text.cpp)
    // Enemy info in battles (btl_info_manual.cpp): 0 off, 1 life energy, 2 life energy and the weak points of
    // enemies defeated before (the lexicon's counts); a menu key, so automated runs keep 0 unless --battle-info.
    int battleInfo = 0;
    // Which enemies it shows: 0 the one the party aims at (the game's target), 1 all of them, at half size;
    // a menu key (automated runs keep 0 unless --battle-info-enemies).
    int battleInfoAll = 0;
    // Auto battle (btl_auto_manual.cpp): 0 off, 1 every fighter attacks with its main weapon, 2 every
    // fighter repeats the player's last command of the battle; the C stick turns it on and off in
    // battle. Off in automated runs but --auto-battle. autoBattleBosses: it keeps going in boss battles
    // (else it pauses).
    int autoBattle = 1;
    bool autoBattleBosses = false;
    // The field menu's Extras entry (pause_ext_manual.cpp); off in automated runs but --pause-extras.
    bool pauseMenuExtras = true;
    // A small window with the chapter, the place and the next objective after a save was loaded
    // (objective_manual.cpp); off in automated runs but --load-recap.
    bool loadRecap = true;
    // A clearer mark for the unopened chests on the field minimap (chest_markers_manual.cpp); off in
    // automated runs but --chest-markers.
    bool chestMarkers = true;
    // The Challenges window after the title's New Game (game.cpp, platform/challenge.h); off in automated
    // runs but --challenge.
    bool challengeSelect = true;
    // The title menu's entry "Exit game" (menu/leave_game_manual.cpp); no setting: off in automated runs
    // but --exit-entry.
    bool titleExit = true;
    // New Game+: the highest level characters can gain in one, 99 (the original's) or 150 (level_limit.h).
    int ngplusLevelLimit = 99;
    // New Game+ (new_game_plus.h): what comes along from the cleared game, chosen in that window: 0
    // everything, 1 the levels only, 2 the groups of ngplusCustom (a bit per ngplus::CarryGroup).
    int ngplusCarry = 0;
    u32 ngplusCustom = 0x3F;
    // ... and how strong its enemies are (ngplus_enemies.h: 0 the original ones, 1 by the cycle, 2 by the
    // party's level); automated runs keep 0 unless --ngplus-enemies.
    int ngplusEnemies = 0;
    // Random encounters and difficulty (difficulty.h): the random field encounter rate in percent
    // (0 none, 100 the original; field.cpp check_encount), the difficulty (0 easy, 1 normal, 2 hard,
    // 3 custom) and the custom percents of the enemies' life energy, the damage they deal to the
    // party, the EXP and the zenny of a battle (btl_difficulty_manual.cpp).
    int encounterRate = 100;
    // Mega Man X's free walking speed in the field in percent (100 the original, 150, 200); the original
    // one where a clock, a guard or an alarm runs (field.cpp walk_speed). A convenience, no cheat.
    int walkSpeed = 100;
    // The party (party_options.h): how many of it fight, 3 (the original), 2 or 1, and whether Spider is
    // in it from chapter 7 on (the original: he leaves after chapter 6). Neutral for badges and achievements.
    int battleFighters = 3;
    bool spiderStays = false;
    int difficulty = 1;
    int customEnemyHp = 100;
    int customEnemyDamage = 100;
    int customExp = 100;
    int customZenny = 100;
    // The randomizer (randomizer.h): the next new game is randomized (false: the original game), its
    // seed (a number or any text; empty: a new seed for every new game), the treasure boxes (0 off,
    // 1 shuffled within the same or a neighbouring chapter, 2 anywhere), the shops, the price
    // variance (percent: 0, 10, 25 or 50) and the enemy drops.
    bool randomizer = false;
    std::string runCode;  // run_code.h: the code of a run (or of a randomizer) for the next new game
    std::string randomizerSeed;
    int randomizerChests = 1;
    bool randomizerShops = true;
    int randomizerPrices = 10;
    bool randomizerDrops = true;
    int randomizerEncounters = 1;  // random encounter groups: 0 off, 1 within the chapter, 2 wide, 3 by strength
    int randomizerWeapons = 0;     // weapon stats: 0 off, 1 shuffled per character, 2 +-25 %, 3 +-50 %
    int randomizerSubWeapons = 0;  // sub weapon values: 0 off, 1 +-25 %, 2 +-50 %
    int randomizerForceMetals = 0;  // Force Metal values: 0 off, 1 +-25 %, 2 +-50 %
    int randomizerChestColors = 0;  // the treasure boxes' colors: 0 of the places, 1 each shuffled by itself, 2 of the contents
    int randomizerStartEquipment = 0;  // starting equipment: 0 off, 1 about as strong, 2 anything
    int randomizerWeaknesses = 0;  // the enemies' weaknesses: 0 off, 1 on other elements, 2 swapped between similar enemies too
    int randomizerBosses = 0;      // the story bosses: 0 off, 1 shuffled, 2 only where about as hard as the original
    // Photo mode (photo_mode.h): the camera's move and look speeds, percent.
    int photoMoveSpeed = 100;
    int photoLookSpeed = 100;
    bool pauseOnFocusLoss = false;   // the game pauses while the window does not have the focus
    std::string screenshotFolder;    // screenshot key's folder; empty = "screenshots" beside the exe
    bool screenshot43 = false;   // screenshot key's pictures scaled to the 4:3 shape shown
    bool hideCursor = false;     // the mouse cursor hides over the game after 2 s without movement
    bool rememberWindow = false; // the window size, position and fullscreen are saved at exit
    int windowX = kNoWindowPos;  // window position at start (remember_window); kNoWindowPos = centered
    int windowY = kNoWindowPos;
    bool discordPresence = true;         // Discord Rich Presence (discord_presence.h; never in automated runs)
    int discordNames = 0;                // names in the presence: 0 English, 1 the language the game runs in
    // The Game Boy Advance radar (gba.h): how it is shown (0 off: no GBA connected, 1 a picture in a
    // corner of the game picture, 2 a second window), the controller socket of the GBA (2..4), the
    // corner picture's corner (0 top left, 1 top right, 2 bottom left, 3 bottom right), size (0
    // automatic, else 1..4 times 240x160), opacity (percent), place (0 the game picture's corner, 1
    // the window's) and whether it only shows in the field; the window's place, size and "always on
    // top"; the GBA's beeps and their volume (percent).
    int gbaRadar = 0;
    int gbaPort = 2;
    int gbaCorner = 1;
    int gbaScale = 0;
    int gbaOpacity = 90;
    int gbaAnchor = 0;
    bool gbaFieldOnly = true;
    int gbaWindowX = kNoWindowPos;
    int gbaWindowY = kNoWindowPos;
    int gbaWindowWidth = 480;
    int gbaWindowHeight = 320;
    bool gbaWindowOnTop = false;
    bool gbaSound = true;
    int gbaVolume = 100;
    // Quick save and autosave (quicksave.h): autosave 0 off, 1 when an area is entered (at most every
    // autosaveInterval minutes; 0: every time); a quick load puts Mega Man X where he was saved (0)
    // or at the area's entrance (1).
    int autosave = 0;
    int autosaveInterval = 2;
    int quickLoadPosition = 0;
    // Achievements and statistics (achievements.h): tracked (read-only) and the unlock popup; the
    // boss rush (bossrush.h): the party of the quick save (0) or autosave slot (1), healing between
    // two bosses.
    bool achievements = true;
    bool achievementPopups = true;
    int bossRushParty = 0;
    bool bossRushHeal = true;
    // The enemy lexicon (lexicon.h; counted while achievements is on): its names in English (0) or
    // the language the game runs in (1).
    int lexiconNames = 0;
    // The Cheats tab's built-in cheats (cheats.h; menu keys: automated runs keep them off unless
    // --cheat switches one on): sub tanks refilled every frame, and controller 2 read for the original
    // game's debug inputs (gclib.cpp get_control).
    bool cheatSubTanksFull = false;
    bool debugController2 = false;
    // ... the battle and reward cheats (cheats.cpp run() every frame, game/battle/btl_cheats_manual.cpp
    // at the hooks): the party takes no damage, Weapon Energy and Hyper Mode never run out, no
    // status effects, escape always works, no Force Metal overload penalty, enemies always drop
    // and can always be robbed; the party's damage on enemies in percent (100, 200, 400, 1000; 0:
    // one-hit kills) and the battle rewards in percent (100, 200, 500, 1000).
    bool cheatInvincible = false;
    bool cheatInfiniteWe = false;
    bool cheatUnlimitedHyper = false;
    bool cheatStatusImmune = false;
    bool cheatAlwaysEscape = false;
    bool cheatNoFmOverload = false;
    bool cheatAlwaysDrop = false;
    bool cheatAlwaysSteal = false;
    int cheatPartyDamage = 100;
    int cheatRewards = 100;
    // The Mettaur dispatches of the Game tab (dispatch.h): a notice when a dispatch's time is over
    // during play, and the destination and unit names in English (0) or the language the game runs in (1).
    bool dispatchNotify = true;
    int dispatchNames = 0;

    // Run kind and test switches (command line only).
    bool objectiveLog = false;  // --objective-log: each change of the next objective in the field is logged
    bool checklistLog = false;  // --checklist-log: every chest and hidden item with its state, at the first free field frame
    bool automated = false;      // scripted or hidden run: no settings menu, settings.ini is never
                                 // written, the settings menu keys above keep their defaults
    bool testSettings = false;   // --test-settings: automated run with the menu keys and the overlay
    bool testSave = false;       // --test-save: a --test-settings run that writes settings.ini as
                                 // the menu does in a played one (the settings.ini round trip)
    int openSettingsFrame = -1;  // --open-settings N: open the menu after frame N (test)
    std::string windowShot;      // --window-shot FILE: the window picture (with overlay) at exit
    int testRescaleFrame = -1;   // --test-rescale F:S: switch the internal resolution after frame F
    int testRescaleScale = 0;
    int testMsaaFrame = -1;      // --test-msaa F:N: switch MSAA to N samples after frame F
    int testMsaaSamples = 1;
    int testWidescreenFrame = -1;  // --test-widescreen F: switch native widescreen on/off after frame F
    int testWidescreenMode = -1;   // --test-widescreen F:MODE: switch to this HostWide mode instead
    // Frame interpolation test switches (host.cpp; --frame-interp RATE sets frame_interpolation=1 and
    // frame_interpolation_rate=RATE in an automated run): --interp-shots F0:F1:K writes, for each game
    // frame F0..F1, the K - 1 in-between pictures before it (shots/ip_<frame before>_<k>.png, at
    // k / K of the way) and the frame itself (shots/ip_<frame>_0.png), with the interpolation counts
    // of the frame in mmxcm.log (any run, also with --turbo); --interp-log FILE writes every picture
    // shown (time, game frame, blend position, blended or the display copy, the game time it shows) as
    // CSV. (K = 1: the counts only, no pictures.)
    int interpShotFrom = -1;
    int interpShotTo = -1;
    int interpShotSteps = 0;
    std::string interpLog;
    bool interpClock = false;    // --interp-clock: with VSync, too, the pictures go by the game's clock (refresh_pacing.h)
    bool testEarlyInput = false; // --test-early-input: the controller is read before the wait for the next frame only
    int testVsync = 0;           // --test-vsync N: vsync=N in an automated run
    int testFfFrom = -1;         // --test-ff F0:F1: the fast-forward key held for frames F0..F1
    int testFfTo = -1;
    std::string glyphs;          // --glyphs SET|FAMILY: the button prompts (also in automated runs)
    std::string glyphSheet;      // --glyph-sheet DIR: write the patched prompt images and quit
    std::string testPadFamily;   // --test-pad-family F: the device used last reads as family F
    std::string testFamilySwitch;  // --test-family-switch N:F,...: ... and changes to F at frame N
    std::string testPad;         // --test-pad F: a virtual controller of family F (input.cpp)
    std::string testPadInput;    // --test-pad-input FILE: its presses
    bool testPausedInput = false;  // ... or --window-shot-at has lines of paused frames (P12)
    bool testPadFeedback = false;  // --test-pad-feedback: controller feedback in an automated run, only to
                                   // the --test-pad controllers, which log every light bar colour, trigger
                                   // effect and trigger rumble they get (pad_feedback.h)
    std::string discordPipe;     // --discord-pipe NAME: the Discord client uses the pipes NAME0..NAME9
                                 // (a test server) instead of Discord's discord-ipc-0..9
    bool discordTest = false;    // --discord-test: the Discord client runs in an automated run (only
                                 // together with --discord-pipe: tests never reach the real Discord)
    int discordInterval = 0;     // --discord-interval MS: least time between two activities sent to a
                                 // test pipe (0: Discord's 5 s; ignored without --discord-pipe)
    // GBA radar test switches (gba_view.cpp; automated runs never open the radar window)
    int gbaTestMode = -1;        // --gba-radar off|overlay|window|headless (-1: the setting; 3 headless)
    int gbaTestPort = 0;         // --gba-port N: the GBA's socket 2..4
    int gbaConnectFrame = -1;    // --gba-connect F: after frame F the field menu's "Treasure Radar" choice
    int gbaBootFrames = 0;       // --gba-boot-frames N: the program transfer's length in GBA frames
    std::string gbaShot;         // --gba-shot FILE: the GBA screen (240x160) at exit
    int gbaShotEvery = 0;        // --gba-shot-every N: shots/gba_<frame>.png every N frames
    std::string gbaWindowShot;   // --gba-window-shot FILE: what the radar window shows, at exit
    bool gbaLog = false;         // --gba-log: every JOY bus transfer in the log
    // Test switches for the speed and sound options: --battle-speed X, --text-speed NAME,
    // --music-volume / --sfx-volume / --voice-volume / --movie-volume N and --music-pack DIR set
    // the option of that name in an automated run; --dump-movie-audio FILE writes the movies' sound
    // as the output mixes it (with the movie volume); --list-music [FILE] prints the song ids, or
    // writes them to FILE, and quits.
    std::string dumpMovieAudio;
    bool listMusic = false;
    std::string listMusicFile;
    bool musicPackTest = false;  // --music-pack: replacement music in an automated run as well
    // --null-audio: a hidden run gets a sound output after all, SDL's silent "dummy" device that
    // takes the sound at the real rate; the log then shows the output's speed and its gaps of
    // silence (battle_speed, fixed fast-forward speeds).
    bool nullAudio = false;
    // --music-thread: music pack files open on their loader thread as in a played game (automated
    // runs open them at once); --test-music-rescan F: the folder is read again at frame F (Rescan)
    bool musicThread = false;
    int testMusicRescanFrame = -1;
    // --sound-pack DIR: replacement sounds in an automated run as well; --test-sound-pack
    // F:off|on|rescan|again[,...]: at frame F the option off or on, the folder read again, the last
    // sound played again; --log-sounds: the number of every sound effect that starts in the log
    bool soundPackTest = false;
    std::vector<std::pair<int, std::string>> testSoundPack;
    bool logSounds = false;
    // --list-music-shuffle SEED: prints every place that starts a song with the song drawn for it and
    // quits; --test-music-shuffle F:SEED[,...]: music_shuffle on with that seed at frame F (0: off)
    int listMusicShuffle = 0;
    std::vector<std::pair<int, int>> testMusicShuffle;
    // Quick save test switches (quicksave.cpp)
    std::vector<std::string> testQuickSave;  // --test-quicksave F[,F...]: the quick save key after frame F
    std::vector<std::string> testQuickLoad;  // --test-quickload F[:auto][,...]: a confirmed quick load after F
    int testQuickLoadDialog = -1;  // --test-quickload-dialog F[:KEYS]: the quick load key and its confirmation
    std::string testQuickLoadKeys = "return";  // (KEYS: the keys that answer it, '+' between them)
    int testLoadPopup = -1;        // --test-load-popup F[:N]: the Gameplay tab's Load confirmation, Esc, F1
    int testLoadPopupSlot = 0;     // (N 1..10: of that save slot; 0: of the quick save)
    int testAutosave = -1;         // --test-autosave M: autosave on area change, at least M minutes apart
    // Achievements, statistics and the boss rush (achievements.cpp, bossrush.cpp)
    bool testAchievements = false;  // --test-achievements: written and shown in an automated run, debug
                                    // battles count, the log names every count
    int testBossRush = -1;          // --test-bossrush F[:all][:win]: a boss rush from the title after frame F
    bool testBossRushAll = false;   // ... with every boss, whatever the slot's chapter
    bool testBossRushWin = false;   // ... with the enemies kept at 1 life energy (tests only)
    int testBossRushCount = 0;      // ... :count=N: only the first N bosses (0: the whole list)
    int testWin = -1;               // --test-win F: from frame F on, enemies keep at most 1 life energy (tests)
    // Encounter rate and difficulty test switches (--encounter-rate, --difficulty, --enemy-hp,
    // --enemy-damage, --exp, --zenny set the settings keys): --test-encounter-count logs every
    // random encounter of the field and walks on instead of starting the battle; --test-difficulty
    // F:NAME switches the difficulty after frame F (a change in the middle of a battle).
    bool testEncounterCount = false;
    std::vector<std::pair<int, std::string>> testDifficulty;
    int testExtras = -1;            // --test-extras F: the settings menu's Extras tab after frame F (pictures)
    int testDispatch = -1;          // --test-dispatch F: a dispatch test fixture written after frame F, the Game
                                    // tab's pictures and the notice (dispatch.cpp; test only)
    std::string testRandomizerFlags;   // --randomizer CODE: the next new game with this randomizer or run code
    std::string testRandomizerTables;  // --randomizer-tables FILE: the tables of the randomizer options as text
    bool testRandomizerCodes = false;  // --test-randomizer-codes: the flags strings' self-test (log)
    int testRandomizerShop = -1;       // --test-randomizer-shop F[:KIND]: a shop of KIND (0..3) opens after frame F
    int testRandomizerShopKind = 0;
    int testChallengeRules = -1;       // --test-challenge HEX[:ID[:own][:forms][:true]]: the challenge rules of every game in play (challenge.h)
    int testChallengeFighter = -1;     // ... and Solo battles' chosen fighter (0 X .. 6 Axl)
    bool testChallengeOwnFinds = false;  // ... whose weapons alone are found
    bool testChallengeBossForms = false;  // ... who, if he is Axl, learns his forms boss by boss (axl_forms.h)
    bool testChallengeTrue = false;       // ... and with Ironman a lost battle ends the run (True Ironman)
    std::vector<int> testRandomizerBox;  // --test-randomizer-box F[,F...]: the area's boxes logged, X next to a closed one
    int testEncounterGroup = -1;         // --test-encounter-group REC: the group of record REC in every random encounter
    int testHang = 0;                    // --test-hang SECONDS: no frame for that long after frame 60 (crash.h)
    int testRandomizerUi = -1;           // --test-randomizer-ui F: the Extras tab's randomizer section tested after frame F
    std::string testLevelTable;     // --test-level-table FILE: every character's levels 1..150, checked, as text
    int testNgPlus = -1;            // --test-ngplus F[:SLOT]: New Game+ from memory card slot SLOT (1..8)
    int testNgPlusSlot = 0;         // ... after frame F, once the title screen waits (0-based here)
    // --test-ngplus-join F:ID[,F:ID...]: pl_add(ID) between two frames after frame F (a character
    // joining, as a story script adds one: 0..6, and the returns 17, 19, 33), pl_del(-ID) for a negative ID
    std::vector<std::pair<int, int>> testNgPlusJoin;
    std::string testNgPlusEnemies;  // --test-ngplus-enemies FILE: the table of the raised enemies, checked, as text
    int testAccessibility = -1;     // --test-accessibility F: the Graphics tab's Accessibility section after
                                    // frame F (pictures)
    int testLexicon = -1;           // --test-lexicon F: the lexicon written and counted in debug battles too,
                                    // and its pages after frame F (pictures)
    // Cheats (cheats.cpp): --test-cheats F opens the Cheats tab after frame F (pictures);
    // --test-cheat-action F:NAME[@F2][,NAME...] runs one-shot cheats after frame F, each at the first frame
    // it is allowed.
    int testCheats = -1;
    int testCheatActionFrame = -1;
    std::string testCheatActions;
    std::string shaderLog;       // --shader-log FILE: every shader set-up drawn with, as text (gx_shaderwarm.cpp)
    std::string testShaderSalt;  // --test-shader-salt TEXT: a comment in every shader, unknown to every cache
    std::string testShaderFail;  // --test-shader-fail context|compile: what the warm-up's thread cannot do
    int testPhotoFrame = -1;    // --test-photo F:FILE: the photo mode key after frame F, then FILE's commands
    std::string testPhotoScript;
    int testMenuPad = -1;       // --test-menu-pad F:N[:FPS]: the settings menu with the --test-pad controller for
    int testMenuPadFrames = 0;  // N paused frames after frame F, which --test-pad-input and --window-shot-at count on
    int testMenuFps = 0;        // ... the menu's frame rate as it sees it (0: the real one)
    int testTextureMenu = -1;   // --test-texture-menu F: the Graphics tab's texture pack section after frame F
    std::vector<std::pair<int, std::string>> windowShotsAt;  // --window-shot-at F:FILE: window pictures
};

HostConfig& host_config();

// Test scripts: the number of the first paused frame (P1), above every frame of a run.
constexpr u32 kPausedFrame = 1000000000;

// Presents the current display copy, paces to 60 Hz and pumps events.
// Returns false once the user closed the window.
void host_frame();
bool host_quit_requested();
// The game ends after this frame, the way it does when its window is closed (settings, statistics, shader
// cache ...; a memory card save under way is finished first). `from` says in the log who asked.
void host_quit(const char* from);
u32 host_frame_count();

// Controller state for pad channel 0..3 in PADStatus layout (input.cpp).
struct PADStatus;
void host_read_pad(int chan, PADStatus* status);
void host_rumble(int chan, bool on);
// A controller is in pad channel 0..3 (SIProbe).
bool host_pad_connected(int chan);

// Path of a file on the disc (relative to files/).
std::filesystem::path host_disc_path(const char* name);
// Directory for memory card saves beside the executable.
std::filesystem::path host_save_dir();
// The folder of the executable (settings.ini, save/).
std::filesystem::path host_exe_dir();

// ---- settings menu support
// Changes the settings menu asks for; host_frame carries them out between frames (never while
// the menu is being built).
enum HostRequest : u32 {
    kRequestDisplayMode = 1u << 0,  // fullscreen, fullscreenMode, fullscreenRes
    kRequestWindowSize = 1u << 1,   // windowWidth x windowHeight (windowed)
    kRequestScale = 1u << 2,        // internal resolution: host_request_scale
    kRequestMsaa = 1u << 3,         // MSAA samples: host_request_msaa
    kRequestWidescreen = 1u << 4,   // native widescreen as HostConfig::widescreen says
};
// HostConfig::widescreen: the shape of native widescreen. Off and 16:9 are the old 0 / 1 of
// settings.ini; auto follows the window's shape (fullscreen: the display's), 4:3 to 32:9.
enum HostWide { kWideOff = 0, kWide16x9 = 1, kWide21x9 = 2, kWide32x9 = 3, kWideAuto = 4 };
// The logical EFB width (gx_present.h) a widescreen mode asks for at an internal resolution: 640
// off, 854 / 1138 / 1706, auto from the window's size now (narrower where the render targets would
// not fit at that internal resolution).
int host_wide_width(int mode, int scale);
// The same at the internal resolution in use, and for HostConfig::widescreen.
int host_wide_width(int mode);
int host_wide_width();
// The HostWide mode of a logical EFB width (kWideAuto for a width no fixed mode has).
int wide_mode(int width);
// The shape of a logical EFB width for the menu: "4:3", "16:9", "21:9", "32:9" or "2.37:1".
std::string host_wide_shape(int width);
void host_request(u32 requests);
void host_request_scale(int scale);
// (a scale, an MSAA and a widescreen request of the same frame are carried out together:
// gx_set_targets)
void host_request_msaa(int samples);
// The MSAA level for wanted samples at internal resolution scale (width: the logical width of the
// render targets, 640 or native widescreen's), out of the levels the settings menu offers: the
// largest power of two up to wanted that the graphics card supports and whose render targets fit
// next to the internal resolution in the memory the menu allows (kGxTargetBudget); 1 (off) if
// none.
int host_msaa_level(int wanted, int scale, int width);
// Every key and controller input held right now is ignored by host_read_pad until it was released
// once (the key or button that closed the settings menu must not reach the game).
void host_mask_held_inputs();
// The current display mode of the window: 0 windowed, 1 borderless, 2 exclusive fullscreen.
int host_display_mode();
struct SDL_Window;
SDL_Window* host_window();
// The fast-forward key is on (not --turbo); its speed is HostConfig::ffSpeed.
bool host_fast_forward();
// Why the game waits apart from the settings menu: the pause key or the window in the background.
enum HostPause { kNotPaused, kPausedByKey, kPausedInBackground };
HostPause host_player_pause();
// Where the screenshot key saves its pictures (screenshot_folder, or "screenshots" beside the exe).
std::filesystem::path host_screenshot_dir();
// The working directory at start: mmxcm.log is written there.
std::filesystem::path host_log_dir();
// The window picture with the overlay (--window-shot), for test switches of other modules.
bool host_window_shot(const std::string& path);
// The screenshot key: the display copy (photo: photo mode's picture, the in-between display copy) as
// a PNG in the screenshot folder, with a notification; returns the file name, empty when it could
// not be written. host_save_picture writes the same picture to `path` (test switches).
std::string host_take_screenshot(bool photo);
bool host_save_picture(const std::string& path, bool photo);
// The character of a key (an SDL scancode) without modifiers, as the keyboard layout itself says; 0: none
// known. SDL's own key map asks ToUnicode, which adds a dead key (^) that any program on the PC left
// pending at that moment to the key's character: SDL then has U+FFFD for that key.
u32 host_key_character(int scancode);
// Opens a folder in Explorer or a file with its program (host_shell.cpp).
bool host_open(const std::filesystem::path& path);

[[noreturn]] void host_fatal(const char* fmt, ...);
