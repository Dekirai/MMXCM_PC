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
