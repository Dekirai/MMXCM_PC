# MMXCM_PC

A native PC port of **Mega Man X Command Mission** for Windows, based on the
GameCube version (PAL release, game ID `GXRP08`).

The game logic is reconstructed C++ that mirrors the original object files
of `main.dol`; it runs on a native platform layer (SDL3 for window, input
and audio, OpenGL for the GameCube GX graphics API). This is not an
emulator: no PowerPC code is executed or recompiled, and the original
executable is only read for its data tables. The repository contains no
game data: you need your own copy of the game, extracted from the disc.

## Status

The game boots and plays from the logos and the opening movie through new
game, field exploration, random encounters, battles (including Action
Trigger and result screens), menus, shops, the map and cut scenes. Music,
voices and sound effects run through the game's own sound driver and the
MusyX sound library; THP movies play with sound. Memory card saves are
stored as files next to the executable.

## Requirements

- Windows 10/11
- Visual Studio 2022 or newer with the "Desktop development with C++"
  workload (MSVC x86 tools, CMake and Ninja are included)
- A copy of Mega Man X Command Mission (PAL, `GXRP08`): a disc image
  (`.iso`, `.gcm`, `.rvz`, `.wia`, `.gcz`, `.ciso`, also NKit `.nkit.iso` /
  `.nkit.gcz`), which the port extracts on its first start, or an already
  extracted folder with `sys/main.dol`, `sys/boot.bin` and `files/`
  (Dolphin: right-click the game, Properties, Filesystem, Extract Entire
  Disc).

## Building

```bat
scripts\build.cmd
```

The script sets up the 32-bit (x86) compiler environment and builds
`build\x86-Release\MMXCM_PC.exe`. The build must be 32-bit because the
original data formats store 32-bit pointers. SDL3, Dear ImGui and the
decoders for compressed disc images (Zstandard, zlib, bzip2 and the LZMA SDK
decoder) are fetched by CMake at pinned versions, or taken from
`work/deps/sdl3`, `work/deps/imgui`, `work/deps/zstd`, `work/deps/zlib`,
`work/deps/bzip2` and `work/deps/lzmasdk` for offline builds. Pass `Debug` or
`RelWithDebInfo` to build another configuration.

### Packaging

```bat
scripts\package.cmd
```

builds the Release configuration and writes
`dist\MMXCM_PC-<version>-<commit>-win32.zip` for players: the executable,
its PDB (crash logs then name the functions), a commented `settings.ini`,
a short README and the third-party license notices. No game data is packed.

## Running

On the first start without game data the port asks once for the disc image
(PAL release `GXRP08`), extracts it next to the executable into `GameData`
(about 1.4 GB, the same `sys/` + `files/` layout as Dolphin's Extract Entire
Disc) and saves that folder as `path=` in `settings.ini`. It reads the usual
GameCube image formats directly: plain `.iso` / `.gcm`, Dolphin's RVZ and
WIA (every compression method), GCZ, CISO and NKit images (`.nkit.iso`,
`.nkit.gcz`). The format is recognised by the file's contents. Wii images
and WBFS files are refused. `--extract-disc IMAGE` does the same without any
window.

An already extracted game works as before, either set once in
`settings.ini` next to the executable:

```ini
path=E:\Games\Mega Man X Command Mission - Extracted
```

or on the command line with `--data <folder>`. Automated runs (`--frames`,
`--input`, `--hidden`) never ask: without game data they stop with an
error.

Other `settings.ini` keys: `scale` (internal resolution factor),
`fullscreen`, `stretch` (fill the window instead of keeping 4:3),
`deflicker` (the console's vertical filter on the picture, softer like on a
TV; off by default), `dvd_timing` (loading takes as long as on the
console: disc drive, memory card and sound uploads; off by default, loads
are near instant), `language`
(console system language: 0 English, 1 German, 2 French) and `width` /
`height` (window size).

### Settings menu

