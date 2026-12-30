# Developing

Building and packaging MMXCM_PC, its command line and test switches, and how
changes are checked. How the port works inside is in
[ARCHITECTURE.md](ARCHITECTURE.md), the features from a player's side in
[MANUAL.md](MANUAL.md), and the rules for working on the code in
[AGENTS.md](../AGENTS.md).

- [Building](#building)
- [Packaging](#packaging)
- [Game data](#game-data)
- [Automated runs](#automated-runs)
- [How runs are verified](#how-runs-are-verified)
- [The list of shader set-ups](#the-list-of-shader-set-ups)
- [Command line](#command-line)
- [Logs and crash files](#logs-and-crash-files)

## Building

You need Windows 10/11 and Visual Studio 2022 or newer with the "Desktop
development with C++" workload (the MSVC x86 tools, CMake and Ninja are part of
it).

```bat
scripts\build.cmd
```

The script sets up the 32-bit (x86) compiler environment and builds
`build\x86-Release\MMXCM_PC.exe`. The build must be 32-bit because the original
data formats store 32-bit pointers. `Debug` or `RelWithDebInfo` as an argument
builds that configuration, a second argument names another build folder.

SDL3, Dear ImGui and the decoders for compressed disc images (Zstandard, zlib,
bzip2 and the LZMA SDK decoder) are fetched by CMake at pinned versions, or
taken from `work/deps/sdl3`, `work/deps/imgui`, `work/deps/zstd`,
`work/deps/zlib`, `work/deps/bzip2` and `work/deps/lzmasdk` for offline builds.

SDL sees the Switch 2 Pro Controller and the GameCube controller adapters
(Nintendo WUP-028, Mayflash in "Wii U" mode) only through libusb (LGPL 2.1),
which it loads at run time as `libusb-1.0.dll`. `scripts\build_libusb.cmd`
downloads libusb 1.0.30 (checked against its SHA-256), builds the DLL with
libusb's own Visual Studio project (Win32, static C runtime) and puts the
header, import library, DLL, licence and source archive into
`work/deps/libusb`. When that folder exists, CMake builds SDL with libusb and
copies the DLL next to `MMXCM_PC.exe`. Without it the game builds and runs the
same, only without those two kinds of controllers.

## Packaging

```bat
scripts\package.cmd
```

builds the Release configuration and writes
`dist\MMXCM_PC-<version>-<commit>-win32.zip` for players: the executable, its
PDB (crash logs then name the functions), `libusb-1.0.dll` with its source
archive in `third_party_source/` (LGPL), the commented `settings.ini` and the
short `README.txt` from `scripts/package/`, and the licence texts. No game data
is packed.

## Icon

`res/mmxcm.ico` goes into the executable through `res/mmxcm.rc`; SDL takes it from
there for the windows and the taskbar. `py -3 scripts/make_icon.py` draws it
(numpy and Pillow; `--png FILE SIZE` writes one picture). It is our own drawing:
nothing in it may come from the game.

## Game data

A played game asks for the disc image on its first start
([Manual](MANUAL.md#the-game-data)). `--extract-disc IMAGE` does the same
without a window, and `--data DIR` or `path=` in `settings.ini` names a folder
that is already extracted (`sys/main.dol`, `sys/boot.bin` and `files/`, the
layout of Dolphin's Extract Entire Disc). The format of an image is recognised
by its contents. Wii images and WBFS files are refused. Automated runs never
ask: without game data they stop with an error.

## Automated runs

A run started with `--frames`, `--hidden`, `--input`, `--turbo`,
`--shot-every` or `--screenshot` is an automated run:

- It has no settings menu and never writes `settings.ini`. The keys that came
  with the menu are ignored (they keep their defaults), so no option reaches
  the pictures by accident. The switches below set single options for a run.
- The older keys `scale`, `width`, `height`, `fullscreen`, `stretch`,
  `deflicker`, `language`, `dvd_timing` and `path` still apply. The folders of
  comparison runs set `deflicker=1` that way. The menu writes some of these keys
  (Apply saves `scale` at once), so play from another folder than the one of
  comparison runs. The log names each of these keys that differs from its
  default.
- `--frames` runs keep the window hidden and the sound off unless `--show` is
  given.
- The button prompts are always the game's own images, no music or texture pack
  is loaded, remembered cheats stay off, nothing is sent to controllers, and
  Discord is never contacted. Achievements and the lexicon count in memory only.

## How runs are verified

1. An input script (`--input FILE`, one `FRAME BUTTON DURATION` per line) plays
   the way to the place in question, `--frames N` ends the run, `--shot-every N`
   writes pictures and `--dump-audio FILE` the sound. `--boot 4` starts right in
   the debug battle menu, `--boot 1` in the debug stage select.
2. The same script runs before and after a change. A change that should not
   alter the game gives the same pictures, the same sound and the same random
   decisions, bit for bit, with its option off. With the option on, only what it
   is meant to change may differ.
3. The original game in Dolphin is the reference for everything the original
   has: the same inputs run there as an input movie, and the pictures are
   compared with Dolphin's frame dumps. The port runs with `--dvd-timing
   --console-boot` then, so inputs reach both at the same moment after a load.
4. The checks of a single feature have switches of their own (`--test-...`),
   which log what they find.

Details, the profiler and the Dolphin settings are in
[ARCHITECTURE.md, Testing](ARCHITECTURE.md#testing). `settings.ini` keys are
explained in [`scripts/package/settings.ini`](../scripts/package/settings.ini).

## The list of shader set-ups

`src/platform/gx/gx_shader_states.inc` lists the shader set-ups that are compiled
ahead of time (docs/ARCHITECTURE.md, "Shaders prepared ahead"). It only has to be
renewed when a change makes the game draw with a new one; a missing row costs one
compilation during play, which the player's own `shader_cache.bin` then remembers.
Record runs that reach the new drawing code and add their logs:

```bat
MMXCM_PC.exe --hidden --null-audio --turbo --boot 4 --frames 3000 --input battle.txt --shader-log states\battle.txt
py scripts\shader_states.py states
```

The script takes log files or folders of them, keeps the rows of the list
(`--fresh` starts anew), adds new ones, each also with the other fog types and alpha
tests and with its texture scrolling or still, and needs no game data. A run whose log
says `compiled` with `--shader-warmup` and a row the list does not have shows
what is missing.

## Command line

"Test switch" marks options that exist for checks only. "As `--test-settings`"
means that the run uses the settings menu's keys and the overlay although it is
an automated one.

### Starting the game

| Option | Meaning |
| --- | --- |
| `--data DIR` | extracted game folder |
| `--extract-disc IMAGE` | extract a GameCube disc image (`.iso`, `.gcm`, `.rvz`, `.wia`, `.gcz`, `.ciso`, NKit) into `GameData` next to the executable, save `path=` in `settings.ini` and quit (exit code 0, or 1 with the error in the log) |
| `--extract-to DIR` | target folder for `--extract-disc` instead of `GameData` |
| `--fullscreen`, `--scale N`, `--language N` | as in `settings.ini` |
| `--list-music [FILE]` | print the song ids for music packs with their names and where they play, or write them to FILE, and quit |
| `--list-music-shuffle SEED` | print every place that starts a song (areas, random and event battles, title, menus, scenes) with its own song and the one the music shuffle draws for it with SEED, check the rules of 20000 drawings, and quit (exit code 1 when one is broken) |
| `--dvd-timing` | as `dvd_timing` in `settings.ini` |

### Scripted runs and recordings

| Option | Meaning |
| --- | --- |
| `--frames N` | quit after N frames (such runs keep the window hidden and the sound off) |
| `--show`, `--hidden` | show the window of a `--frames` run / hide any run |
| `--turbo` | run without frame pacing |
| `--input FILE` | play a recorded input script (`FRAME BUTTON DURATION` per line; `GBA_A`, `GBA_B`, `GBA_L`, `GBA_R` press the GBA radar's buttons; `P2_` before a button name (`P2_A`, `P2_R`...) presses it on controller 2, which then counts as connected: the game reads it only with `debug_controller2=on`; `STICK:x,y` and `CSTICK:x,y` tilt the control stick and the C stick, -100..100 each, y up positive) |
| `--shot-every N`, `--shot-from N`, `--screenshot FILE` | write screenshots (to `shots/`; `--shot-from` skips the frames before N) |
| `--window-shot FILE` | write the window picture (picture options and overlay included) when the run ends |
| `--window-shot-at F:FILE` | the window picture with the overlay after frame F (repeatable); `P12:FILE`: after the 12th paused frame |
| `--dump-audio FILE.wav` | record the mixed sound output |
| `--dump-ram N` | write the game's memory after frame N to `dumps/` (repeatable; for comparing runs) |
| `--dump-movie-audio FILE.wav` | record the movies' sound as the output mixes it (with `movie_volume`) |
| `--null-audio` | test switch: a hidden run gets SDL's silent `dummy` sound device, which takes the sound at about the real rate (for the sound statistics of `--battle-speed`) |
| `--boot 1` / `--boot 4` | start in the debug stage select / debug battle menu |
| `--boot 5` … `--boot 8` | the other debug menus: sound test, cut-scene menu, face viewer, dialogue test |
| `--console-boot` | boot in PAL 50 Hz like the console until the 60 Hz question, so the boot takes as long as there (comparison runs; without the question, held B at boot, the game stays at 50 Hz) |
| `--force-seed N` | the game's random state is reset to N every frame (comparisons with other runs) |
| `--ar FILE` | Action Replay codes in Dolphin's text format (`$Name`, then `XXXXXXXX YYYYYYYY` lines), run every frame like Dolphin does; for comparison runs against Dolphin |
| `--test-win F` | test switch: from frame F on, the enemies of every battle (story, random, debug) keep at most 1 life energy, so one hit defeats them (for tests that have to get past a battle, such as an event battle followed by a cut scene; another switch in the place of F: from frame 0, with a warning in `mmxcm.log`) |
| `--test-hang SECONDS` | test switch: after frame 60 the game presents no frame for SECONDS while it writes the log and uses the heap all the time; the hang watchdog must report it after 5 seconds (stack in `mmxcm.log`, minidump) and the game must go on afterwards (`hang: test: over`) |
| `--debug-text`, `--trace-tasks N`, `--trace-draw N`, `--trace-gx N` | development diagnostics (`--trace-gx`: every GX draw of frame N with its blend, TEV and colour state in `mmxcm.log`) |
| `--check-be` | test switch: logs (`be-check:` in `mmxcm.log`) every native consumer (`draw_poly`, the `disp_*` draw helpers, the matrix and vector library, GX matrix, array, light and texture calls) handed memory the port keeps big-endian (DOL data, archive memory, ...) or a big-endian reader handed native memory (`draw_poly`'s quads and lines: words that look byte-swapped for the order they are read in), once per consumer and caller, with the region, the scene, the callers and the first values read both ways; a summary when the run ends (docs/ARCHITECTURE.md, memory model) |

### The settings menu and settings.ini

| Option | Meaning |
| --- | --- |
| `--test-settings` | an automated run that still uses the settings menu keys of `settings.ini` and the overlay (never writes the file) |
| `--test-save` | as `--test-settings`, but the menu and the exit write `settings.ini` as in a played run (to test the file round trip in a scratch folder) |
| `--test-save-all` | as `--test-save`, and every key counts as changed: the exit writes each one as it was read (the whole file's round trip) |
| `--open-settings N` | as `--test-settings`, and opens the settings menu after frame N for 130 paused frames: shows each page and writes its window picture as `settings_menu_<page>.png` (graphics, capture, keyboard, gamepad, hotkeys, audio, audio_end, gameplay, gameplay_end, gameplay_gba, game, about, about_end; `_end` is the page scrolled down, `gameplay_gba` the Gameplay page scrolled to the GBA radar, `game` the Game tab with the running game's dispatches, or "No game runs" on the title), binds Tab to Walk and a controller's left shoulder to Z from synthetic events on the way (logged), then closes it. Then the pause key pauses the game with the fast-forward key held, the screenshot key saves a 4:3 picture into the screenshot folder, `settings_menu_paused.png` shows the "Paused" box, the fast-forward mark and the notification, and the pause key continues the game |

### Picture

| Option | Meaning |
| --- | --- |
| `--aniso N` | anisotropic filtering N (also in automated runs) |
| `--msaa N` | MSAA with N samples (2, 4 or 8; also in automated runs; lowered like the `settings.ini` value when the card or the 512 MB limit does not allow it) |
| `--widescreen [SHAPE]` | native widescreen (as `widescreen=1`, or SHAPE: `16:9`, `21:9`, `32:9`, `auto`; also in automated runs, whose screenshots are then 854x448, 1138x448 or 1706x448 times the internal resolution) |
| `--widescreen-hud MODE` | test switch: `widescreen_hud` for this run (`center`, `edges` or `16:9`), also in automated runs |
| `--test-rescale F:S` | switch the internal resolution to S after frame F (the live change of the settings menu) |
| `--test-msaa F:N` | switch MSAA to N samples (1 = off) after frame F (the live change of the settings menu; with `--test-rescale` at the same frame both change in one step, as with Apply; N is lowered like `--msaa` to a level the menu offers) |
| `--test-widescreen F[:SHAPE]` | switch native widescreen on (16:9; off with `--widescreen`), or to SHAPE (`0`, `16:9`, `21:9`, `32:9`, `auto`), after frame F (the live change of the settings menu) |
| `--hd-font [MODE]` | test switch: `hd_font=on`, or MODE (`off`, `on`, `over_pack`), also in automated runs (the font pages rebuilt at the internal resolution; `mmxcm.log` names each rebuild with its size and time, and which font is shown when a texture pack has one) |
| `--shader-cache` | test switch: `shader_cache.bin` next to the exe is read and written (`shader_cache=1`), also in automated runs |
| `--shader-warmup` | test switch: the known shaders are prepared in the background (`shader_warmup=1`), also in automated runs; `mmxcm.log` gives their number and the time |
| `--shader-log FILE` | test switch: a line is added to FILE for every shader set-up the run draws with: its row (see [The list of shader set-ups](#the-list-of-shader-set-ups)), the variant (1 MSAA, 2 vertex blend of frame interpolation), the frame, how the program came (`ready` from the background, `loaded` from the file, `compiled`) and the milliseconds the main thread spent on it |
| `--test-shader-fail WHAT` | test switch for the fallback of `--shader-warmup`: `context`, the driver refuses the background thread's OpenGL context; `compile`, the thread cannot make any shader. The pictures stay the same: the main thread makes the shaders |
| `--test-shader-salt TEXT` | test switch: every shader gets a comment with TEXT, so neither `shader_cache.bin` nor the driver's own cache knows it (a new TEXT measures a first start) |
| `--texture-pack DIR` | test switch: the texture pack folder DIR (`texture_folder`, holding `GXRP08/` ...) with `texture_pack=1`, also in automated runs; the log names each file used and the counts at exit |
| `--texture-pack-async` | test switch: the pack's images are read in the background as in played games (`texture_pack_async=1`), also in automated runs, whose pictures then depend on the PC's speed |
| `--texture-dump` | test switch: `texture_dump=1` also in automated runs (into `textures_dump/<GameID>/` next to the exe) |
| `--test-menu-pad F:N[:FPS]` | as `--test-settings`; after frame F the settings menu opens for N menu frames, and the script of `--test-pad-input` and the pictures of `--window-shot-at` count on through them (F + 1, F + 2 ...), so a `--test-pad` controller walks through the menu. When the script's `back` closes the menu early, the game's own frames play the script from F + 1 on, and at its `back` the menu opens again and goes on from there (`--frames` must reach that far). With FPS the menu sees that frame rate and runs without waiting. `menu_pad.csv` lists every menu frame: tab, scroll position and end of the page and of the first area in it that scrolls by itself, the focused window and item and its place, open popups |
| `--test-texture-menu F` | as `--test-settings`; after frame F the settings menu opens at the Graphics tab scrolled to its texture pack section and writes its window picture `texture_pack_menu.png`, then it closes |
| `--color-filter NAME`, `--color-filter-strength N`, `--menu-scale N`, `--reduce-flashing` | test switches: `color_filter`, `color_filter_strength`, `menu_scale`, `reduce_flashing=1` for this run, also in automated runs (with `--reduce-flashing`, `mmxcm.log` names each full-screen flash it dims: `accessibility:`) |
| `--test-accessibility F` | as `--test-settings`; after frame F the settings menu opens at the Graphics tab scrolled to its Accessibility section: window pictures `accessibility_menu.png` and `accessibility_graphics_top.png` (the tab's top), then it closes |
| `--test-photo F:FILE` | test switch: after frame F the photo mode key is pressed (unless a controller combination of `--test-pad-input` asked for photo mode already); while photo mode is on, one command of FILE (`#` comments) runs per picture: `dump` (every draw and copy of the recorded frame with its priority and part: shadow pass, scene 3D, screen effect, HUD; `photo dump:` in `mmxcm.log`), `shot NAME` (the photo camera's picture as `shots/photo_NAME.png`), `window NAME` (the window picture with the help panel, `shots/photo_NAME_window.png`; needs the overlay: `--test-settings`), `reset`, `move X Y Z` (units along the camera's right, up and forward axes), `rise U` (along the world's up axis), `turn YAW PITCH ROLL` (degrees: left, up, the camera's top to the right), `zoom F`, `hud 0/1`, `panel 0/1`, `key NAME` (an SDL key name pressed through the event queue: `H`, `F12`, `Escape`...), `wait N` (pictures), `where` (the camera's place and the time in the log), `exit` (the photo mode key); a script that ends while photo mode is still on ends it in an automated run (with a warning in the log) |

### Frame interpolation, pacing and profiling

| Option | Meaning |
| --- | --- |
| `--frame-interp RATE` | test switch: `frame_interpolation=1` with `frame_interpolation_rate=RATE` (`auto`, `120`, `144`, `240`) in an automated run (paced runs only: not with `--turbo`); every 2 seconds `mmxcm.log` gives the game frames and the pictures shown a second, the in-between ones, the time a game frame and an in-between picture took and the gaps between two pictures (`frame interpolation:`) |
| `--interp-shots F0:F1:K` | test switch: for each game frame F of F0..F1 the K - 1 in-between pictures before it (`shots/ip_<F-1>_<k>.png`, k / K of the way from frame F-1 to F; the frame's own picture where the two cannot be blended, as the window shows it) and the frame itself (`shots/ip_<F>_0.png`), with the frame's interpolation counts in `mmxcm.log` (`interp frame F:` draws found, jumped, blended, camera turn and move, cut, movie...); K = 1: the counts only. Works in any run, `--turbo` too, and does not change the game's frames (without MSAA bit for bit; with MSAA single pixels by 1, as between two runs without it) |
| `--interp-log FILE` | test switch: every picture shown with frame interpolation as CSV (time in ms, frame, blend position, in-between or not, the time on the game frames' time line the picture shows in ms, when its swap started, when it is on the display (`--test-swap-block`; else the end of the swap) and when the controller was read for it; while it is off for now, such as in the timed presses of an Action Trigger, the frames shown at once with blend position 1), and every game frame in `FILE.frames.csv` (when it was due, let go and done, when the controller was read for it, the thread's CPU time, the sound output's counts); both are written when the run ends |
| `--interp-timed-inputs off\|on` | test switch: `frame_interpolation_timed_inputs` for this run; `mmxcm.log` names the frames where frame interpolation stops and resumes around the timed presses (`off for now (an Action Trigger or a Final Strike reads timed presses) at frame N`, `on ... (timed presses over) at frame N`) |
| `--interp-clock` | test switch: with VSync, too, frame interpolation's pictures go by the game's clock instead of the display's refreshes, for comparisons |
| `--test-early-input` | test switch: the controller is read only before the wait for the next frame, as up to version 0.2.0, for comparisons |
| `--test-vsync N` | test switch: `vsync=N` in an automated run (which has none otherwise; a hidden window waits for the display as well) |
| `--test-swap-block HZ[:MS[:MODE[:GPU]]]` | test switch: every picture waits for the next refresh of a simulated display of HZ, and each game frame takes MS milliseconds longer (a slower PC), to check the pacing of `battle_speed`, fast-forward and frame interpolation in a hidden run. MODE `0` (default): VSync forced in the driver, the wait in the swap; `1`: the `vsync` setting on; `2` and `3`: the same as `1` and `0`, but the driver waits in the drawing after the swap; `4`: as `1`, but the driver takes 3 pictures before the swap waits. GPU: the milliseconds a simulated graphics card needs for each game frame (a picture is done after them) |
| `--test-ff F0:F1` | test switch: the fast-forward key held for frames F0..F1 |
| `--perf-log FILE` | test switch: one CSV row per game frame with the time of its phases (task loop, draw commands and GX backend, display copy, alarms and sound, `host_frame`, in-between pictures, waiting) and of the GX backend's parts (shader lookup, uniforms, texture checks, vertex upload, draw calls, EFB copies, Z peeks, frame interpolation's record, the end of its frame and the wait for its matching thread (`match_wait`), replays, present, overlay, swap) in ms, and counters (draws, vertices, programs, texture checks...), for the game's frame and its in-between pictures |
| `--perf-sample FILE` | test switch: a sampling profile of the main thread (about 1000 samples a second): functions by exclusive and inclusive samples and the time in libraries and the driver by caller, overall and per phase (needs `MMXCM_PC.pdb` beside the executable) |
| `--perf-range F0:F1` | test switch: `--perf-log` and `--perf-sample` only for game frames F0..F1 |

### Sound and music

| Option | Meaning |
| --- | --- |
| `--music-volume N`, `--sfx-volume N`, `--voice-volume N`, `--movie-volume N` | test switches: the volume of that part of the sound for this run, also in automated runs |
| `--music-pack DIR` | test switch: replacement music from DIR, also in automated runs (which otherwise never load one; the log gives the time each file took to open and, in automated runs, each loop jump) |
| `--music-thread`, `--test-music-rescan F` | test switches: music pack files open on their loader thread as in a played game; the music folder is read again at frame F (Rescan) |
| `--sound-pack DIR` | test switch: replacement sound effects from DIR, also in automated runs (which otherwise never load any; they read the folder at once, or on the loader thread with `--music-thread`) |
| `--test-sound-pack F:WHAT[,...]` | test switch: at frame F the option `off` or `on`, the folder read again (`rescan`), or the last sound played again (`again`, as the menu's Play) |
| `--log-sounds` | test switch: `mmxcm.log` names every sound effect that starts with its number, frame, length and the file that replaces it |
| `--music-shuffle SEED`, `--test-music-shuffle F:SEED[,...]` | test switches: music shuffle with that seed, also in automated runs (the log names each song that plays from another song's files); on with SEED, or off with 0, after frame F |

### Controllers and button images

| Option | Meaning |
| --- | --- |
| `--glyphs SET` | the button prompt set for this run, also in automated runs (which otherwise always keep the game's own images): `automatic`, `gamecube`, `xbox`, `playstation`, `nintendo`, `keyboard`, or a controller family (`ps4`, `ps5`, `switch`, `switch2`, `wiiu`, ... as for `--test-pad-family`): that family's automatic prompts as the device used last |
| `--glyph-sheet DIR` | writes every button image page (`gx_glyphs.cpp`) patched for every controller family with the default bindings, cropped and 4x (the help controller pages whole), as `DIR/<family>/<texture>[_<language>].png` (a file per language where the language's image or entries differ; `gamecube/` holds the originals), and quits |
| `--test-pad-family F` | the device used last reads as family F without hardware (prompts, binding set, the Gamepad page): `keyboard`, `xbox`, `ps4`, `ps5`, `switchpro`, `switch2pro`, `wiiupro`, `gamecube`, `generic` |
| `--test-family-switch N:F[,N:F...]` | from frame N on the device used last reads as family F (switches the automatic button prompts during a run: `--glyphs automatic`) |
| `--test-pad F` | attaches a virtual SDL controller of family F with the USB IDs and name of the real one, so it goes through the same detection and binding set; every change of player 1's controller state is logged (`test controller: frame N: buttons ...`). `F@D,F@D...`: several controllers, each pressing the `--test-pad-input` script D frames late (D 0: one controller seen twice, as with DS4Windows; a larger D: a hand-over) |
| `--test-pad-feedback` | the controller feedback (light bar, adaptive triggers, trigger rumble) in an automated run, only to the `--test-pad` controllers, which then report a light bar, trigger effects and trigger motors to SDL and log every colour, effect report (47 bytes: the valid flags, then the right and the left trigger effect) and trigger rumble they get (`test controller #N: frame F: ...`); the feedback's scene changes and moments are logged as `controller feedback: frame F: ...` |
| `--test-pad-input FILE` | presses for the `--test-pad` controller: `FRAME INPUT[+INPUT] DURATION` per line with SDL names (`a b x y` = south east west north, `start`, `rightshoulder`, `misc3`, `dpup` …, `lefttrigger` fully pulled or `lefttrigger=16384`, `leftx=-32768`); with the presses of an `--input` script at the same frames the run is bit-identical to it; `P12` as the frame: the run's 12th paused frame, so a script can work the F1 menu (keep A off the "Open" buttons there: they open a window on the desktop). Besides the controller's inputs: `key:NAME` (a keyboard key held, SDL's name for it with `_` for a space), `text:ABC` (typed into a text box), `mouse:X,Y` (the pointer there, in window pixels), `click:X,Y` (there with the left button held; `mouse:` lines meanwhile drag, and a tab needs one a frame before), `wheel:N` (N notches, negative: down), `unplug` (the `--test-pad` controllers are gone for DURATION frames), `unfocus` (the window has no focus). With `--test-pad`, `mmxcm.log` names the frames where fast-forward begins and ends and the time between (`test: fast-forward on at frame N`) |

### Game Boy Advance radar

| Option | Meaning |
| --- | --- |
| `--gba-radar MODE` | the GBA radar for this run, also in automated runs: `off`, `overlay`, `window` (automated runs never open the window: the GBA is connected, the corner picture stays off) or `headless` (connected, nothing shown) |
| `--gba-port N` | the GBA's controller socket (2, 3 or 4) for this run |
| `--gba-connect F` | after frame F the field menu's Treasure Radar choice (the game's start request, without the menu) |
| `--gba-boot-frames N` | the program transfer takes N GBA frames (default 240, about 4 seconds) |
| `--gba-shot FILE`, `--gba-shot-every N` | write the GBA screen (240×160) when the run ends / every N frames as `shots/gba_<frame>.png` |
| `--gba-window-shot FILE` | write the radar window's picture (`gba_window_width` × `gba_window_height`) when the run ends; with `gba_radar=window` an automated run then opens the window hidden and reads the picture back from its renderer |
| `--gba-log` | every link cable transfer, beep and zoom of the GBA in `mmxcm.log` |

### Discord

| Option | Meaning |
| --- | --- |
| `--discord-pipe NAME` | Discord Rich Presence uses the pipes `\\.\pipe\NAME0` … `NAME9` (a test server such as `work/discord/fake_discord.py`) instead of Discord's `discord-ipc-N`; names starting with `discord-ipc` are refused |
| `--discord-test` | starts the Discord client in an automated run, only together with `--discord-pipe`; without it the client stays off in every run, interactive ones included, so a test never reaches the real Discord; every presence text is logged |
| `--discord-interval MS` | the least time between two activities sent to a `--discord-pipe` server (default 5000, Discord's limit) |

### Battles, field and difficulty

| Option | Meaning |
| --- | --- |
| `--auto-battle MODE`, `--auto-battle-bosses MODE` | test switches: `auto_battle` (`off`, `attack`, `repeat`) and `auto_battle_bosses` (`pause`, `continue`) for this run; automated runs keep auto battle off without the first. It still waits for a push of the C stick (`CSTICK:x,y` in an `--input` script) |
| `--battle-info MODE` | test switch: `battle_info` (`off`, `hp`, `full`) for this run; automated runs keep `off` without it. A `save/lexicon.json` in the run folder decides which enemies `full` shows as known |
| `--battle-info-enemies WHO` | test switch: `battle_info_enemies` (`target`, `all`) for this run; automated runs keep `target` without it |
| `--battle-speed X`, `--text-speed NAME` | test switches: `battle_speed` / `text_speed` for this run, also in automated runs (each change of the battle state is logged with the frames and the frame rate of the state before it, Action Triggers and Final Strikes too, and every 120 battle frames the frame rate, the frames shown and, with `--null-audio`, the sound output's speed, gaps and dropped frames: `battle speed:` in `mmxcm.log`) |
| `--action-trigger-time X` | test switch: `action_trigger_time` (`off`, `1.5`, `2`) for this run, also in automated runs |
| `--encounter-rate N`, `--difficulty NAME`, `--enemy-hp N`, `--enemy-damage N`, `--exp N`, `--zenny N` | test switches: `encounter_rate`, `difficulty`, `enemy_hp`, `enemy_damage`, `exp`, `zenny` for this run, also in automated runs (`mmxcm.log` names each enemy's life energy, each hit on the party in automated runs and the results' EXP and zenny when they are changed: `difficulty:`) |
| `--fighters N`, `--spider-stays on` | test switches: `battle_fighters` / `spider_stays` for this run, also in automated runs (who fights, the full party after the battle, and Spider joining or leaving are logged: `party:`) |
| `--test-encounter-count` | test switch: every random encounter of the field is logged (`test: random encounter N`) and the walk goes on instead of starting the battle (the encounter counters reset as at a battle) |
| `--test-difficulty F:NAME[,F:NAME...]` | test switch: the difficulty becomes NAME after frame F (a change in the middle of a battle, between two battles); NAME can also be the four values of a custom one, `LIFE/DAMAGE/EXP/ZENNY` (`400/100/400/400`) |

### Field menu, load recap, chest markers and dispatch

| Option | Meaning |
| --- | --- |
| `--pause-extras` | test switch: the field menu's Extras entry (`pause_menu_extras=on`) in this run; automated runs (`--frames`, `--input`, `--turbo` ...) keep the original field menu without it |
| `--exit-entry` | test switch: the title menu's entry "Exit game" in this run; automated runs keep the original menu without it (`quit: ...` in `mmxcm.log` names the way a run was left) |
| `--load-recap` | test switch: the load recap (`load_recap=on`) in this run; automated runs show no recap without it (`load recap:` in `mmxcm.log` names what it shows) |
| `--chest-markers` | test switch: the chest markers on the field minimap (`chest_markers=on`) in this run; automated runs draw none without it |
| `--checklist-log` | test switch: at the first free field frame every chest and hidden item of the Extras page Checklist is logged with its area, flag, item and state (`checklist: ...`), then for every area entered the pickups the game built there against the page's table (`checklist: live pickups in stage S area A: ... -> match`) |
| `--objective-log` | test switch: each change of the next objective while Mega Man X walks freely in the field is logged (`objective: chapter N stage S area A -> rule "text" (place)`), for checks of story states |
| `--test-dispatch F` | as `--test-settings`; a test fixture for the Mettaur dispatch timers (test only: it writes the game's dispatch state, which no played run does): at the first frame from F on where a game runs, a window picture of the Game tab with the game's own state (`dispatch_before.png`), then destinations 0..5 get every state the Game tab shows (away with 15 s left, away with 27:50 left, back with results waiting, available, explored, time over) with units, from the play time of that frame. Window pictures of the Game tab 2 frames later (`dispatch_away.png`), 602 frames later (`dispatch_away_later.png`, 10 s less), of the notice when the first time runs out 900 frames after the fixture (`dispatch_notice.png`) and 1000 frames after it (`dispatch_back.png`, then the names in the game's language: `dispatch_game_language.png`); `mmxcm.log` names each state with its time left (`dispatch: test:`). With a quick save: `--input work/in_qs_title.txt --test-quickload 850 --test-dispatch 1000`. With `--pause-extras` and an `--input` script that opens the field menu's Extras page before F (Y, Up, A), that page shows the same states (`--shot-every`), and the Game tab's pictures show it behind the settings menu |

### Quick save and save slots

| Option | Meaning |
| --- | --- |
| `--test-quicksave F[,F...]` | test switch: the quick save key after frame F (saved, or the reason it is refused, in `mmxcm.log` with the state saved: chapter, stage, area, entrance, position, play time, party, and CRCs of the event flags, the status block and the rest of the save data) |
| `--test-quickload F[:auto\|:slotN][,...]` | test switch: a confirmed quick load of the quick save (`:auto`: the autosave, `:slot3`: save slot 3 of the Extras page) after frame F; on the title screen at once, in the field back through the title; the state at the first free frame in the field is logged (`quick save: back in the field`) |
| `--test-quickload-dialog F[:KEYS]` | as `--test-settings`, and after frame F the quick load key: in the field the confirmation opens, its window picture is written as `quickload_dialog.png` and the keys KEYS answer it, one every 4 frames (`+` between them: `return`, `space`, `escape`, `left`, `right`; default `return`; `right+return` moves to Cancel and presses Return there); still open 20 frames later, it is closed |
| `--test-load-popup F[:N]` | as `--test-settings`, and after frame F the settings menu opens at Gameplay, scrolls to the quick save section, and the quick save slot's Load button, or that of save slot N (1..10), asks for its confirmation (`load_popup.png`; on the title screen it loads at once); Escape answers it, the menu stays open (`load_popup_escape.png`); asked again, F1 closes the menu; a frame later the menu opens at Gameplay again without it (`load_popup_reopened.png`) and closes |
| `--test-autosave M` | autosave on area change in this run, at least M minutes apart (automated runs otherwise keep `autosave=off`) |
| `--test-load-entrance` | quick loads start at the area's entrance (`quick_load_position=entrance`) |

### Achievements, lexicon and boss rush

| Option | Meaning |
| --- | --- |
| `--test-achievements` | as `--test-settings`; achievements and statistics are written to `save/achievements.json` and unlocks show their popup in an automated run (each popup's window picture is written as `achievement_<id>.png`), battles of the debug menus count, and `mmxcm.log` names every battle's end, Action Trigger, Hyper Mode and Final Strike, the damage of every turn of one fighter (`recipes: N damage in this turn`), and the Force Metal counts and the party's Force Metal slots whenever they change |
| `--test-lexicon F` | as `--test-settings`; the enemy lexicon is written to `save/lexicon.json` in an automated run, battles of the debug menus count, and `mmxcm.log` names each enemy met and defeated (`lexicon:`); after frame F the settings menu opens at the Extras tab's lexicon: window pictures `lexicon_list.png` (the first enemy met selected), `lexicon_details.png` (its details), `lexicon_most_met.png` (ordered by most met) and `lexicon_search.png` (a search for "Preon"), then it closes |
| `--test-extras F` | as `--test-settings`; after frame F the settings menu opens at the Extras tab: window pictures `extras_top.png`, `extras_statistics.png`, `extras_bossrush.png`, `extras_end.png`, `extras_list_end.png` (the end of the achievement list), `extras_bosses.png` (its story bosses), `extras_force_metals.png` (its Force Metal achievements), `extras_ngplus.png` (the New Game+ section), `extras_randomizer.png` (the randomizer), then it closes |
| `--test-bossrush F[:all][:win][:count=N]` | as `--test-settings`; after frame F, once the title screen can start one (also while it fades in or shows the Challenges window), a boss rush starts with the party of `boss_rush_party` (`:all` every boss, whatever chapters the slot's save has cleared; `:win` keeps every enemy at 1 life energy, so one hit defeats it, for tests only; `:count=N` the first N bosses); each boss, the result and the splits are logged, the results window's picture is written as `bossrush_results.png` and the window closes |

### New Game+

| Option | Meaning |
| --- | --- |
| `--test-ngplus F[:SLOT]` | as `--test-settings`; after frame F, once the title screen can start one (also while it fades in or shows the Challenges window), New Game+ starts from memory card slot SLOT (1..8, default 1); the source, the carried levels and each character joining with carried data are logged (`new game+:`) |
| `--test-ngplus-join F:ID[,F:ID...]` | test switch: after frame F a character joins as a story script adds one (`pl_add(ID)`, 0 X ... 6 Axl; also 17, 19 and 33, the ids of the characters who come back), or leaves with a negative ID (`pl_del`), with its level, EXP, weapon, sub weapons, Force Metals and Erosion logged (`new game+: test:`); in a New Game+ cycle it keeps its carried data |
| `--ngplus-carry WHAT` | test switch: what a New Game+ of this run carries over: `everything`, `levels`, or the groups of Custom separated by commas (`levels`, `equipment`, `items`, `money`, `library`, `mechaniloids`; `none`) |
| `--ngplus-enemies MODE` | test switch: `ngplus_enemies` (`off`, `cycle`, `level`) for this run; automated runs keep `off` without it. `mmxcm.log` names every enemy raised with its values (`new game+: enemies by`) |
| `--test-ngplus-enemies FILE` | test switch: writes every enemy's raised values at both level limits (party levels to 99 and 150, cycles 2 to 10) to FILE at start and checks them: never below the original, growing with the level and the cycle, never stronger against fewer fighters, within the limits, at the limit of 99 those of the first version wherever the floor of `cycle` does not reach, and the floor itself (`mmxcm.log`: `0 faults`) |
| `--ngplus-level-limit N` | test switch: the level limit of a New Game+ (`99`, `150`) for this run |
| `--test-level-table FILE` | test switch: writes every character's levels 1 to 150 (EXP of the step and in all, gains, stats) as text to FILE at start, with checks of the table, the level-up loop and damaged levels; the count of failed checks is logged (`test: level table`) |

### Challenge runs

| Option | Meaning |
| --- | --- |
| `--challenge` | test switch: the Challenges window after New Game (`challenge_select=on`) in this run; automated runs start New Game at once without it |
| `--test-challenge HEX[:ID[:own][:forms][:true]]` | test switch: the challenge rules (bit 0 no items in battle, 1 no Sub Tanks, 2 no Hyper Mode, 3 no running, 4 no shop purchases, 5 no Force Metals, 6 solo battles, 7 no random battles, 8 Ironman, 9 no EXP; ID: the chosen fighter of solo battles, 0 X, 1 Zero, 2 Spider, 3 Massimo, 4 Marino, 5 Cinnamon, 6 Axl; `:own`: only this fighter's weapons are found; `:forms`, with Axl: he learns the forms of his Action Trigger boss by boss; `:true`: Ironman is True Ironman; ID -1: no fighter, as in `100:-1:true`) apply to every game of the run, also the debug boots; nothing is recorded for them, and a lost battle or the ending changes no record of the loaded save's run (`challenge:` lines in `mmxcm.log` name every action refused). A clear of the game in such a run earns the badges as a played one would (`save/challenges/badges.json`; `challenge: the game is cleared ...` names them, or why none); with `--boot 1` and `work/dref/trans/ch10_clear.txt` of the main repository as `--ar` the clear comes within 3000 frames |

### Randomizer and run codes

| Option | Meaning |
| --- | --- |
| `--randomizer CODE` | test switch: the next new game of this run (also the debug stage select's start, `--boot 1`) is randomized with this code, or with the Standard options and a plain seed (`--randomizer 12345`); a run code (`MMXCMRUN1-...`) is chosen as with `run_code`: the Challenges window shows it and Start takes it (`--boot 1` takes it at once; `run code:` in `mmxcm.log`) |
| `--randomizer-tables FILE` | test switch: writes the tables of the randomizer options (with `--randomizer`) as numbers to FILE at start: two runs of one code write the same file |
| `--test-randomizer-codes` | test switch: the self-test of the randomizer codes (round trips, case, O / I / L, typos, other versions), of the run codes (`run code: test:`; the same, and every single wrong character, swapped neighbours, characters missing or twice, what a newer version could add, codes that must never change) and of the shops of 200 seeds (every row as long as before without repeats, everything that was for sale sold again, within one chapter of the rows that sold it, the cures kept) and of the weapon stats of 200 seeds per option (every value within its range, no value lost in the shuffle, the starting weapons, no other table changed) and of the sub weapon and Force Metal values of 200 seeds per range (ranges and limits, the starting equipment, the names in three languages, nothing else changed in memory, the originals back) and of the box colors (200 seeds with each way to shuffle: every color holds what it held, the chapter limit; in the color of the contents the same boxes as without, each kind right, the originals back) and the encounter groups of 200 seeds per option (every group once, within the option's limits, no other table changed) and the starting equipment of 200 seeds per option (only what the character can equip, the option's limits, no Hazard, the other options' tables as without it, the originals back, and what comes into the stock at the joins) and the weaknesses of 200 seeds per option (who keeps its values, every entry of an enemy alike, no value lost or new, the levels, and the enemy table a battle loads: only the elements change, the states of Incentas and Twotails in the same way) and the story bosses, for both kinds (20,000 seeds keep the rule, two seeds give the order they always gave - the ones of 0.5.0 for `shuffled` -, how many orders `similar` has; 200 seeds: the battles' records hold the drawn bosses, no other table and no name of a place changed, the originals back; Axl's two forms, and all eight when he learns them boss by boss (`axl_forms::check`: the 117 event battles won one after the other)) and the finds of Solo battles (`solo_finds.cpp`'s table against the equip checks; the original game and 200 randomized ones x 7 fighters: what changes is what the fighter cannot use, into something he can, no other byte of main.dol's data or of the enemy table, all of it back afterwards) and the Tank boxes of a run without Sub Tanks (`tank_finds.cpp`; the original game and 200 randomized ones x 5 sets of rules: all 54 hold something of the blue boxes that the rules leave of use, nothing else in main.dol's data changes, which ones are open changes nothing about the others, the one of the storage room only behind its door, all of it back afterwards) at start; `mmxcm.log` names the results (`randomizer: test: codes:`, `randomizer: test: shops:`, `randomizer: test: weapon stats:`, `randomizer: test: sub weapon and Force Metal values:`, `randomizer: test: box colors:`, `randomizer: test: encounters:`, `randomizer: test: starting equipment:`, `randomizer: test: weaknesses:`, `randomizer: test: story bosses:`, `solo finds: test:`, `tank finds: test:`) and, for the groups by strength, each chapter's variety and strongest enemies against the original (`randomizer: test: encounters by strength:`) |
| `--test-randomizer-box F[,F...]` | test switch: after frame F the treasure boxes of the area are logged with their items and the original ones, and X stands next to the first closed box (an input of B dashes into it) |
| `--test-randomizer-shop F[:KIND]` | test switch: after frame F a shop of KIND (0 items, 1 weapons, 2 sub weapons: the weapon shop, whose second list they are, 3 Force Metals) opens over the field with the chapter's stock, which is logged with its prices |
| `--test-encounter-group REC` | test switch: every random encounter brings the enemy group of record REC (the third number of an `enc` line of `--randomizer-tables`), whatever the area, to fight any group in any arena; `mmxcm.log` names the group |
| `--test-randomizer-ui F` | as `--test-settings`; after frame F the settings menu opens at the Extras tab's randomizer section: the Standard preset, Chaos, custom options, their flags copied and pasted back in lower case with spaces, a mistyped code, a run code (taken, a mistyped one refused) and the spoiler view of the game in play, each logged (`randomizer: test: ui:`) with its window picture (`randomizer_standard.png`, `randomizer_chaos.png`, `randomizer_custom.png`, `randomizer_pasted.png`, `randomizer_mistyped.png`, `randomizer_run_code.png`, `randomizer_spoiler.png`), then it closes; the clipboard of an automated run is the program's own, never the system's |

`--test-randomizer-codes` checks spare starting weapons on the Sell page for
present and absent owners, including selling the maximum quantity and leaving
without a sale. It also checks the EXP bonus with Mad Nautilus in chapter 2
(Shuffled, seed 12345). Look for `randomizer: test: boss EXP bonus:` in the log.
It checks the points, percentage and displayed turns for one to three fighters,
including the turn limits and the original rules when the shuffle is off.

### Cheats

| Option | Meaning |
| --- | --- |
| `--cheat NAME[=VALUE][,...]` | test switch: built-in cheats on for this run, also in automated runs (which otherwise keep them off): `invincible`, `damage=2` / `4` / `10` / `kill` (alone: kill), `infinite_we`, `unlimited_hyper`, `status_immune`, `always_escape`, `no_fm_overload`, `rewards=2` / `5` / `10` (alone: 10), `always_drop`, `always_steal`, `sub_tanks_full`, `debug_controller2`; also the walking speed, which is no cheat: `walk_speed=1.5` / `walk_speed=2` (alone: 2). `mmxcm.log` names each change the battle cheats make (`cheats:`: enemies' drop and steal chances, one-hit kills, the results, an escape, the overload level; in automated runs also each hit the party does not take and each enemy hit `damage` scales, with the combo totals shown as they are) |
| `--test-cheat-action F:NAME[@F2][,...]` | test switch: after frame F the one-shot cheats run in order, each at the first frame Mega Man X walks freely in the field (and not before frame F2): `heal`, `level1`, `level10`, `level99` (to the level limit), `sub_tanks`, `zenny`, `fm_energy`, `items`, `force_metals`, `weapons`, `sub_weapons`, `mechaniloids`, `dispatch` (the dispatches' return, no cheat); `state` only logs. The log (`test: cheats state`) shows zenny, Force Metal Energy, sub tanks, the party's levels, EXP and life energy, the item lists, the count of Mechaniloids, the dispatches and the cheat lock before and after each one |
| `--test-cheats F` | as `--test-settings`; after frame F the settings menu opens at the Cheats tab: window pictures `cheats_top.png`, `cheats_middle.png`, `cheats_end.png`, the party level button's confirmation `cheats_confirm.png`, the Extras tab's notes `cheats_extras.png` and `cheats_bossrush.png`, then All off and `cheats_off.png`, then it closes |

## Logs and crash files

The log is `mmxcm.log` next to the executable; the next start keeps it as
`mmxcm.previous.log`. A crash (an exception, `std::terminate`, `abort`, an
invalid C runtime parameter) or a hang (no frame for 5 seconds) also writes a
minidump, `mmxcm_crash.dmp`, and the log up to it, `mmxcm_crash.log`. Both are
replaced together at the next one. Failures that Windows ends at once
(`__fastfail`: a `/GS` check, a corrupted heap) leave neither. The PDB next to
the executable gives the functions in the log their names.
