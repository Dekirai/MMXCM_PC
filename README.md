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
- An extracted copy of Mega Man X Command Mission (PAL, `GXRP08`): a folder
  with `sys/main.dol`, `sys/boot.bin` and `files/`. Dolphin can extract a
  disc image (right-click the game, Properties, Filesystem, Extract Entire
  Disc).

## Building

```bat
scripts\build.cmd
```

The script sets up the 32-bit (x86) compiler environment and builds
`build\x86-Release\MMXCM_PC.exe`. The build must be 32-bit because the
original data formats store 32-bit pointers. SDL3 and Dear ImGui are fetched
by CMake at pinned versions, or taken from `work/deps/sdl3` and
`work/deps/imgui` for offline builds. Pass `Debug` or `RelWithDebInfo` to
build another configuration.

### Packaging

```bat
scripts\package.cmd
```

builds the Release configuration and writes
`dist\MMXCM_PC-<version>-<commit>-win32.zip` for players: the executable,
its PDB (crash logs then name the functions), a commented `settings.ini`,
a short README and the third-party license notices. No game data is packed.

## Running

Point the port at the extracted game, either once in `settings.ini` next to
the executable:

```ini
path=E:\Games\Mega Man X Command Mission - Extracted
```

or on the command line with `--data <folder>`.

Other `settings.ini` keys: `scale` (internal resolution factor),
`fullscreen`, `stretch` (fill the window instead of keeping 4:3),
`deflicker` (the console's vertical filter on the picture, softer like on a
TV; off by default), `dvd_timing` (loading takes as long as with the
console's disc drive; off by default, loads are near instant), `language`
(console system language: 0 English, 1 German, 2 French) and `width` /
`height` (window size).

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

F11 or Alt+Enter toggles fullscreen, F12 saves a screenshot, holding Tab
fast-forwards.

### Command line

| Option | Meaning |
| --- | --- |
| `--data DIR` | extracted game folder |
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

Saves go to `save/cardA/` next to the executable; the log is written to
`mmxcm.log`.

## Documentation

- [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md): how the port is put
  together (memory model, reconstructed modules, platform layer, sound).
- [AGENTS.md](AGENTS.md): rules for working on the code.

## Legal

Mega Man X Command Mission is © Capcom. This project is not affiliated
with or endorsed by Capcom or Nintendo, and it does not distribute any of
their code or assets.
