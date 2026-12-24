# MMXCM_PC

**Mega Man X Command Mission** as a native Windows program: the GameCube game,
rebuilt to run directly on a PC. It is not an emulator.

**You need your own copy of the game**: the GameCube version, PAL release (game ID
`GXRP08`). No game data is included. Other releases do not work.

## Download and start

You need Windows 10 or 11, a graphics card with OpenGL 3.3, about 1.4 GB of free
space and a disc image of your copy (`.iso`, `.gcm`, `.rvz`, `.wia`, `.gcz`,
`.ciso` or NKit).

1. Download the file ending in `win32.zip` from the
   [latest release](https://github.com/Dekirai/MMXCM_PC/releases/latest) and unzip
   it into a folder you can write to, for example `C:\Games\MMXCM_PC`.
2. Start `MMXCM_PC.exe` and choose your disc image. It is unpacked once; after
   that the image is not needed any more.
3. Play. **F1** opens the settings, **Exit game** on the title screen quits.

## What it offers

The complete game is in it, and out of the box it plays like the original. All of
this comes on top, and you can leave out what you do not want:

**Picture and sound**
- Higher resolutions, anti-aliasing and a sharp font
- Widescreen for 16:9, 21:9 and 32:9 displays
- Smooth motion on displays faster than 60 Hz
- HD texture packs made for Dolphin, and your own music
- Photo mode with a free camera

**Comfort**
- Quick save, autosave and ten save slots with pictures
- Faster battles, texts and walking, fast-forward, auto battle
- Life energy and weak points shown under the enemies
- Treasure chests on the minimap, a checklist and the next objective
- Equipment sets, Force Metal recipes and when dispatched units come back
- Help for colour vision deficiencies, less flashing, more time for Action
  Triggers

**More to play**
- Difficulty levels and the rate of random battles
- New Game+, also with stronger enemies and a higher level limit
- Randomizer for treasures, shops, enemies, bosses and equipment
- Challenge runs with rules and badges, and codes to share a run
- Boss rush with best times
- Achievements, statistics and an enemy lexicon
- The treasure radar that needed a Game Boy Advance on the GameCube
- Cheats

**Controllers**
- Xbox, PlayStation, Nintendo and GameCube controllers, with their own button
  images in the game
- Keys and buttons can be changed

The [manual](docs/MANUAL.md) explains each of them.

## Controls

| GameCube | Keyboard | Controller |
| --- | --- | --- |
| Control stick | W A S D or arrow keys | Left stick |
| C stick | T F G H | Right stick |
| A / B | Enter / Backspace | Bottom / right button |
| X / Y | J / I | Left / top button |
| Start | Escape | Start |
| L / R | Q / E | Triggers |
| Z | Z | Right shoulder |
| D-pad | Numpad 8 / 2 / 4 / 6 | D-pad |

| Key | |
| --- | --- |
| F1 | Settings (controller: Back, View or Share; GameCube controller: hold Z, then Start) |
| F5 / F9 | Quick save / quick load |
| F10 | Photo mode |
| F11 | Fullscreen |
| F12 | Screenshot |
| Tab (hold) | Fast-forward |
| Pause | Pause |

GameCube and Switch 2 Pro controllers may need a driver or a cable:
[Controllers](docs/MANUAL.md#controllers).

## Settings and saves

- **F1** has all settings, the achievements, New Game+, the randomizer, the boss
  rush and the cheats.
- **Extras** at the end of the field menu (Y) has the save slots, the checklist,
  auto battle and more.
- Your saves are in the folder `save` next to `MMXCM_PC.exe`. Copy that folder to
  back them up.
- To update, make a copy of `save` and unzip the new version into a new folder.
  Then move `save`, `GameData` and `settings.ini` there, and `music` and `textures`
  if you use them.

## If something goes wrong

Look at the [list of common problems](docs/MANUAL.md#if-something-goes-wrong)
first. If that does not help, please
[open an issue](https://github.com/Dekirai/MMXCM_PC/issues): say what you did, and
add the file `mmxcm.log` from the game's folder (`mmxcm.previous.log` if you have
started the game again since). After a crash add `mmxcm_crash.log` and
`mmxcm_crash.dmp` too.

## For developers

`scripts\build.cmd` builds the game with Visual Studio 2022 or newer; see
[docs/DEVELOPING.md](docs/DEVELOPING.md). How the port works is described in
[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Legal

Mega Man X Command Mission is © Capcom. MMXCM_PC is a fan project, not affiliated
with or endorsed by Capcom or Nintendo. The repository and the releases contain no
game data (no disc files, graphics, sound, text or movies) and nothing of the
original executable: the game logic is C++ reconstructed from an analysis of the
original program and the libraries in it, and everything else is read from your
own copy of the game. Please use your own legally obtained copy.

MMXCM_PC's own code and documentation are under the [MIT license](LICENSE). It
covers the work of this project only and gives no rights to Mega Man X Command
Mission, its data, its characters or its name, which belong to Capcom. Code by
others keeps its own license: miniaudio and stb_vorbis in `third_party/`, the
reconstructed fdlibm functions of the game's math library (notice in
`src/game/msl_math.h`), and the libraries the build downloads (SDL 3, Dear ImGui,
Zstandard, zlib, bzip2, LZMA SDK, libusb). A release names them all in
`THIRD_PARTY_NOTICES.txt`.