F1 (or a controller's Back / View button) opens the settings menu over the
paused game; F1, Esc, Back or the controller's B button close it again, and
the changed options are saved in `settings.ini` (comments and other lines
stay). The Graphics tab has the display mode (windowed, borderless or
exclusive fullscreen with its resolution and a 15 second "keep this mode?"
check), window size presets, VSync, the internal resolution (1x to 8x,
switched live with Apply or when the menu closes), the aspect ratio (4:3, stretched, or 4:3 at an
integer multiple of the internal height), the screen filter (bilinear,
nearest, or area for clean downscaling), brightness and gamma of the window
picture, anisotropic filtering and the console display filter. Their
`settings.ini` keys: `fullscreen_mode` (`borderless` / `exclusive`),
`fullscreen_resolution` (`1920x1080@60`, empty = desktop), `integer_scale`,
`screen_filter` (`bilinear` / `nearest` / `area`), `brightness` and `gamma`
(percent), `anisotropy` (1 = off, 2 … 16), `vsync` (0 off, 1 on, 2
adaptive). Every default is the original presentation; picture options act
on the window only, never on screenshots. There is no MSAA option yet
(deferred): the anti-aliasing is supersampling, an internal resolution larger
than the window with the Area screen filter (for example 3x or 4x on a 1080p
display).

The Audio tab has the master volume (`volume`, percent), mute in the
background (`mute_in_background`) and mute during fast-forward
(`mute_fast_forward`). The sound pauses with the game and continues where it
was.

The Controls tab rebinds the keyboard (up to three keys per GameCube input,
keys for the C stick, and a walk key that tilts the control stick halfway
while held), the controller (up to two inputs per button, where a trigger or
a stick direction also works and stays analog on L and R; which stick or
the D-pad moves the control stick and the C stick; Xbox or GameCube button
positions or the printed labels; a radial stick deadzone; rumble on/off and
strength with a test; the controller of player 1) and the hotkeys. A slot is
set by clicking it and pressing the key or controller input within five
seconds; an input bound to two things is shown in orange with a note. Keys
are stored as SDL scancode names, i.e. by position (US layout names; the
menu shows the names of the player's layout). Their `settings.ini` keys:
`key_a` … `key_start`, `key_z`, `key_l`, `key_r`, `key_dpad_*`,
`key_stick_*`, `key_cstick_*`, `key_walk`; `pad_a` … `pad_dpad_*`
(`a`, `b`, `x`, `y` = south, east, west, north; `start`, `leftshoulder`,
`dpup`, `lefttrigger`, `left_up` …), `pad_stick` (`left` / `right` /
`dpad`), `pad_cstick` (also `none`), `pad_deadzone` (percent),
`rumble`, `rumble_strength` (50 = the original), `pad_device` (SDL GUID,
empty = first connected); `hotkey_fast_forward`, `hotkey_screenshot`,
`hotkey_fullscreen`, `hotkey_pause`. With the defaults the controller state
the game reads is the same as with the fixed mapping before. The rumble
stops while the menu is open and continues afterwards.

The Gameplay tab holds comfort options; none of them changes the game
itself:

- Fast-forward: the key held or switched on and off (`ff_mode` = `hold` /
  `toggle`), and its speed (`ff_speed`: 0 = as fast as possible, where the
  sound skips; 2, 3 or 4 = that many times the normal speed, the sound plays
  that much faster and higher). A mark at the top right shows it is on.
- Pause: the pause key (Pause by default) stops the game at the next frame
  and continues it; `pause_on_focus_loss` pauses while the window is in the
  background. A "Paused" box shows which.
- Screenshots: the screenshot key (F12) saves the game picture as
  `MMXCM_PC_<date>_<time>.png` into `screenshots/` next to the executable
  or into `screenshot_folder` (a relative folder is next to the executable
  as well), at the internal resolution or, with `screenshot_43`, scaled to
  the 4:3 shape the window shows (1194×896 at 2x).
- Window and on-screen display: the frame rate display (`show_fps`),
  notifications (`notifications`; screenshot saved, controller connected,
  the fast-forward mark), hiding the mouse cursor over the game after two
  seconds (`hide_cursor`) and remembering the window size, position and
  fullscreen state at exit (`remember_window`, which writes `width`,
  `height`, `window_x`, `window_y`, `fullscreen`).
- Game: the language and the console loading times (`language`,
  `dvd_timing`). The game reads both while it runs, so a change applies the
  next time it starts.

The About tab shows the version, the graphics card and OpenGL version, opens
the game data, save, screenshot and log folders and `settings.ini`, and lists
the current controls.

Automated runs (`--frames`, `--hidden`, `--input`, `--turbo`,
`--shot-every`, `--screenshot`) have no menu, never write `settings.ini`
and ignore the keys added with the menu. The older keys (`scale`, `width`,
`height`, `fullscreen`, `stretch`, `deflicker`, `language`, `dvd_timing`,
`path`) apply to them as before (the comparison folders set `deflicker=1`
that way), and the menu writes some of them (Apply saves `scale` at once),
so play from another folder than the one of comparison runs. The log of an
automated run names each of these keys that differs from its default.

### Controls

| GameCube | Keyboard | Gamepad |
| --- | --- | --- |
| Control stick | WASD / arrow keys | Left stick |
| C stick | — | Right stick |
| A | Enter / Space / K | South (A / Cross) |
| B | Backspace / L | East (B / Circle) |
| X | J | West |
| Y | I | North |
| Start | Escape | Start |
| L / R | Q / E | Left / right trigger |
| Z | Z | Right shoulder |
| D-pad | Numpad 8/2/4/6 | D-pad |

F1 (or the controller's Back button) opens the settings menu, F11 or
Alt+Enter toggles fullscreen, F12 saves a screenshot into `screenshots/`,
holding Tab fast-forwards, Pause pauses. These are the defaults; everything
but F1, Back and Alt+Enter can be rebound in F1 → Controls.

### Command line

| Option | Meaning |
| --- | --- |
| `--data DIR` | extracted game folder |
| `--extract-disc IMAGE` | extract a GameCube disc image (`.iso`, `.gcm`, `.rvz`, `.wia`, `.gcz`, `.ciso`, NKit) into `GameData` next to the executable, save `path=` in `settings.ini` and quit (exit code 0, or 1 with the error in the log) |
| `--extract-to DIR` | target folder for `--extract-disc` instead of `GameData` |
| `--fullscreen`, `--scale N`, `--language N` | as in `settings.ini` |
| `--frames N` | quit after N frames (such runs keep the window hidden and the sound off) |
| `--show`, `--hidden` | show the window of a `--frames` run / hide any run |
| `--turbo` | run without frame pacing |
| `--input FILE` | play a recorded input script (`FRAME BUTTON DURATION` per line) |
| `--shot-every N`, `--shot-from N`, `--screenshot FILE` | write screenshots (to `shots/`; `--shot-from` skips the frames before N) |
| `--dump-audio FILE.wav` | record the mixed sound output |
| `--boot 1` / `--boot 4` | start in the debug stage select / debug battle menu |
| `--boot 5` … `--boot 8` | the other debug menus: sound test, cut-scene menu, face viewer, dialogue test |
| `--ar FILE` | Action Replay codes in Dolphin's text format (`$Name`, then `XXXXXXXX YYYYYYYY` lines), run every frame like Dolphin does; for comparison runs against Dolphin |
| `--debug-text`, `--trace-tasks N`, `--trace-draw N`, `--trace-gx N` | development diagnostics (`--trace-gx`: every GX draw of frame N with its blend, TEV and colour state in `mmxcm.log`) |
| `--force-seed N` | the game's random state is reset to N every frame (comparisons with other runs) |
| `--dvd-timing` | as `dvd_timing` in `settings.ini` |
| `--console-boot` | boot in PAL 50 Hz like the console until the 60 Hz question, so the boot takes as long as there (comparison runs; without the question, held B at boot, the game stays at 50 Hz) |
| `--aniso N` | anisotropic filtering N (also in automated runs) |
| `--test-rescale F:S` | switch the internal resolution to S after frame F (the live change of the settings menu) |
| `--test-settings` | an automated run that still uses the settings menu keys of `settings.ini` and the overlay (never writes the file) |
| `--test-save` | as `--test-settings`, but the menu and the exit write `settings.ini` as in a played run (to test the file round trip in a scratch folder) |
| `--open-settings N` | as `--test-settings`, and opens the settings menu after frame N for 110 paused frames: shows each page and writes its window picture as `settings_menu_<page>.png` (graphics, capture, keyboard, gamepad, hotkeys, audio, gameplay, gameplay_end, about, about_end; `_end` is the page scrolled down), binds Tab to Walk and a controller's left shoulder to Z from synthetic events on the way (logged), then closes it. Then the pause key pauses the game with the fast-forward key held, the screenshot key saves a 4:3 picture into the screenshot folder, `settings_menu_paused.png` shows the "Paused" box, the fast-forward mark and the notification, and the pause key continues the game |
| `--window-shot FILE` | write the window picture (picture options and overlay included) when the run ends |

Saves go to `save/cardA/` next to the executable and the screenshot key's
pictures to `screenshots/`; the log is written to
`mmxcm.log`.

## Documentation

- [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md): how the port is put
  together (memory model, reconstructed modules, platform layer, sound).
- [AGENTS.md](AGENTS.md): rules for working on the code.

## Legal

Mega Man X Command Mission is © Capcom. This project is not affiliated
with or endorsed by Capcom or Nintendo, and it does not distribute any of
their code or assets.
