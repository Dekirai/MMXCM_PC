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
Trigger and result screens), menus, shops, the map and cut scenes, and the
Game Boy Advance treasure radar with its hidden items. Music,
voices and sound effects run through the game's own sound driver and the
MusyX sound library; THP movies play with sound. Memory card saves are
stored as files next to the executable; a quick save slot, an autosave
slot and ten save slots with a picture of their own come on top of them. Local achievements, play statistics,
an enemy lexicon, a boss rush mode and New Game+ are extras of the port.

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

SDL sees the Switch 2 Pro Controller and the GameCube controller adapters
(Nintendo WUP-028, Mayflash in "Wii U" mode) only through libusb (LGPL 2.1),
which it loads at runtime as `libusb-1.0.dll`. `scripts\build_libusb.cmd`
downloads libusb 1.0.30 (checked against its SHA-256), builds the DLL with
libusb's own Visual Studio project (Win32, static C runtime) and puts the
header, import library, DLL, licence and source archive into
`work/deps/libusb`. When that folder exists, CMake builds SDL with libusb and
copies the DLL next to `MMXCM_PC.exe`; without it the game builds and runs the
same, only without those two kinds of controllers.

### Packaging

```bat
scripts\package.cmd
```

builds the Release configuration and writes
`dist\MMXCM_PC-<version>-<commit>-win32.zip` for players: the executable,
its PDB (crash logs then name the functions), `libusb-1.0.dll` with its
source archive in `third_party_source/` (LGPL), a commented `settings.ini`,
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
path=D:\Games\MMXCM - Extracted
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

F1 (or a controller's Back / View button; on a GameCube controller, which has
no such button: Z and Start held together for a second, Z first so the game
does not see Start) opens the settings menu over the paused game; F1, Esc,
Back or the controller's B button close it again, and
the changed options are saved in `settings.ini` (comments and other lines
stay). The Graphics tab has the display mode (windowed, borderless or
exclusive fullscreen with its resolution and a 15 second "keep this mode?"
check), window size presets, VSync, frame interpolation for displays faster
than 60 Hz (see below), the internal resolution (1x to 8x,
switched live with Apply or when the menu closes), multisample anti-aliasing
(MSAA off, 2x, 4x or 8x; switched live together with the internal resolution),
the aspect ratio (4:3, or native widescreen in 16:9, 21:9, 32:9 or the
window's own shape), the picture scaling (kept in shape, stretched to the
window or at an integer multiple of the internal height), the widescreen
HUD (centred, at the screen edges or at the edges of a 16:9 area), the
screen filter (bilinear,
nearest, or area for clean downscaling), brightness and gamma of the window
picture, anisotropic filtering, the HD font (the game's own font redrawn at
the internal resolution, so text stays sharp at 2x and above with the same
letters, colours, outline, sizes and spacing; off by default; a texture pack
that has its own font wins, unless "On, over a pack's font" is chosen), the
console display filter and the texture
packs (HD texture pack, its folder, texture dumping; see "Texture packs"
below). Their `settings.ini` keys: `fullscreen_mode` (`borderless` / `exclusive`),
`fullscreen_resolution` (`1920x1080@60`, empty = desktop), `msaa` (1 = off,
2, 4 or 8), `stretch`, `integer_scale`, `widescreen` (`0` off, `1` 16:9,
`21:9`, `32:9`, `auto`), `widescreen_hud` (`center` / `edges` / `16:9`),
`screen_filter` (`bilinear` / `nearest` / `area`),
`brightness` and `gamma` (percent), `anisotropy` (1 = off, 2 … 16), `hd_font`
(`off` / `on` / `over_pack`), `vsync`
(0 off, 1 on, 2 adaptive), `frame_interpolation` (0 / 1),
`frame_interpolation_rate` (`auto`, `120`, `144`, `240`),
`frame_interpolation_timed_inputs` (`off` / `on`), `texture_pack`
(0 / 1), `texture_folder` (empty = `textures` next to the exe) and
`texture_dump` (0 / 1). Two more are only in the file: `texture_pack_async` (1 =
the pack's images are read in the background, 0 = where they are first drawn)
and `shader_cache` (1 = compiled shaders are kept in `shader_cache.bin` next to
`MMXCM_PC.exe`, so the next session does not compile them again; the file
belongs to one graphics driver version, is made anew after an update and can be
deleted at any time). Every default is the original presentation; the screen filter,
aspect ratio, brightness and gamma act on the window only, never on
screenshots (MSAA, the internal resolution and anisotropic filtering change
the rendered picture, so screenshots show them). MSAA smooths polygon edges
(not the inside of textures or alpha-tested cut-outs such as leaves; the
game's lines, such as the Action Trigger frame, stay exactly as without MSAA); the
levels offered are the ones the graphics card supports for the picture's
colour and depth formats and that fit next to the chosen internal resolution
in 512 MB of render targets (every level up to 4x internal resolution, 4x
MSAA at 5x and 6x, 2x at 7x, none at 8x; the menu says why a level is
missing, and a `settings.ini` value beyond that is lowered at start with a
note in the log). Supersampling, an internal resolution larger
than the window with the Area screen filter (for example 3x or 4x on a 1080p
display), smooths everything and combines with MSAA.

Native widescreen (`widescreen=1` for 16:9, `21:9`, `32:9` or `auto`; the
aspect ratio's widescreen entries) draws the 3D scene wider instead of
stretching it: the same height, more of the scene at the sides (Hor+; the
picture is 854x448 times the internal resolution in 16:9, 1138x448 in 21:9,
the shape of 2560x1080, and 1706x448 in 32:9). 21:9 is for ultrawide
displays (2560x1080 is filled; on 3440x1440, a little wider, the picture
leaves 13 pixels at each side, `auto` fills it), 32:9 for super ultrawide
ones (3840x1080, 5120x1440). `auto` follows the shape of the window (in
fullscreen the display's) from 4:3 up to 32:9, for any display: a window
being resized switches over once it kept its new size for a few frames.
Without an ultrawide display, 21:9 can be tried in a 1720x720 window (Window
size in the Graphics tab, which offers only sizes that fit the screen), or at
2560x1080 with `width=2560` and `height=1080` in `settings.ini`.
The game itself still sees its 640x448 screen, so game logic, input, saves
and Action Replay codes are unaffected. Menus, the HUD, text, movies, logos
and the title and chapter cards stay 4:3 in the centre with black beside them (the
HUD can move to the screen edges instead, see below); full-screen panels
(fades, flashes, letterbox bars, the battle's dimming, the Action Trigger
frame's bars, the battle's message bands) reach across the whole width, and
the screen effects made from the picture (blur, glare, focus, heat haze, the
encounter zoom and swirl) cover it as well. Over the 3D view, 2D that slides
past the 4:3 edge goes on over the sides; on 2D screens (menus, loading,
title and chapter cards) it ends at the 4:3 edge as on the console. It
switches at once, between two frames. The wider picture needs more video
memory (a third more in 16:9, 1.8 times in 21:9, 2.7 times in 32:9), so the
512 MB render target limit allows less MSAA at high internal resolutions: in
16:9 every level up to 4x, 4x MSAA at 5x, 2x at 6x, none at 7x and 8x; in
21:9 every level up to 3x, 4x MSAA at 4x, 2x at 5x, none at 6x to 8x; in
32:9 every level up to 2x, 4x MSAA at 3x, 2x at 4x, none at 5x and 6x, and
no 7x or 8x internal resolution (the menu offers the shape only at an
internal resolution that fits; a `scale` in `settings.ini` above it is
lowered at start with a note in the log, not written). `auto` stays within
the limit by itself: at 8x internal resolution a window wider than about
2.44:1 (at 7x about 3.18:1) gets a narrower picture with black bars at the
sides, and the menu shows the shape and size drawn. The widescreen
picture uses the highest MSAA level that fits; `settings.ini` keeps the
chosen one, which comes back with a narrower picture. The sides show
what the 4:3 picture hid: cut-scene actors waiting just off screen, a backdrop
or room edge that ends there, 2D effects anchored to 3D positions that stop at
the 4:3 edge (damage numbers, markers).

The widescreen HUD (`widescreen_hud`) is `center` by default: the HUD stays
in the 4:3 middle as on the console, the picture exactly as before. With
`edges` the HUD parts that belong to a screen edge move outward with it by
the width of the side (107 pixels of the 854 wide 16:9 picture, 249 of the
1138 wide 21:9 one, 533 of the 1706 wide 32:9 one), so the HUD frames the
wider 3D view: in battles the party status panel (and the back-up members and the
"change" label above it) to the left, the turn order bar with its cursors to
the right, the command navigator (with its Action Trigger entry) to the top
right, the battle menus that sit over the status panel (the command list,
the Sub Tank, item and Hyper Mode lists, the Sub Tank box and the help
line above them) to the left with it, flush above it as in 4:3, and in a
Final Strike its navigator to the top right and the title,
timer, hit and damage counters to the top left; in the field the minimap
(frame, map and marks) to the bottom right and the area name, right-aligned,
to the right edge of its full-width band. Everything drawn over a character
or enemy (damage numbers, gauges, cursors, lock-on marks) stays with the 3D
view; dialogue and message windows, the field menus, the member lists,
shops, the area map, the analyzer, the Action Trigger screens, results,
title, cut scenes and their subtitles and every other full-screen 2D screen
stay centred, and full-width bands (the attack names, help bands, fades)
keep spanning the picture. It switches at once and does not change the 4:3 picture. With `edges` the corners of the wide picture are where the HUD
is, so the GBA radar's corner picture covers the battle display as it does
in 4:3 (in the field it keeps clear of the minimap, see below); with `center` they are mostly beside the
HUD, and with `16:9` in 21:9 and 32:9 as well. `16:9` moves the same parts
only as far as the edges of a 16:9 picture
in the middle (107 pixels): the same as `edges` in 16:9 (and in narrower
`auto` shapes), and in 21:9 and 32:9 a HUD that stays within a glance of the
centre. On a 32:9 display the screen edges are a head turn apart (the status
panel and the turn order bar more than a metre apart on a 49 inch display),
which is why
both are offered: `edges` suits 21:9 and anyone who wants the whole view
free, `16:9` super ultrawide displays.

Frame interpolation (`frame_interpolation=1`, off by default) is for
displays faster than 60 Hz. The game runs at 59.94 frames a second (field,
battles, cut scenes and menus alike: every frame is a new picture, nothing is
drawn at half rate); between two of its frames the window shows in-between
pictures at the display's refresh rate (`frame_interpolation_rate=auto`) or
at 120, 144 or 240 a second: the camera, the characters (their matrices and
the meshes the game skins on the CPU), the models, lights and texture
scrolling move smoothly from the frame before to the last one. 2D that slides
(panels with their text, scrolling) is blended from its second frame of
motion on, while it moves at most about twice as far as in the frame before;
a menu cursor stepping to the next entry, colours and flashes, the next image
of an animated texture, particles and other effects the CPU builds keep the
game's 60 steps a second (particles follow the camera's blend, and particles
and billboards that only move are blended too). Camera cuts (a turn of more
than 30 degrees, a jump far beyond the camera's speed, most models gone, or
the models on the screen jumping), movies, fast-forward and a `battle_speed`
that reaches the picture rate show the game's own frames, as without the
option. The game itself is untouched: it computes and draws each frame once,
reads the controller as before, and screenshots are its frames (bit for bit
without MSAA; with MSAA single pixels can come out 1 of 255 brighter or
darker, which MSAA's output also does between two runs without the option);
the in-between pictures are drawn again from a record of the frame's draws.
The price is latency: each frame is reached one game frame (16.7 ms) later
than without the option, the motion towards it starts at the next picture.
Where that matters most, it is not paid: while an Action Trigger's mini game
or a Final Strike reads your timed presses (X's charge, Zero's commands,
Axl's, Spider's, Massimo's, Marino's and Cinnamon's mini games, the armour
forms, and the Final Strike from the target choice to the end of its timer;
not the intro before the presses or the attack after them), each of the
game's frames is shown at once, as without the option. In-between pictures
resume after the presses and the frame of latency comes back over about 8
frames: in those the pictures still step mostly at the game's frame rate
while the in-between motion grows back (7/8 of the speed on average over a
frame), so the picture never goes backwards and moves no less smoothly
than without the option. The menu's "Action Triggers"
row under Frame interpolation (`frame_interpolation_timed_inputs`, `off` by
default) set to On keeps them on there too. With VSync each refresh of the
display gets its own picture, spaced evenly in the game's time, as long as the
PC computes a game frame and a picture within one refresh (6.9 ms at 144 Hz,
8.3 ms at 120 Hz). On a slower PC, without VSync and with a rate below the
display's the pictures go by the game's clock: an
in-between picture that would still be drawn or shown when the game's next
frame is due is left out (with VSync one refresh of the display is kept free
for it), so the game keeps its own pace, but with VSync only about every second
refresh shows a new picture then. On a 60 Hz display (`auto` with
VSync, or a rate at or below the game's) the option shows nothing more than
the game's frames. The frame rate display adds the pictures shown a second.

The Graphics tab's Accessibility section (every default is the original
presentation):

- Colour vision filter (`color_filter` = `off`, `protanopia`,
  `deuteranopia`, `tritanopia`) and its strength (`color_filter_strength`,
  10 to 100 percent; lower values suit the milder forms, protanomaly,
  deuteranomaly, tritanomaly): the colours that look alike to someone with
  that colour vision deficiency are shifted into colours they can tell
  apart (daltonize: the dichromat's view is simulated with the matrices of
  Machado, Oliveira and Fernandes 2009 and what it misses is moved into the
  channels they see, the red error into green and blue). One colour matrix
  in the window's output, like brightness and gamma: screenshots, the
  settings menu and the GBA radar picture keep their colours, and greys stay
  grey.
- Menu size (`menu_scale`, 100 to 200 percent in steps of 25; another value
  is rounded to the nearest step): the settings menu and the other on-screen
  boxes (frame rate, notices, popups, the boss rush timer) with their font,
  on top of the display's own scale. It changes at once; at 200 % the menu
  fills most of a small window and its tabs show shortened names.
- Reduced flashing (`reduce_flashing`): the game's full-screen white and
  coloured overlays (the panels and colour gradients it lays over the whole
  screen: lightning and explosions in cut scenes, flashes of battle effects,
  fades to white) may brighten the picture only slowly, by at most 6 of 255
  more than in the frame before (a fade to white by 16). Sudden flashes stay
  dim: the opening's lightning, for example, brightens the picture by about
  a fifth instead of by more than half, and a cut to white becomes a short
  fade. The game's own fades to white and white screens that stay (the game
  over choice) reach their full strength. Fades to black, the battle's
  dimming, opaque screens and effects drawn on characters (shots, sparks,
  the encounter's swirl) stay as they are. The game itself runs as without
  it; screenshots show the dimmed flashes.
- Action Trigger time (`action_trigger_time` = `off`, `1.5` or `2`; also on
  the field menu's Extras page More options as "Trigger time"): more time
  for the timed presses of Action Triggers and Final Strikes. The time bar
  runs down slower (at 1/1.5 or half its speed) while the game waits for
  your next press, so slow presses that ran out of time still count. How
  much time that gives depends on the pauses between your presses: without
  any it is the original time, with long ones up to 1.5 or 2 times as much.
  The best possible result stays the original one:
  - Zero's commands, Cinnamon's stick and the commands of Absolute Zero:
    the first frames after each press (6, 8 for a turn of the stick, 15 for
    a command) count in full, so someone who already presses quickly gets
    the original time. Absolute Zero's two buttons may also be pressed
    further apart (15 or 20 frames instead of 10).
  - Massimo's gauge and Axl's buttons end by themselves when they are
    complete, so their bar is always slower.
  - Marino's reels have no time limit: they turn slower instead, so each
    symbol stays in the line longer.
  - X's Ultimate Armor: each of the three attacks can be at work for as
    long as the original time in all, and the bar follows the one you use
    most. One button pressed again and again without a pause gets the
    original time, pauses make it longer, and every press counts until the
    bar is empty.
  - Final Strike: the same for the three fighters. While the one who has
    attacked most waits for your press, the bar runs slower or stands
    still; a sub weapon's reload counts for all three. Its question gives
    4.5 or 6 seconds instead of 3.
  - X's charge and Spider's cards have no time limit; nothing changes.
  The boss rush keeps no best times with it on (its results window and the
  Extras tab say so). Achievements and challenge badges count as before, and
  auto battle still leaves Action Triggers alone.

Not offered: an automatic page turn for message windows (the game waits for
A in conversations that lead into choices, battles and events; turning
pages by time would skip what the player has to answer, and `text_speed`
already writes pages faster), and larger in-game text (the game's text is
drawn from fixed-size font textures into windows, menus and bands laid out
for 640x448; larger letters would run out of them).

The Audio tab has the master volume (`volume`, percent), the volumes of the
parts of the sound on top of it (`music_volume`, `sfx_volume`,
`voice_volume`, `movie_volume`, percent; 100 = as the game mixes them), mute
in the background (`mute_in_background`), mute during fast-forward
(`mute_fast_forward`) and replacement music (`music_pack`, `music_folder`;
see [Music packs](#music-packs)). The sound pauses with the game and continues
where it was. The parts are told apart per MusyX voice: the music is the
game's stereo BGM streams, the voices its mono streams (the spoken lines of
battles and cut scenes), the sound effects every other voice (the game plays
no MusyX sequences), the movies the THP sound; the scaling acts on a voice's
samples before the mixer, so its reverb follows. At 100 the mix is
bit-identical to the original.

The Controls tab rebinds the keyboard (up to three keys per GameCube input,
keys for the C stick, and a walk key that tilts the control stick halfway
while held), the controller (up to two inputs per button, where a trigger or
a stick direction also works and stays analog on L and R; which stick or
the D-pad moves the control stick and the C stick; Xbox or GameCube button
positions; a radial stick deadzone; rumble on/off and strength with a test;
the DualSense / DualShock 4 light bar, the DualSense's adaptive triggers and
the trigger rumble of Xbox One / Series controllers (see below); the
controller of player 1; the button prompts) and the hotkeys (with the
photo mode camera's move and turn speeds, `photo_move_speed` and
`photo_look_speed`, 25 to 400 percent). A slot is
set by clicking it and pressing the key or controller input within five
seconds; an input bound to two things is shown in orange with a note. Keys
are stored as SDL scancode names, i.e. by position (US layout names; the
menu shows the names of the player's layout). Their `settings.ini` keys:
`key_a` … `key_start`, `key_z`, `key_l`, `key_r`, `key_dpad_*`,
`key_stick_*`, `key_cstick_*`, `key_walk`; `pad_a` … `pad_dpad_*`
(`a`, `b`, `x`, `y` = south, east, west, north; `start`, `leftshoulder`,
`dpup`, `lefttrigger`, `misc3`, `left_up` …), `pad_stick` (`left` / `right` /
`dpad`), `pad_cstick` (also `none`), `pad_gc_*` (the same for GameCube
controllers, see below), `pad_deadzone` (percent), `rumble`,
`rumble_strength` (50 = the original), `pad_lightbar`,
`pad_adaptive_triggers`, `pad_trigger_rumble` (0 / 1), `pad_device` (SDL
GUID, empty = the controller used last), `nintendo_buttons`, `button_prompts`;
`hotkey_fast_forward`, `hotkey_screenshot`, `hotkey_fullscreen`,
`hotkey_pause`, `hotkey_quick_save`, `hotkey_quick_load`,
`hotkey_photo_mode`. With the defaults the controller state the game reads is the
same as with the fixed mapping before. The rumble stops while the menu is
open and continues afterwards.

Player 1's controller also gets feedback the GameCube controller did not
have (on by default, each can be switched off; other controllers get
nothing):

- DualSense and DualShock 4 light bar (`pad_lightbar`): the colour of the
  character in action, in battle the party member whose turn it is (or was
  last, during the enemies' turns), in the field the leader: X blue, Zero
  red, Spider violet, Massimo green, Marino magenta, Cinnamon pink, Axl
  orange; gold while that character is in Hyper Mode; at a quarter of the
  life energy or less it flashes red. On the title screen and when the game
  ends it gets SDL's colour back.
- DualSense adaptive triggers (`pad_adaptive_triggers`), on the triggers
  bound to L, R and Z (the defaults: L and R): in a party member's command
  input R (Action Trigger) pulls like a gun's trigger that breaks when there
  is enough Weapon Energy (50) and is stiff when there is not, L (change
  party members, more than three members) resists softly and Z clicks;
  while walking in the field L and R (turn the camera behind the player)
  click; in Spider's card game R (new cards) clicks. The resistances start
  just before the point where the game counts L or R as pressed (a quarter
  of the trigger's travel). The triggers vibrate
  briefly when an Action Trigger, a party change, Spider's new cards or a
  Hyper Mode start. Everywhere else (menus, shops, conversations, enemy
  turns, the battle's pause, the settings menu, the pause key, another
  window in front) they relax, and when the game ends.
- Xbox One / Series trigger rumble (`pad_trigger_rumble`): the motors in the
  triggers pulse at those moments (also when the Action Trigger is refused
  and when L / R turn the field camera), at `rumble_strength`; off while
  `rumble` is off.

The feedback only reads the game state, so the game runs as without it.
Automated runs send nothing (`--test-pad-feedback` tests it on the virtual
`--test-pad` controllers).

Controllers are recognised when they connect (SDL's controller type, the
USB IDs and the name): Xbox 360 / One / Series, DualShock 4, DualSense,
Switch Pro, Switch 2 Pro (USB), Wii U Pro (Bluetooth), GameCube controllers
on the official adapter, a Mayflash adapter or as the Switch 2 GameCube
controller, and any other controller SDL knows. The Gamepad page shows player
1's controller and its kind. The device used last counts: pressing a button
on another controller makes it player 1's (unless "Controller for player 1"
/ `pad_device` keeps one, or player 1's controller was used less than half a
second before: a controller that a tool such as DS4Windows or BetterJoy also
shows as a virtual Xbox controller therefore stays one device), and typing a key bound to a GameCube input makes
the keyboard the device used last (hotkeys such as F12 do not). The button
prompts (`button_prompts`: `automatic`, `gamecube`, `xbox`, `playstation`,
`nintendo`, `keyboard`) follow that device; `gamecube` keeps the game's own
images. Scripted and hidden runs always keep the game's own images.

The button images are redrawn in real time for the device used last: the
icons in the texts, the battle HUD, the Action Trigger screens (X's charge
prompt, Zero's commands, Massimo's meters, Cinnamon's C stick, Axl's DNA
tiles and "START : Reset", Nova Strike, Calamitous Arts), the menus (L / R
page icons, the equipment screen's A / X / Y and "Sub Weapon X / Y", the Z
bar of the help window, the L / R plates in X's room), the title screen's
"Press START" and the "Hold START" hint of the cutscenes, and the help pages:
the field and battle controls pages show a schematic controller of the
device's kind (Xbox and Switch Pro controllers with the left stick high,
PlayStation controllers with both sticks low and a touchpad, the Wii U Pro
Controller with both sticks high above the D-pad and the face buttons, key
caps on a keyboard plate for the keyboard) instead of the GameCube controller
photo, every control a label names drawn where it is on the device and the
callout lines routed anew from the labels to them (a label naming two inputs
of which only the second is bound points at that one; a label whose inputs
have no binding gets a "none" sign after it, and one whose control no line
can reach, when more labels than there are ways in name one control, gets
that control's glyph after it), and the buttons in the help screenshots
(Block Map, Force Metal and Status screens with the letters of "Sub Weapon
X / Y", battle screen, About attacks, the Action Trigger and Final Strike
pages, Axl's DNA tiles) are redrawn in their small size in each language's
screenshot (where a field is too small for four key caps, the keyboard shows
one: arrows for the arrow keys, otherwise the first key). Each image shows the control bound to
that GameCube input on the device, so a rebinding changes it too: Xbox
coloured letters on dark buttons, PlayStation coloured symbols, Nintendo
letters by position (the GameCube A is the bottom button, labelled B on
Nintendo controllers), key caps with the key's name for the keyboard (the
letter on the keyboard layout in use; a letter the stroke font does not have,
as on a Cyrillic layout, is shown as the key's US name). All of
them are drawn by the port from shapes and its own stroke font, nothing is
copied from console makers' art. The GBA pictures of the help (the Game Boy
Advance's own buttons) stay as they are.

Bindings: GameCube controllers have their own set (`pad_gc_*`, "Bindings
for: GameCube controllers" on the Gamepad page), 1:1 as labelled: A, B, X,
Y as printed (SDL calls the face buttons by position, so `pad_gc_b=x` and
`pad_gc_x=b`), Z on the right shoulder, L and R the analog triggers together
with their clicks (`lefttrigger,misc3`: the trigger gives the analog value,
the click at its end the digital L), the C stick on the right stick. Every
other controller uses the standard set (`pad_*`), by position: the GameCube A
is the bottom face button. `nintendo_buttons=label` makes Switch Pro, Switch
2 Pro and Wii U Pro controllers follow the printed letters instead (A right,
B bottom, X top, Y left; the `a`, `b`, `x`, `y` of `pad_*` then mean these
letters on them). The Switch 2 Pro Controller and the adapters need
`libusb-1.0.dll` next to the executable; the official adapter and Mayflash
adapters in "Wii U" mode also need the WinUSB driver (Zadig, as for Dolphin;
not for Mayflash's "PC" mode), and only one program can use them at a time.

The Gameplay tab holds comfort options; apart from the walking speed and the
Difficulty section none of them changes how the game plays. The two party
options below, Fighters in battle and Spider after chapter 6, change it too;
they are not in this tab, only on the field menu's Extras page More options:

- Battle speed (`battle_speed` = `1`, `1.5`, `2` or `3`): the game runs that
  many times faster while a battle is on screen, from the encounter to the end
  of the results screen (the mode switch `g_gameMode` 8 under `gamemain`; in
  the debug battle of `--boot 4`, while the battle core task runs). Only the
  real-time pacing changes: the battle computes exactly the same frames as at
  1x (a run's pictures are bit-identical), only quicker. The picture keeps
  59.94 Hz: the frame nearest to each field is presented, the frames in
  between are computed only. VSync, also when it is forced in the graphics
  driver, does not hold back a PC that is fast enough: where a picture waits
  for the display (in the buffer swap or, with some drivers, in the drawing
  after it), one frame is shown for each field of the game's time and the
  frames between two pictures make up for the wait. The sound plays faster and
  higher, at the speed the battle really reaches. While an Action Trigger or a
  Final Strike reads the player's presses, the battle plays at 1x: their press
  windows, gauges, roulettes and time limits count frames, so they keep the
  original time to react; the 3 seconds in which a Final Strike can be
  accepted and its target chosen as well. The slowdown starts about half a
  second before the first press (at the "Go" of the mini games that show one);
  the intro before that and the attack after the presses run at the battle
  speed (`game_state.cpp` knows the steps of the `pl00_act_trg` …
  `pl09_act_trg`, `b_fs_check` and `b_final_strike` tasks that read the
  controller). Menus are not slowed: holding a direction in a battle menu
  repeats faster. With a fixed fast-forward speed held as well the speeds
  multiply; unlimited fast-forward stays unlimited. The speed is at most what
  the PC computes (2x needs 120 and 3x 180 battle frames a second; the test PC
  computes 440 to 670 in the debug battle), so 2x and 3x need a fast CPU; when
  the PC falls short the battle runs as fast as it can and the sound follows
  the speed reached. With VSync such a PC shows fewer pictures, down to about
  30 a second (25 on 50 and 75 Hz displays), where that brings it nearer to
  the speed; where it does not (at 60 Hz a PC that takes 11 to 16 ms for a
  battle frame reaches 1x either way) it shows all of them. 120 battle frames
  in a row that stay below 85 % of the chosen speed are named in `mmxcm.log`
  with what is known of the reasons (`battle speed: battle frames ... at
  1.20x, below the 2x chosen: ...`: the waits for the display or the graphics
  card, the time to compute the frames, textures and shaders built, the
  longest frame, the pictures shown), at most one line every 10 seconds.
- Text speed (`text_speed` = `normal`, `fast`, `instant`): how dialogue and
  message windows (the game's `kaiwawin`: the conversations of the field,
  the cut scenes and battle events) write a page. `normal` is the game's own letter-by-letter
  speed (its Options menu, Message Speed); `fast` writes 3 letters a frame;
  `instant` shows the whole page at once. A turns the page as in the game
  (pressing A while a page is written completes it), and nothing turns by
  itself; pages the game turns on its own after they are written keep the
  game's timing. Battle messages (the band at the top) and the texts of
  menus and help pages are shown at once by the game already. Unlike the
  options around it, `fast` and `instant` change the game's own timing: a
  page is complete sooner, so a recorded input plays differently.
- Walking speed (`walk_speed` = `1`, `1.5` or `2`): Mega Man X walks and runs
  that much faster in the field. Only the free walk: the dash and scripted
  walks stay, and random battles still come after the same distance. It is a
  convenience and no cheat (in v0.1.0 it was one, `cheat_walk_speed`; that
  name is still read and becomes `walk_speed` when the settings are saved):
  achievements, challenge badges and boss rush times keep counting. In
  return he keeps the original speed wherever a faster walk would beat a
  clock, a guard or an alarm: during the timed escape of chapter 2, on the
  Ulfat Factory's alarm floor (chapter 5) and on its running conveyor belts,
  past the patrol robots of Tianna Camp (chapter 3), among the laser sensors
  of Gaudile Laboratory (chapter 4), and in Grave Ruins Base (chapter 9)
  while a transporter's time runs. The halls around the alarm floor and the
  laboratory's rooms without sensors go at the chosen speed. The row says
  "1x here" where the original speed holds, with the reason. Also on the
  field menu's Extras page More options.
- Fighters in battle (`battle_fighters` = `3`, `2` or `1`; Fighters on the
  field menu's Extras page More options, not in F1): how many of the party
  fight, from the next battle on (or the game's retry after a defeat). The
  first ones of the field menu's own formation go; the others stay in the
  party, sit the battle out and are back when it ends, also after a defeat,
  an escape or a reset. The game's own rules do the rest: only the fighters
  get EXP and show on the results screen, there is no Rotation, and a Final
  Strike needs three. Three story battles keep the lineup the game forces
  (two with Zero in front, one with Spider), and the boss rush always
  fights with three. No effect on badges and achievements. In a challenge
  run with the rule Solo battles the row shows 1 and is fixed (a run with a
  chosen fighter has its own rules for who fights: Challenge runs, below).
- Spider after chapter 6 (`spider_stays` = `off`, `on`; Spider on the same
  page: Leaves or Stays, not in F1): in the original Spider leaves for good
  at the end of chapter 6. That scene and its message stay; with Stays he is
  back in the party as soon as Mega Man X walks freely in chapter 7 or
  later, also in a game that is long past it: with his level and EXP, the
  life energy he left with and his equipment from the stock (for a weapon
  sold meanwhile he takes his starting weapon, which no shop buys; sub
  weapons and Force Metals that are gone stay empty). He is the last of the
  party then (Formation moves him to the front), so it can have seven
  members, four of them in reserve. Choosing Leaves again takes him out the
  way the story does: his equipment goes back into the stock, nothing is
  lost or doubled. The story's scenes do not know about him. Saves do not
  depend on the option: one with Spider in the party keeps him when it is
  loaded at Leaves, as in v0.1.0 (the row says so; Stays, then Leaves takes
  him out). No effect on badges and achievements. In a challenge run whose
  chosen fighter is Spider he stays whatever the option says; the row then
  shows Stays and is fixed.
- Enemy info (`battle_info` = `off`, `hp`, `full`; off by default; also on
  the field menu's Extras page More options): a small row on the floor under
  an enemy's feet, in the game's font. Which enemies: `battle_info_enemies`
  (Info for in the Extras page, Enemy info for in F1) `target` (default:
  only the enemy you aim at, while you choose a command and while it plays,
  until the next command) or `all` (every enemy).
  The row: a short life energy bar (green,
  yellow below half, red below a quarter) and the value, which moves towards
  a new value as the party status panel's does. The value is the battle's
  own: the difficulty's enemy life energy and the cheats (one-hit kills, the
  damage percent: the damage numbers shown are what the bar loses) are in it.
  `full` adds one small line below with the elements that do not deal 100 %
  (`Fire 150%`, `Absorbs Thunder`, ...; nothing when all are normal), with the
  game's own words, but only for enemy types you have defeated at least
  once (the enemy lexicon's count); the others show `???`. Status immunities
  are on the enemy lexicon's page in the Extras book. The rows stay below the
  band of the battle messages and above the party status panel, follow the
  enemies in every widescreen mode, and are hidden whenever the game
  hides its party status panel (cut scenes, victory, results) and while a
  battle menu, the analyzer, an Action Trigger or a Final Strike is on
  screen. Damage numbers and target marks are drawn over it.
- Difficulty (this section changes the game; the defaults are the original):
  - Random encounters (`encounter_rate`, percent of the original rate, 0 to
    200; the menu offers Off, 25 … 200 in steps of 25): how often a random
    battle starts while you walk in the field. The game rolls for an
    encounter once you walked a stretch since the last roll, and only after a
    least distance since the last battle; both distances are divided by the
    rate, so at 200 % the way between two random battles is half as long and
    at 50 % twice as long (a walk of 12000 frames in stage 1 area 4 met 26
    random battles at 100 %, 13 at 50 % and 48 at 200 %). `0` means no random
    battles at all. Story, event and boss battles start as in the game.
    Applies at once. In a challenge run with the rule No random battles the
    row shows Off and is fixed.
  - Difficulty (`difficulty` = `easy`, `normal`, `hard`, `custom`) and its
    four values in percent of the original: the enemies' life energy (story
    bosses included), the damage enemies deal to the party, and the EXP and
    zenny of a won battle. `easy` = life energy 75, damage 50, EXP and zenny
    150 (shorter, forgiving fights and a party that levels faster); `hard` =
    life energy 150, damage 150, EXP and zenny 100 (longer fights with harder
    hits, and no extra EXP, so the party does not simply out-level them);
    `normal` is the original game; `custom` uses `enemy_hp` and
    `enemy_damage` (25 to 400) and `exp` and `zenny` (0 to 500). Life energy
    is set when the enemies appear (also those called in during a battle and
    the game's retry after a loss), so a change applies from the next battle
    on; a battle under way keeps its enemies. Damage applies from the next
    hit: every hit on a party member, at least 1 and at most 9999 (the
    damage numbers show what is taken). EXP and zenny change on the results
    screen as shown and as credited; the game's limits stay (999,999 for a
    battle, 9,999,999 zenny, level 99 or New Game+'s level limit). The boss
    rush keeps best times only with enemy life energy and damage at 100 %
    (Extras tab).
- Fast-forward: the key held or switched on and off (`ff_mode` = `hold` /
  `toggle`), and its speed (`ff_speed`: 0 = as fast as possible, where the
  sound skips; 2, 3 or 4 = that many times the normal speed, the sound plays
  that much faster and higher). A mark at the top right shows it is on.
- Pause: the pause key (Pause by default) stops the game at the next frame
  and continues it; `pause_on_focus_loss` pauses while the window is in the
  background. A "Paused" box shows which.
- Extras in the field menu (`pause_menu_extras` = `on` / `off`, on by
  default): the field menu (Y) gets one more entry at the end of its list,
  Extras ("Bonus" in French; the line at the top names what is in it: "Save
  slots, options, checklist and more"), with pages of the port inside the
  game's own menu: the game's windows, font and button icons, in the game's
  language.
  It opens and closes like the game's own pages: it slides in, L and R
  turn its pages ("{L}/{R}: Page 2/14" at the bottom right, wrapping from
  the last page to the first; 15 pages in a randomized game), B goes back
  to the list (the cursor stays on Extras; from an area's pickups in the
  checklist, an enemy's details in the enemy lexicon or the randomizer's
  spoilers, B goes back a step first) and Y closes the menu (on the
  equipment sets Y stores a set instead, on the save slots it saves). The
  page last shown opens again while the program runs. The pages, in the
  book's order:
  - **Next objective**: the chapter with its title, the place as the
    game's area banner names it, and the next step of the story in a
    sentence or two ("Search the camp for Nana, the system operator."),
    read from the chapter, the place and the game's event flags. It never
    tells more than the next step: no names before the story shows them.
    The same window comes up for a few seconds after a save was loaded
    (`load_recap` = `on` / `off`, on by default; A or B closes it).
  - **Save slots**: ten save slots of the port beside the memory card,
    under the quick save and the autosave (those two rows only load). Each
    row shows the slot's number, the chapter, the place (the area banner's
    names), the play time and when it was saved; the window on the right
    shows the scene the slot was saved in (the field as it was the frame
    before the menu opened, 192x144) with the chapter's title, the place,
    the party, the leader's level and the date below it. Up/Down choose
    (wrapping, the list scrolls), Y saves into the slot (asks first when it
    holds a save), A loads (asks first: "Load? Unsaved progress is lost."),
    X deletes (asks first); A answers yes, B no. Saving and loading follow
    the quick save's and the quick load's rules for the field the menu was
    opened from: where F5 or F9 would be refused (the timed escape of
    chapter 2, an area without a known start, the debug menus for a load)
    the page buzzes and says why. A load closes the menu the game's own way
    and then goes the quick load's way (the same state as F9). A damaged
    slot file shows "Damaged", a missing or unusable picture "No picture".
    The files are `save/quick/slot1.sav` .. `slot10.sav` with
    `slot1.png` .. (see Quick save and autosave below).
  - **More options**: battle speed, text speed, enemy info, more time for
    Action Triggers ("Trigger time", in F1 under Graphics, Accessibility),
    walking speed, random encounters and difficulty, the same settings as in
    F1 (Gameplay), and the two party options, Fighters (3, 2 or 1 in battle) and Spider
    (leaves or stays after chapter 6), in a New Game+ also its enemies'
    strength ("NG+ enemies") and its level limit (see New Game+ below), as
    rows of the game's own Options page: Up/Down choose a row (its help
    line is at the bottom), Left/Right change it. A change applies at once
    and is saved to `settings.ini` when the page is left. With a custom
    difficulty its four values are shown below in grey: they are set in
    F1. The page has more rows than fit and scrolls; the top right shows
    which ones ("1-9/10"). Easier than Normal (enemy life energy or damage below 100 %), the
    difficulty's help line says that no boss achievements unlock; the
    encounters' help line says that a challenge run earns no badges below
    100 %. A row that a rule of the challenge run fixes (Fighters: Solo
    battles, Encounters: No random battles) is grey, shows the value in
    force and names the rule in its help line; Left/Right only buzz.
  - **Auto battle**: its mode and its boss battles row (only here and in
    `settings.ini`), rows like the page before.
    Auto battle (`auto_battle` = `off`, `attack`, `repeat`; `attack` by
    default, off in automated runs unless `--auto-battle`) is for
    levelling: in a battle, a push of the C stick (any direction) turns it
    on (the game's decide sound) and the next push off again (its cancel
    sound); it stays on from battle to battle until it is turned off, and
    turns itself off at the title screen and when a save is loaded (a quick
    load, a save slot, the memory card), so a game always begins with the
    player in command. While it is on, every party member's command input
    is answered with the presses a player would make, one every third
    frame: `attack` presses A, the main weapon's normal attack on the enemy
    under the game's cursor (the game puts it on the first living enemy, so
    the party fights one enemy at a time); `repeat` gives each fighter the
    last command the player gave it in this battle again (a turn auto
    battle took keeps that command, so a sub weapon left out for want of
    Weapon Energy goes again once there is enough): the cursor goes back to
    the enemy it attacked while that one lives (else it stays on the game's
    choice), the sub weapons it fired go again while they are offered and
    the Weapon Energy suffices, then A; a turn that ended in anything else,
    and a fighter's first turn, become a normal attack. Auto battle never
    uses items, never starts Hyper Mode, never presses an Action Trigger's
    or a Final Strike's timed buttons, and lets an offered Final Strike go
    (B). It pauses (and
    presses nothing) while a fighter on the field has less than 30 % of its
    life energy, and in boss battles unless the row Boss battles
    (`auto_battle_bosses` = `pause` / `continue`) says Continue. A small
    badge under the left end of the command navigator shows the C stick's
    glyph and "AUTO": green with the mode while it runs, orange with the
    reason of a pause ("LE < 30 %", "Boss battle"), grey in a command input
    while it is off. Turning it off in the middle of a turn hands that turn
    to the player at once. `mmxcm.log` names every choice
    (`auto battle [frame N]: X: attack on Preon Gunner (unit 3, id 1)`).
  - **Hints and markers**: the dispatch notice (as in the Game tab), the
    load recap and the chest markers (both only here and in
    `settings.ini`), rows like the page before. Chest markers
    (`chest_markers` = `on` / `off`, on by default): the field minimap
    shows every unopened treasure chest of the area as a diamond
    with a dark rim in the colour of the chest's crystal (blue, green, pink
    or yellow), gently brightening and dimming, gone the moment the chest
    is opened. (The randomizer moves the contents, not the chests: there
    the colour only tells what kind of thing is inside when it keeps the
    chests' colours.) The game's own minimap already marks the same
    chests, as small cyan squares that look like open doors; the markers show no
    other chest than those (hidden items stay for the Treasure Radar) and
    appear only where the minimap does (not in battles, cut scenes or
    menus), in every widescreen and HUD placement. Challenges
    (`challenge_select`, on by default): the Challenges window after the
    title's New Game (see Challenge runs below); off starts New Game at
    once, as the original does.
  - **Challenges** (see Challenge runs below), right after the settings: in a
    challenge run first the run's rules, one bar per rule with ON (green),
    OFF (grey, not chosen) or Switched off (orange; Ironman after a lost
    battle: Lost), then what the run can
    still earn (a badge per rule on at the ending, or in orange why
    nothing: a cheat, settings easier than Normal); small at the bottom the
    run's code (Sharing a run, below) and the rule for every badge. Up/Down
    choose (the list scrolls); A on a rule that is on asks "Switch it off for this run?" (A
    yes, X or another button no); a rule that is off only gives the
    buzzer, it never comes back on. X shows the badges instead (and back):
    one bar per rule and one for three or more rules at once, light yellow
    with the date it was earned or grey with "Not earned", and at the end
    (Up/Down scroll) one with the seven characters of Solo battles, each
    name green once their badge is earned. Outside a challenge run the page shows the badges
    only, the count earned, and how to start a run (New Game, or first
    Challenges on in Hints and markers).
  - **Checklist**: every treasure chest and hidden item of the game (the
    ones the Treasure Radar shows), per place and area with the game's own
    names and opened / total, and the game-wide count of chests and hidden
    items at the bottom. The places the player has not been to yet share
    one "???" row at the end, and an area not visited yet is "???" without
    a count (an area counts as visited once its minimap shows a part of it
    or one of its pickups is opened), so the list gives away neither how
    many places are left nor what they hold; an area the game opens only
    after it was cleared is not listed before then (its pickups still
    count in the game-wide total). Up/Down choose (wrapping), Left/Right
    jump to the previous / next place, A on a visited area lists its
    pickups: opened ones with the item and the amount,
    unopened ones as "???" (never what they hold), hidden items marked
    "Radar"; Up/Down scroll, B goes back to the areas. What a box holds
    comes from the game data in memory, so a randomized game shows what its
    boxes held. No pickup is marked as missable: the check of the game's
    code (docs/ARCHITECTURE.md, "Checklist") found none that closes after a
    story point.
  - **Equipment sets**: three sets per party member of what the game's
    Weapon and Force Metal pages equip (the main weapon, the X and Y sub
    weapons, the Force Metals). Left/Right choose the character, Up/Down
    the row: Current (what is on now), Set 1..3; the right half shows the
    row's equipment with the game's names, grey for what cannot be put on
    now. Y stores the current equipment in the set (replacing one asks
    first), A puts the set on with the game's own rules (an item is only
    taken from stock: what is sold or worn by another character is
    skipped, "2 items missing"; a slot whose item is missing keeps its
    current item; the Force Metals only once the Force Metal page is in
    the menu), X clears the set (asks first). "Immunity 11 > 9" is the
    game's erosion check for the Force Metals the row would put on
    (orange: over it, they overload in battle). The sets are kept with the
    saves in
    `save/equipsets/saves.txt` (never in the memory card data): a save
    keeps the sets it was made with, and loading it brings them back.
  - **Statistics**: time played, battles won / fought, enemies and bosses
    defeated, Action Triggers, zenny earned / spent, Force Metals found and
    distance walked, as counted for the achievements (Extras tab).
  - **Chapters and records**: the time played in each chapter, the
    achievements unlocked (of 63), the fastest boss victory and the games
    cleared.
  - **Dispatched units**: the Mettaur dispatch (see Mettaur dispatch timers
    below), X calls the units on their way back at once; before chapter 4 the
    page only says from when it is available.
  - **Force Metal recipes**: every recipe of the Force Metal Generator,
    told exactly as much as the generator's own list tells (closed until
    the generator is in the field menu): a name shows once that Force
    Metal was obtained or when it can be made now, otherwise one "?" per
    letter (cyan: the recipe is known, grey: not yet; "New" as in the
    generator). The recipe under the cursor shows the required level, the
    Force Metal Energy used and in stock, whether it was refined before
    (a star in the list too) and "Ready" when it can be made now, and the
    ingredients as in stock / needed (grey: missing); the bottom band
    shows the Force Metal's description, or for a recipe not known yet the
    game's own hint how to get it. Up/Down choose (wrapping), Left/Right
    jump 8, X filters: all, known recipes, ready now.
  - **Enemy lexicon**: the enemy lexicon of the F1 Extras tab (Enemy
    lexicon below) in the game's own names and words: every enemy by its
    number, "???" until you meet it, then its name with how often you met
    and defeated it (bosses in yellow once defeated). Up/Down choose
    (wrapping), Left/Right jump 7, X filters (all, met, defeated), A opens
    the enemy: level, life energy (at the difficulty set now), the damage
    it takes from fire, water and thunder (orange: weak, cyan: resists,
    grey: immune, green: absorbs), the status effects it is immune to, its
    two drops (as the game in play drops them, randomized ones included)
    and the two items that can be stolen, with their chances. Those values
    show only for an enemy defeated at least once (as the battle info's
    weak points); one only met shows its name, its counts and "???". In
    the details Up/Down step through the enemies met and B goes back to
    the list. The bottom line counts the enemies met and defeated of all
    115 (or says that nothing is counted: `achievements=0`).
  - **Achievements**: the 63 achievements of the F1 Extras tab with our
    own English, French and German names and descriptions: light yellow
    with the date once unlocked, otherwise "Locked" or the count so far
    where the F1 list has a progress bar ("9 / 100", "0:37:04 / 1:00:00").
    The description of the one under the cursor is shown below the list. A
    boss's name shows only once its achievement is unlocked, a hidden
    achievement only as "Hidden achievement" until then. Up/Down choose
    (wrapping), Left/Right jump 6, X filters (all, unlocked, locked). The
    bottom line counts the unlocked ones, or says why nothing unlocks
    (`achievements=0`, a cheat); easier than Normal, the boss feats and
    boss rush achievements that cannot unlock then are orange.
  - **Randomizer**: only in the book while the game in play is randomized
    (see Randomizer below): the run's code (Sharing a run), the seed and preset, each
    option, and how many of the shuffled treasure boxes are open. Nothing
    of the tables is shown unless asked: X asks "Show spoilers?" and A
    opens a list of the treasure boxes already opened, each with what it
    held in this game and what it holds in the original game, the box's
    chapter and place at the bottom; B goes back. Never more than what was
    found (the whole spoiler log stays in F1 and `save/randomizer`).
  `off` keeps the original menu; a change applies the next time the menu
  opens.
- Quick save: the quick save key (F5), the quick load key (F9), the two
  slots with their chapter, area, play time and date and a Load button each,
  Save now, the autosave (`autosave` = `off` / `area`, at least
  `autosave_interval` minutes apart, 0 to 30, 0 = every area) and where a
  quick load starts (`quick_load_position` = `exact` / `entrance`); see
  below.
- Screenshots: the screenshot key (F12) saves the game picture as
  `MMXCM_PC_<date>_<time>.png` into `screenshots/` next to the executable
  or into `screenshot_folder` (a relative folder is next to the executable
  as well), at the internal resolution or, with `screenshot_43`, scaled to
  the 4:3 shape the window shows (1194×896 at 2x; with native widescreen the
  widescreen shape: 16:9 1594×896, 21:9 2124×896, 32:9 3184×896).
- Window and on-screen display: the frame rate display (`show_fps`),
  notifications (`notifications`; screenshot saved, controller connected,
  the fast-forward mark), hiding the mouse cursor over the game after two
  seconds (`hide_cursor`) and remembering the window size, position and
  fullscreen state at exit (`remember_window`, which writes `width`,
  `height`, `window_x`, `window_y`, `fullscreen`).
- Game: the language and the console loading times (`language`,
  `dvd_timing`). The game reads both while it runs, so a change applies the
  next time it starts.
- Discord: Rich Presence on or off (`discord_presence`), the language of the
  names in it (`discord_names`) and the connection status; see below.
- Game Boy Advance radar: off, a picture in a corner of the game or a second
  window, and how it looks and sounds; see below. Unlike the other options
  it changes the game as a GBA on a controller socket does on the console:
  with it on, the field menu's Treasure Radar finds a GBA.

The top of the Extras tab says what the field menu's Extras entry holds
(save slots, checklist, challenges...) and has buttons that jump to its own
sections Boss rush, New Game+ and Randomizer.

The Extras tab lists the achievements (unlocked with their date, locked
ones with a progress bar where there is something to count, hidden ones
masked until they unlock) and the play statistics, switches the tracking
(`achievements`) and the unlock popup (`achievement_popups`) on and off,
resets both after a confirmation, shows the enemy lexicon (`lexicon_names`)
and starts the boss rush (`boss_rush_party`, `boss_rush_heal`) with its best
times and New Game+ from a cleared game, and sets up the randomizer for the
next new game (`randomizer`, `run_code`, `randomizer_seed`, `randomizer_chests`,
`randomizer_shops`, `randomizer_prices`, `randomizer_drops`,
`randomizer_encounters`, `randomizer_weapon_stats`, `randomizer_sub_weapons`,
`randomizer_force_metals`, `randomizer_start_equipment`, `randomizer_weaknesses`,
`randomizer_chest_colors`); see below.

The Game tab shows the state of the running game: the Mettaur dispatches
with the time each one has left (`dispatch_names`, `dispatch_notify`); see
Mettaur dispatch timers below.

The Cheats tab offers the port's own cheats: switches (battle cheats such as
`cheat_invincible` and `cheat_damage`, `cheat_rewards`, `cheat_always_drop`,
`cheat_sub_tanks_full`, `debug_controller2`...) and one-shot buttons (full
heal, party level, sub tanks, zenny, Force Metal Energy, all items, Force
Metals, weapons and sub weapons); see Cheats below.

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

### Music packs

Your own music files can play instead of the game's songs. Nothing of the
kind comes with the port: the files are yours and stay on your PC.

1. `MMXCM_PC.exe --list-music` prints the song ids (a song is an entry of the
   game's BGM table), each song's name and where it plays: the field areas,
   the event battles and their bosses, random battles, title, chapter title,
   game over, staff roll and so on (songs without a place listed are started
   by the cut scenes' scripts).
2. Put a file per song into the folder `music` next to `MMXCM_PC.exe` (or the
   folder `music_folder` in `settings.ini` names), named by the song id
   (`013.ogg`, `13.ogg`) or by its name (`zako_battle.ogg`; a name covers
   every id that plays that stream, a numbered file wins over a named one).
   Ogg Vorbis, FLAC, WAV and MP3 work, mono or stereo, at any sample rate.
3. By default a file loops as a whole. An optional text file of the same
   name (`013.txt`) sets the loop and a volume:

   ```
   loop_start = 441000      ; samples of the file, or seconds: 10.0s
   loop_end = 5292000       ; default: the end of the file
   loop = off               ; play once (default: on)
   volume = 80              ; percent
   ```

The replacement starts when the game's song starts and follows that song at
every moment: the game still plays its own stream, muted, so it runs exactly
as with its music, and the file plays with the stream's volume, so fade-ins,
fade-outs, stops, the game's Options music volume and `music_volume` all
apply. A song without a file, or with a file that cannot be read (the log
says why), plays as in the game. Settings menu, Audio, Replacement music:
the switch (`music_pack`), the folder with Open and Rescan (after adding
files) and how many songs it replaces; Open creates the folder if needed,
and a song that plays goes on through Rescan as long as its file stays the
same. A file is read and opened on a thread of its own when its song starts
(the game's frames go on meanwhile; the muted stream plays until the file
is ready), and an MP3 gets a seek table, so a loop jumps to `loop_start` at
once. Automated runs never load a music pack unless `--music-pack DIR` names
one, and they open a file at once (the same sound every run).

### Texture packs

HD texture packs made for Dolphin (its "custom textures") work as they are:
the port names every game texture exactly as Dolphin does. Nothing of the
kind comes with the port.

- **Using a pack**: put the pack's game ID folder (`GXRP08`; a pack for the
  US release's `GXRE08` or a region-free `GXR` folder works too, since the
  names are hashes of the texture data) into the folder `textures` next to
  `MMXCM_PC.exe` (or the folder `texture_folder` names) and switch on
  Settings menu, Graphics, HD texture pack (`texture_pack=1`). Subfolders of
  any depth are read. Files are PNG images named
  `tex1_<w>x<h>[_m]_<texture hash>[_<palette hash>]_<format>.png`, with
  `_mip1`, `_mip2` ... for their own mip levels (else the levels are
  generated), `$` in place of the palette hash for one image that fits every
  palette, and `_arb` for mip levels with their own content. An image may
  have any size with the original's shape (a whole multiple is best) up to
  16384 pixels a side and 64 megapixels (larger files are skipped with a note
  in the log); it replaces the texture where the game draws it. The files are
  read in the background, most of them while the game loads the area or battle
  that needs them, and until its image is ready a texture is drawn as the game
  has it: with a large pack some textures turn sharp a moment after they
  appear instead of holding the game up (`texture_pack_async=0` in
  `settings.ini` waits for each file at its first draw instead). Rescan in the
  menu reads the folder again after changes; the log names each file used and,
  at exit, how many were used and unused and how many images that had been drawn
  were read again because the port keeps at most 256 MB of them (many: the
  pack's images are large for that; 4x is a good size). Pictures the game
  copies from the screen (blur and transition effects) and the movies are never
  replaced (as in Dolphin; the port plays the movies itself, so their frames
  have no texture names). DDS files and interlaced PNGs are not read (the log
  says so for a PNG).
- **Button prompts**: with the GameCube prompts the pack's pages are used as
  they are. While another controller's prompts are shown, its button images
  are drawn on the pack's pages, at the pack's resolution: the pack's art
  and labels stay, only the GameCube buttons are replaced. An image of such
  a page has to be a whole multiple of the original's size (2x, 3x, 4x ...);
  for any other the game's own page is used, and the log says so. The two
  help pages with the controller and its callout lines are always drawn by
  the port for another controller.
- **Font**: a pack that has the game's font pages (`mj01e` and `mj02e` on the
  PAL disc) wins over the port's HD font, so its letters match the rest of
  the pack; the log says so once, and Graphics shows a note below HD font. HD
  font "On, over a pack's font" (`hd_font=over_pack`) shows the port's HD
  font instead (at an internal resolution of 2x and above) and keeps the
  rest of the pack.
- **Making a pack**: switch on Graphics, Dump textures (`texture_dump=1`):
  every texture the game draws is written once, with its mip levels, into
  `textures_dump/GXRP08` next to `MMXCM_PC.exe` (a file already there is
  kept), under the same names Dolphin's texture dump uses. Edit or upscale
  them, keep the names, and put them into `textures/GXRP08`.

Automated runs read no pack and dump nothing unless `--texture-pack DIR` or
`--texture-dump` asks for it, and they read each file where it is first drawn
(the same pictures every run) unless `--texture-pack-async` is given.

### Photo mode

The photo mode key (F10, `hotkey_photo_mode`; on a controller both stick
clicks pressed together, as long as neither is bound to anything) pauses
the game and shows its last frame from a free camera, without the HUD. The
key again or Esc goes back to the game, which continues exactly where it
stopped. While frame interpolation is on photo mode starts at once;
otherwise the game runs two more frames first (it records them to draw them
again; also when the game was paused with the pause key, which holds it
again afterwards).

- Keyboard and mouse: W A S D move, Q / E move up / down, Z / C roll, the
  arrow keys turn; hold a mouse button and move the mouse to look around;
  the wheel (or + / -) zooms; Shift moves four times as fast, Ctrl a quarter
  as fast; R resets the view; H shows or hides the HUD; Tab hides the help
  panel.
- Controller: the left stick moves, the right stick looks, the triggers move
  down / up, the shoulder buttons roll, the D-pad zooms, a left stick click
  held moves faster; A saves a screenshot, X shows or hides the HUD, Y
  resets the view, Start hides the help panel, B goes back to the game. A, B,
  X and Y are where the game has them by default: the Xbox positions (on a
  PlayStation controller Cross saves and Circle goes back; on a Nintendo
  controller the bottom button saves, or the one labelled A with
  `nintendo_buttons=label`), the labels on a GameCube controller. The help
  panel names the buttons of the controller in use.
- The screenshot key (F12) saves the photo camera's picture as
  `MMXCM_PC_photo_<date>_<time>.png` in the screenshot folder, at the
  internal resolution and in the widescreen shape when that is on (as the
  screenshot key's other pictures; `screenshot_43` applies). The help panel
  is never in it.
- Hidden HUD: all of the game's 2D (status panels, menus, messages,
  subtitles, letterbox bars, fades, the lens flare) and its 3D windows (the
  minimap), the GBA radar's corner picture, the frame rate display and
  notifications. H shows them as the game drew them. Screen effects that
  work on the picture itself (glare, focus blur, heat haze) stay.
- Settings: F1 → Controls → Hotkeys has the key and the camera's move and
  turn speeds (`photo_move_speed`, `photo_look_speed`, percent).

Limits: the game decides what to draw for its own camera, so objects
outside the original view (behind it, in other rooms or sections) may be
missing and models facing the original camera (sprites, billboards) keep
facing it; effects drawn on the screen stay where they were (HUD, the lens
flare when shown); reflections (sphere maps) keep the original camera's;
movie frames (and frames of more than 250,000 vertices; the scenes tried had
at most about 92,000) show the frozen picture without the free camera (the
panel says so). There is no high-resolution capture: the picture has the
internal resolution. Native widescreen (16:9 to 32:9), MSAA and frame
interpolation work with it.

### Quick save and autosave

Besides the game's save points, which save to the memory card, the port has
two slots of its own: the quick save and the autosave, and the ten save
slots of the field menu's Extras page Save slots. They are files in
`save/quick/` next to the executable (`quick.sav`, `auto.sav`,
`slot1.sav` .. `slot10.sav`, each with a 192x144 picture of the scene it was
saved in: `quick.png`, `auto.png`, `slot1.png` ..; a slot without its
picture still loads), and nothing
of this ever reads or writes the memory card (`save/cardA/`). A slot holds
what a memory card save holds, in the same form the game's save code
prepares it: the chapter, the area, the party with its status, the items
and equipment, the event flags, the play time, the options and the game's
records. A quick save does not count as a save for the game's own records
(the save count).

- The quick save key (F5) saves while Mega Man X walks freely in the field.
  Everywhere else a notification says why not: during a battle, a cut
  scene, an event, a conversation, with a menu, a shop or the save screen
  open, during a transition between areas, during the timed escape of
  chapter 2, on the world map, the title screen or in the debug menus.
  Saving only reads the game's memory; the game goes on exactly as without
  it.
- The quick load key (F9) loads the quick save. On the title screen (Press
  START or its menu, also after the options or the memory card screen) it
  loads at once; while the title fades in or out, or the options or the
  memory card screen are open, a notification says so. In the field a
  confirmation comes first (Load / Cancel: Enter, Space or A load; once
  the arrow keys or the D-pad highlighted a button they press that one, so
  on Cancel they cancel; Esc or B cancel), then the game goes back through
  the title the way a game over's Continue does and loads it there, the
  way the memory card screen loads a save. Elsewhere it is refused like a
  quick save.
- Autosave (`autosave=area`, off by default): when you enter another area
  and can walk there (after a cut scene that starts there, once it ended),
  the game is saved into the autosave slot, at most every
  `autosave_interval` minutes (default 2; 0: every area). The first area
  after a start or a load does not count.
- A quick load puts Mega Man X where he stood when the game was saved, with
  the camera as it was (`quick_load_position=exact`, the default), or at the
  entrance he came into the area by (`entrance`), as the game's own saves
  start at the save point's entrance. A saved position without floor under
  it falls back to the entrance.

The settings menu's Gameplay tab shows both slots (chapter, area, play time,
when they were saved) with a Load button each (in the field after the same
confirmation; Esc or B cancel it, and closing the menu drops it) and a Save
now button for controllers. Below them it says where the ten save slots are
(the field menu's Extras page Save slots, above) and lists the used ones, one
line each with a Load button, which works the same way and on the title
screen too; saving into them and deleting them stays on that page. A slot
whose file is damaged or belongs to another game is refused with a
notification. The side files of the
randomizer, the equipment sets and the cheat marks know them as `slot1` ..
`slot10`, and deleting a slot there removes its lines.

### Achievements and statistics

While you play, the port watches the game and counts what happens; it only
reads the game's memory, so the game runs exactly as without it
(`achievements=0` stops the counting). Everything stays on this PC in
`save/achievements.json` next to the executable (written through a
temporary file, so it is never half written).

- Statistics: time played (while a game runs: not the logos, the intro
  movie or the title screen) and time per chapter, battles fought, won, fled
  and lost, enemies and bosses defeated (with each boss's fastest win),
  game overs, Action Triggers (per character), Hyper Modes, Final Strikes,
  Axl's DNA changes, the highest level of each character, zenny earned and
  spent, the hidden treasures of the GBA radar and the item boxes opened
  (the best game so far, out of the ones the area data holds), the Force
  Metals obtained and made at the Force Metal Generator with the Force
  Metal Energy spent there (the best save so far), the largest party and
  the distance walked in the field.
- 63 achievements with this port's own names: every chapter cleared, every
  story boss, battle, party, level and zenny milestones, firsts of Action
  Triggers, Hyper Mode, Final Strike and DNA change, a story boss without
  damage and one in less than 90 seconds, the radar's treasures, Force
  Metals (1, 25 and 50 kinds obtained; 1, 10 and 30 kinds made at the
  generator; every open Force Metal slot of a party of three or more
  filled), play time, the boss rush, New Game+ (the second and the fifth
  playthrough finished, the last enemy of the story defeated with stronger
  enemies on when that battle began, a character at level 150), the Solo
  battles badges of all seven characters, and a few hidden ones. The Force
  Metal ones read the save's own records (the game's Data library), so a save
  that already has them counts at once. The bosses' names come from
  the game's own enemy names at run time; a locked boss achievement only
  names the boss's chapter, so the list tells nothing of the story ahead.
- Story progress counts from any save you play: a save in chapter 5 has
  chapters 1 to 4 and their bosses behind it. An achievement never locks
  again, so loading an older save takes nothing away.
- When one unlocks, a small notice shows in the top right corner for a
  few seconds (`achievement_popups=0`: none). It is drawn into the window
  only, never into screenshots.
- Battles of the debug menus and of the boss rush do not count for the
  story statistics; the boss rush has its own achievements and times.
- Every difficulty counts for the story's achievements, but the feats (a
  story boss without damage or in less than 90 seconds) and the boss rush
  achievements, and the one for the last enemy of a New Game+ with stronger
  enemies, need fights at least as hard as the original ones (enemy
  life energy and damage at 100 % or more: `normal`, `hard`, or `custom`
  with `enemy_hp` and `enemy_damage` of 100 or more). With a cheat on
  nothing unlocks (see Cheats).
- Automated runs count in memory but never write the file or show a popup
  (unless `--test-achievements`).

### Enemy lexicon

The Extras tab's Enemy lexicon lists the game's enemies (115: every entry of
its enemy table that has a name; an enemy fought in two forms, such as a
boss met again later with other values, has an entry for each). An enemy
shows as "???" until you meet it in a battle; then the list gives its name,
kind (the game's own kinds: Mechaniloid, Preon, Mettaur, Beast, Human,
Insect, Energy, Boss), level and how often you met and defeated it, and
selecting it shows what the game's enemy table holds for it:

- life energy, power, armor, shield and speed (with the bonuses of the
  weapon the table gives it), and the EXP, zenny and Force Metal Energy it
  is worth; at another difficulty than Normal also the life energy it has in
  battle (and the EXP and zenny, when they change), and in a New Game+ with
  stronger enemies the raised values it has there;
- the damage it takes from fire, water and thunder attacks (200 % down to
  25 %, immune or absorbs, as the game's analyzer shows them);
- its chances against the status effects (virus, bind, freeze, berserk,
  blind, DOA), the drains and the stat downs: the chance before the level
  difference, which adds up to 25 % for an attacker of a higher level and
  takes as much for a lower one, or immune;
- its two drops with their chances (rolled after a won battle, only while
  you carry fewer than 9 of the item; each "Good Luck" Force Metal worn in
  the party adds 3 %, or what a game with randomized Force Metal values made
  of it, not to a 1 % chance) and the two items Marino's "I'll Take That!"
  or the sub weapon "Item Capture" can steal;
- where you met it first (the area, or "in a boss rush") and when.

Bosses (the table's own Boss kind, and the boss of every event battle) are
shown in gold. A search field, the order (by number, name, level, most met,
most defeated) and "Bosses only" filter the list. The names come from the
game's own name lists at run time, in English or in the language the game
runs in (`lexicon_names` = `english` / `game`); the program's own words stay
English. It only reads the game's memory and data, so the game runs exactly
as without it. A battle counts in the story and in a boss rush (not the
debug menus); a retry after a loss is no new meeting. The counts are kept in
`save/lexicon.json`, counted while `achievements=1` (the tracking switch of
the Extras tab), and "Reset the lexicon..." starts it over. Like
`save/achievements.json`, the file is written with the default settings
(after the first battle); `achievements=0` stops both. Automated runs count
in memory only (unless `--test-lexicon`).

The field menu's Extras entry has the same lexicon as its page Enemy
lexicon, in the game's windows, font and language (the names always in the
game's language there). It shows less than this tab: no values at all
before an enemy was defeated once (as the battle info's weak points), and
then only what a player looks up in a fight: level, life energy, the
elements, the status immunities, drops and steals.

### Mettaur dispatch timers

From chapter 4 on, the dispatch center at the Hunter Base sends up to
three units (D-Shark, Mettaur, Patrol Dog...) to one of eight
destinations, and they come back after a while, but the game never shows
how long that takes. The settings menu's Game tab (F1) lists the eight
destinations with the game's own names:

- the state: Locked (shown as "???" until the story opens it), Available,
  Away with the time left as h:mm:ss, Back, or Explored (nothing left to
  find there);
- the units sent, for a dispatch that is away or back;
- "Back: open the dispatch menu at the Hunter Base" once the time is over:
  the game ends a dispatch only when its dispatch menu opens, so the units
  stay away until then; "Back: the results wait in the dispatch menu" once
  the game has brought them back and their results are not seen yet.

The times count the game's own clock, the play time of its pause menu (60
counts a second): they stop while the game is paused (the pause key, the
settings menu, photo mode, the window in the background) and run faster
with fast-forward or a `battle_speed` above 1x in battles. They go with
every save and load as the game's own state does. A short notice at the
bottom left says when a dispatch's time is over while you play
(`dispatch_notify`, on by default, shown even with `notifications=0`). The
names are in English or in the language the game runs in
(`dispatch_names` = `english` / `game`); the program's own words stay
English. What the units will bring back is decided by the game when they
leave and is not shown, but the time is part of that roll: each unit that
fails adds 5, 3 or 1 minutes (slot 1, 2 or 3), so a longer time than usual
for the same team and destination hints at failed units; items, zenny and
level gains stay hidden. The tab only reads the game's memory while a game
runs (not on the title or during a boss rush), so the game runs exactly as
without it, but for one button: **Units return now** ends the wait of every
dispatch on its way, which then shows as "Back: open the dispatch menu at
the Hunter Base". It works while Mega Man X walks freely in the field. This
is a convenience and no cheat (in v0.1.0 it was one): what the units bring
back was decided when they left, and achievements, challenge badges and
boss rush times keep counting.

The same list is the eleventh page (before the Force Metal recipes) of the
field menu's Extras entry (`pause_menu_extras`), in the game's own
windows and font and in the language the game runs in: one bar per
destination with the game's name
for it ("???" while it is locked), the dispatch menu's own word for its
state (Deployable, Deployed, Returned) or Explored, and for units on their
way the time left, which keeps counting while the menu is open (the game's
clock runs on in its pause menu). A dispatch whose time is over shows as
Returned, as the dispatch menu will show it, and a line at the bottom says
that the results wait at the Hunter Base. While units are on their way, X
("Return now" at the bottom left) calls them back like the Game tab's
button. The units sent are named in the Game tab only.

### Boss rush

The Extras tab starts a boss rush from the title screen (elsewhere the
button says why it is not possible): the story bosses in story order, back
to back, 18 battles from the first boss of chapter 1 to the last one of the
final chapter (a boss that turns into another in the same fight is one
battle; the two battles against the last enemy are two).

- The party, levels, equipment and items are those of the quick save slot
  or the autosave slot (`boss_rush_party` = `quick` / `auto`). The game has
  no table of the party a boss is meant to be fought with; a saved game
  holds exactly what you built. The rush holds the bosses of the chapters
  the slot's save has cleared (all of them for a cleared game; a save still
  in chapter 1 has none yet), so it never shows a boss the save has not
  reached yet. The list of best times names a boss once you have met it (in
  a boss rush, behind the chosen save, or in the story as far as the
  statistics know); until then it shows the boss's chapter.
- Each boss is fought as in the story: the game's own battle, result screen
  and, after a loss, its own retry. Giving up ends the run.
  `boss_rush_heal=1` (default) refills life and weapon energy between two
  bosses with the game's own recovery, as at a chapter's end.
- A small timer at the top left of the window (below the frame rate while
  `show_fps=1`) shows the boss, its time and the total. The time counts the
  game frames of each battle from its start to the last blow, without
  pauses (the pause key, the settings menu, the game's own pause in
  battle).
- Afterwards the title screen comes back and a results window lists every
  boss with its time and the best time, the total, and Retry / Close. The
  best times per boss and per run length are kept in `save/bossrush.json`,
  only for runs fought entirely with the original enemy life energy and
  damage (`difficulty=normal`, or `custom` with `enemy_hp` and
  `enemy_damage` at 100; EXP and zenny do not matter), without cheats and
  without more time for Action Triggers (`action_trigger_time`).
  A run with easier fights (either value below 100) or with a cheat on
  also counts for no achievement. At another difficulty, or with a cheat
  on, the Extras tab says so and the results window marks the run.
- Nothing of the rush reaches the memory card, the quick save slots or the
  story: the game state from before the rush (the master work area the
  memory card saves) is copied when it starts and put back at the title,
  also after a reset (B + X + Start) during the rush or on its way back.

### New Game+

The original game has no New Game+: after the ending it counts the game as
cleared and offers the "clear data" save, which goes on in the final
chapter (with two more lines at the vending machines). The Extras tab's New
Game+ section starts a new game that keeps what you built in such a cleared
game:

- The source is a memory card save made after the ending (the game's own
  count of cleared games is above 0 and the game reached its ending; a save
  made during a New Game+ cycle counts once that cycle reached its ending).
  The section lists the slots of the memory card; slots that have not
  cleared the game (or not the current cycle) are shown greyed out.
  The card is only read, never changed. "Start New Game+" works on the
  title screen (elsewhere it says why not) and needs no setting.
- Carried over: level, EXP and stats of every character, their weapon, sub
  weapons, open Force Metal slots and equipped Force Metals, the Action
  Trigger levels, the items, Force Metals (with the made ones and the Force
  Metal Energy), weapons and sub weapons, the sub tanks and their energy,
  zenny, the vending machine tokens, the Data library entries of Force
  Metals and weapons, and the count of cleared games.
- What of it comes along is chosen in the window that opens before the New
  Game+ starts (Challenges, below), before anything is copied. Its first
  line "Carry over" goes through Everything (the list above; the default),
  Levels only and Custom with Left/Right; A opens a page with the same
  choice and its groups, each ON or OFF (switching one makes the choice
  Custom):
  - Levels and stats: level, EXP, stats, the Action Trigger levels and the
    Hyper Mode data. The stats are not worked out from the level: the game
    adds every level's gains to them, and items raise them for good (life,
    power, armor, shield, speed, Weapon Energy, the Hyper gauge), so what
    those items gave belongs to this group.
  - Equipment: weapons, sub weapons, Force Metals (also the equipped ones)
    and the open Force Metal slots. Without it everybody starts with the
    weapon, sub weapons, Force Metals and slots of the original game, also
    those who join later. (The game never opens a slot later on, so the
    slots are the same either way.) With it but without the levels, a
    Force Metal too heavy for a character's starting level would hurt that
    character in every battle (Force Metal Hazard), so it waits in the
    stock, the heaviest first until the rest is borne. A weapon too heavy
    for that level only slows: the speed is 0 at worst, never less. The
    same goes for Force Metals carried into a game whose Force Metal
    values differ (Randomizer, below).
  - Items and Sub Tanks (with their energy).
  - Money: zenny, Force Metal Energy and the vending machine tokens.
  - Data library: its entries of weapons and Force Metals. Without it only
    what you own is entered.
  The count of cleared games always comes along. The last choice is
  remembered (`ngplus_carry`: `everything`, `levels`, `custom`;
  `ngplus_custom`: the groups) and shown in the Extras tab; with
  `challenge_select=off` there is no window and the last choice counts.
- Stronger enemies (`ngplus_enemies`, off by default): the window's second
  line "Enemies" sets how strong the enemies of the New Game+ are. While it
  runs the choice can be changed on the field menu's Extras page More
  options ("NG+ enemies") and in the Extras tab, from the next battle on.
  - Original (`off`): as in a first game.
  - By cycle (`cycle`): every New Game+ is harder than the last one. Cycle 2
    brings the weakest enemies to level 40, the level of the last chapter's;
    55, 70 and 85 follow in cycles 3 to 5, and 99 from cycle 6 on. With the
    level limit at 150 (below) 115, 130 and 150 follow in cycles 7, 8 and 9,
    and a regular enemy is raised at most to the fighters' average level.
    Enemies of a higher level are raised less, so later chapters stay harder
    than early ones, and a boss is at least 15 levels above that step. A party
    whose levels stayed behind (Carry over without levels) limits this: up to
    level 20 it meets the enemies of "By party level", so the first chapters
    stay close to the original, and above that they may be half a level
    stronger for each of its levels.
  - By party level (`level`): regular enemies are raised to 5 levels below
    the fighters' average level, bosses to a third above it (15 levels at
    most), about as far as the original chapters keep them from a party that
    comes along in time. So levels still pay off against the regular
    enemies.
  - No enemy is ever lowered. The values grow as those of the game's own
    enemies do from level to level: life energy, power, armor, shield, the
    damage of its attacks and the damage that interrupts it; the speed
    stays. What an enemy has more or less of than others of its level, it
    keeps; only the life energy of a regular one stops at one and a half
    times the usual for its new level. An enemy that another one calls into
    the battle rises with it.
    Three kinds of fight keep the life energy (their attacks still
    grow): the decoys that take a fixed number of hits, the boss form whose
    battle the story ends, and the fight against the self-destruction.
  - EXP and zenny grow by the same factor as the life energy, Force Metal
    Energy, drops and steals stay. A battle of chapter 1 then gives about
    350 EXP instead of 14 in cycle 2 (what chapter 4 gives in the
    original), one of chapter 10 3360 instead of 2330; over all chapters it
    is 2.3 times the EXP of a battle in cycle 2 and 4.5 times in cycle 6
    (zenny 2.7 and 5.4 times).
  - With the level limit at 150 the enemies grow up to that level too, and
    these things change (at 99 nothing does):
    - They give more EXP: as much as the game's own enemies would at such a
      level (slower above level 75), and up to three quarters on top. A
      battle of chapter 5 gives about 2,750 EXP in cycle 2 and 20,000 in
      cycle 6 (616 in the original). Calculated for 30 to 40 random battles
      per chapter and the story bosses, a party that starts cycle 2 at level
      50 gains 5 to 8 levels in it, about 10 in the next and up to 20 in each
      later one: it is near level 99 after cycle 5 or 6 and at 150 after
      cycle 8 or 9, by cycle and by party level alike. A party that starts at
      level 32 gets to 99 in cycle 6 or 7 and to 150 in cycle 9 or 10 by
      cycle, and one or two cycles later by party level.
    - Fewer than three fighters (chapter 1 with one or two characters, the
      option Fighters in battle, the challenge rule Solo battles) meet
      weaker enemies: with two they are raised by two thirds of the levels,
      with one by half. The groups are made for three. They give two thirds
      and half of the EXP, too, which fewer characters share.
    - Above level 99 the life energy of the enemies grows only slowly, or the
      battles would get longer and longer.
  - Battle info, the analyzer and the enemy lexicon show the raised values
    while the New Game+ runs. The Difficulty options (Gameplay) multiply on
    top. A first game, a cleared game and the boss rush have the original
    enemies; challenge badges and achievements count as with them.
- Not carried over: the chapter and place, the story's event flags (also
  the abilities the game keeps as event flags), the party, treasure boxes
  and hidden items, X's room and dispatch, the other Data library entries,
  the records and options. The new game starts exactly as the title's New
  Game does, with X alone; the data is copied once, before the first frame
  of the game.
- Characters who join later bring their carried level, equipment and
  Action Trigger level along (the game would set them up from its starting
  values). Their equipment waits in the stock until they join; one whose
  weapon was sold by then joins with the original starting weapon.
- The game's count of cleared games is the cycle: "New Game+ (cycle 2)"
  shows in the Extras tab while such a game runs, and clearing it makes the
  count 2. Because the count comes along, the vending machines offer the
  extra lines of a cleared game from the start.
- The level limit is 99 as in the original, or 150: **Level limit** on the
  field menu's Extras page More options while a New Game+ runs, and in the
  Extras tab's New Game+ section (`ngplus_level_limit` = `99` / `150`; 99 by
  default). It counts in a running New Game+. After its ending, where the
  strongest optional bosses wait, it stays at 150 if a character is above
  level 99. A first game ends at level 99 as ever, also once it is cleared.
  - Every level above 99 needs 65,535 EXP, as in the original every one from
    level 50 on, and gives about as much as one in the middle of the game:
    power, armor and shield of the character's levels 41 to 60, life energy of
    the levels 51 to 70, speed and the Force Metal erosion borne at the slow
    pace of the levels 80 to 99. So everybody keeps what sets them apart. From
    level 99 to 150 (without equipment) X goes from 5592 life energy, 253
    power, 178 armor and 177 shield to 6883, 327, 237 and 235, Massimo from
    7174, 276, 185 and 149 to 8758, 356, 250 and 196.
  - It is meant to go with stronger enemies ("NG+ enemies", above): they
    then grow up to level 150 as well and give the EXP for it, about 15 to
    20 random battles a level. The original regular enemies stay at level 40
    and less, and with them a level takes about 200 battles.
  - EXP a character has gathered beyond level 99 counts: the next battle
    won gives all the levels it is worth, one after the other; a character
    who joins has them at once.
  - Switched back to 99 nobody loses anything: a character above the limit
    keeps level, EXP and stats and gains no more levels; EXP goes on
    counting.
  - Saves with levels above 99 are not made for versions up to 0.3.0 and
    for the original game. They load there, but the menus show only the
    first two digits, and a won battle can raise such a character far above
    150, with stats that stay in the save.
- Save the new game in another memory card slot if you want to keep the
  cleared game. Quick saves and the autosave keep everything, cycle
  included (it lives in the game's own save data).
- Achievements that were unlocked stay unlocked (story achievements are not
  earned a second time); the statistics go on counting. The boss rush
  counts a New Game+ save as a cleared game (all bosses).

### Randomizer

The Extras tab's Randomizer section shuffles a new game: what the treasure
boxes hold, what the shops sell and for how much, what enemies drop and
which enemy groups the random encounters bring, and on request the values
of the main weapons, the sub weapons and the Force Metals and the equipment
the characters start with. Nothing on the disc changes; the tables are
changed in memory only.

**When it applies.** The options are for the next new game: New Game or
New Game+ from the title (and the debug stage select's start). A game in
progress keeps what it started with, so changing an option never changes
the game being played. A randomized game stays randomized in every save it
makes (memory card slots, quick save, autosave): loading one of those
brings its tables back, loading any other save is the original game, and
the title screen, a boss rush and a new game without the option are always
the original game. The section shows the game in play ("This game:
randomized, flags ..." or "not randomized").

**What changes:**

- Treasure boxes (`randomizer_chests`: `off`, `chapter`, `anywhere`): the
  contents of the treasure boxes are shuffled among the boxes (items,
  weapons, Force Metals, sub weapons, special items, zenny and Force Metal
  Energy); with `chapter` every item stays within one chapter of where it
  was.
- Box colours (`randomizer_chest_colors`; off by default and part of no
  preset, works with both `chapter` and `anywhere`): the boxes of each colour
  are shuffled by themselves, so the colour still tells what kind of thing is
  inside, as in the original game. Blue (218 boxes): items, Figure Tokens,
  zenny and Force Metal Energy. Green (37): weapons, sub weapons and Force
  Metals. Yellow (41): Tank Energy. Pink: Tank Parts (12, all the same, so
  nothing changes there) and key items such as the Hyper Modes, which never
  move.
- Shop inventories (`randomizer_shops`): every shop sells as many things as
  before, drawn from what that kind of shop (items, weapons, sub weapons,
  Force Metals) sells in the game within one chapter of the chapters that
  sold it (the special stock counts as the chapter after 10). Everything
  that was for sale is still sold in some shop, and every item shop that
  sold Cure One or Cure All keeps one.
- Prices (`randomizer_prices`: 0, 10, 25 or 50): every price of items,
  weapons, sub weapons and Force Metals within +- that many percent (from
  100 zenny on rounded to 10). Shops buy and sell at these prices.
- Enemy drops (`randomizer_drops`): the items enemies drop are shuffled
  among the enemies; each keeps its chance.
- Random encounters (`randomizer_encounters`: `off`, `chapter`, `wide`,
  `level`): which enemies you meet where. Whole groups change places: the
  enemies that stand together in the original game stay together, single
  enemies are not mixed. Every group is still met somewhere, and every place
  keeps its chance (a rare group's place stays rare). In the settings menu:
  - "Groups of the same chapter" (`chapter`): a group moves to another place
    of its chapter, where the group that was there had its strongest enemy
    within 3 levels and about as much life energy (a factor of 1.5). About as
    hard as the original, but a chapter only has its own enemies (chapter 1:
    five kinds).
  - "Groups of nearby chapters too" (`wide`): the chapter before and after as
    well, 6 levels and twice the life energy. Some fights are far harder than
    the original, already in chapter 1.
  - "Groups of similar strength" (`level`; part of no preset): groups of
    every chapter, but only where the group that was there was about as
    strong: the strongest enemies within 2 levels (later within a quarter of
    the level), the life energy together within a factor of 2, the power of
    the hardest hitter, the highest armor and the highest shield within 1.5
    and the EXP together within 1.4. In most chapters about twice as many
    kinds of enemies as in the original (chapter 3: 17 instead of 12, chapter
    5: 26 instead of 13, chapter 8: 41 instead of 17; the first two only 7
    instead of 5 and 10 instead of 9, because the game has few groups of
    their strength) and about as hard as the original.

  The encounter rate and the difficulty apply on top as always.
- Weapon stats (`randomizer_weapon_stats`: `off`, `shuffle`, `25`, `50`;
  off by default and part of no preset): the power, armor, shield and speed
  of the 118 main weapons. `shuffle` swaps all four values together among
  the weapons of one character, and a weapon only gets a power between
  half and twice its own; `25` / `50` change every value by itself within
  +- that many percent. The weapons the characters start with keep their
  values, or change by at most 10 %, so nobody starts with a useless or an
  absurd weapon. `shuffle` also leaves two special weapons alone: Vengeful
  Needles (it has no power) and the Red Lotus Saber (its description tells
  only the power, not the armor, shield and weight it would get). Kind,
  element, hits, special effects and price stay. The weapon and status
  pages, the shop's comparison and the weapon descriptions show the changed
  values; the descriptions of Spider's cards never tell their speed, as in
  the original game (the pages count it in). A weapon that weighs more than
  its character's speed makes the speed 0, never less.
- Sub weapon values (`randomizer_sub_weapons`: `off`, `25`, `50`; off by
  default and part of no preset): the numbers of the 43 sub weapons, each
  by itself within +- that many percent: the Weapon Energy cost (1 to 100
  at most, what a character can have; the Generator stays free), the power,
  the hit ratio of the missiles and tomahawks that change it, by how much
  the Rust, Drill, Melt and Slime Missile lower an ability, the Weapon
  Energy the Generator and the Energy Field give, and which part of the
  attacker's life energy the Stamina and Vitality Missiles take. What a
  character starts with changes by at most 10 %. Number of shots, target,
  element, status effects and price stay, and so do three amounts: the
  10 % of Get Zenny +, Get EXP + and Get FME + (written out in the
  description), the 25 % of the absorbers (a level, no number) and the
  Vengeful Counter's strike (told nowhere).
- Force Metal values (`randomizer_force_metals`: `off`, `25`, `50`; off by
  default and part of no preset): the Erosion and the amount of the Force
  Metals, each by itself within +- that many percent. A Force Metal named
  by its amount is named by the new one, in every language and everywhere:
  "Power +5" becomes "Power +6". Each kind stays in order (the smallest
  Power is still the weakest, the largest the strongest), maximum LE comes
  in tens, and no Erosion falls to 0. The ones a character starts with
  change by at most 10 % and never erode more, so nobody starts in a Force
  Metal Hazard. Small numbers have little room, because only whole numbers
  within the percentage count (for the sub weapons too): +1 stays +1, and at
  +-25 % +3 stays +3. Unchanged: what is a yes or no or a level (elements,
  status protection: only their Erosion varies), Minus Metal 10 and 20
  (their German description leaves the number out), the SFM fragments, and
  amounts written out in a description (Auto Sub Tank, ZERO Shift, Massimo
  Plus). The recipes keep
  their ingredients, level and Force Metal Energy: the generator makes the
  same Force Metals, with this game's names and values. Force Metals
  carried into a game with other values (New Game+), or into a boss rush,
  count with that game's values: the maximum LE follows, and what a
  character can no longer bear waits in the stock (in a boss rush only for
  the rush).

  Neither of the two can be shuffled: sub weapons differ in what they do
  and in which numbers they have at all, and Force Metals are what their
  number says, so a shuffle would only swap names, against the prices and
  recipes. The menus, comparisons, descriptions, shops, the generator and
  the battle's buttons all show the changed values.
- Starting equipment (`randomizer_start_equipment`: `off`, `similar`,
  `any`; off by default and part of no preset): the main weapon, the sub
  weapons and the Force Metals X has at the new game and everybody else
  brings when they join (Zero's return in the later chapters has a set of
  its own, as in the original). Only what the character can equip, and
  always something else than in the original. In the settings menu:
  - "Similar strength" (`similar`): one of the character's cheapest four
    weapons in the shops, as a rule from the first shops after the join
    (against the enemies of that chapter about 0.7 to 2 times the damage of
    the original one; more for Cinnamon, whose own does next to nothing at
    level 1), sub weapons within 1000 zenny of the original ones and Force
    Metals of about the same Erosion. As many as originally: X, Zero,
    Cinnamon and Axl start without Force Metals.
  - "Anything they can equip" (`any`): every weapon the character has in
    the game, two sub weapons and none to all of the Force Metal slots
    filled. The start can be far easier or harder than the original.

  Nobody starts in a Force Metal Hazard, with a weapon without power
  (Vengeful Needles) or with an SFM fragment. The original starting weapons
  and three original Force Metals (Bluff, Massimo Plus, Fat Slicer) are
  found nowhere else in the game: they are put into the stock when the
  character joins, so the Data library can still be completed. The Force
  Metals can be changed as soon as the field menu has its Force Metal
  entry, after chapter 1. With `randomizer_weapon_stats`,
  `randomizer_sub_weapons` and `randomizer_force_metals`, what changes by
  at most 10 % is the new starting equipment (and what is put into the
  stock with it). With the challenge No Force Metals the drawn Force Metals
  wait in the stock as well, and so do those too heavy for the chosen
  fighter of Solo battles, who starts at a lower level than the story brings
  them at. In a New Game+ the equipment carried over
  stays; the option counts for whoever starts without any (Equipment not
  carried over, a character the old game did not have yet).
- Enemy weaknesses (`randomizer_weaknesses`: `off`, `elements`, `similar`;
  off by default and part of no preset): how much damage the enemies take
  from fire, water and thunder, from 200 % down to 25 %, or absorbed. In
  the original game 39 of the 115 enemies take something else than 100 %.
  In the settings menu:
  - "Other elements" (`elements`): each of these enemies keeps its three
    values, but at least two of them change places: one that was weak to
    thunder may now be weak to fire or water. Nobody gets stronger or weaker
    as a whole.
  - "Swapped between enemies" (`similar`): enemies of similar level
    swap their values as well (within 10 levels, from level 30 on a third of
    the level; bosses with bosses), so about 16 enemies that had no weakness
    have one and as many others lose theirs.

  Every form of an enemy and its rematch have the same values; only Botos
  can have others in some of his fights, as in the original game. Seven
  enemies keep theirs, because what they do is about one element: Duckbill
  Mole, Super Tripuffer, Gulpfast, Mega Mantor, Fire Glob, Plasma Glob and
  Liquid Glob. Incentas and Twotails, who change their elements during the
  fight, still do, but what each form is weak to and absorbs has changed
  places: Incentas in flames may well be weak to fire. The colour of an
  enemy or the element of its attacks is no hint any more, the Analyzer is.
  Attacks without an element (every character's first weapon is one) work
  as always, so no enemy becomes unbeatable for anyone. Status effects, the
  enemies' own attacks and everything else about them stay. The Analyzer,
  the enemy information in battles and both enemy lexicons show the values
  of the game in play, also for enemies you know from another game.

**What never changes:** key items (cards, keys, armour parts, the radar),
the GBA radar's hidden treasures, the figure and file collectibles, the
boxes story scripts place, items the story hands over, the bosses' drops,
the items that can be stolen, the boss and event battles, the enemies'
strength, EXP and zenny (those are the Difficulty options of the
Gameplay tab) and the story. (A few scripted fights in chapters 3, 4, 5, 7
and 9 roll their enemies from the area's random encounters, as the game
does for any random battle: with `randomizer_encounters` they get the
shuffled groups too.)

**The options:**

- Next new game, Randomize (`randomizer=1`; default 0, the original game).
- Preset: Light (treasure boxes within their chapter only), Standard (boxes
  within their chapter, shops, prices +-10 %, enemy drops, encounter groups
  of the same chapter) or Chaos (boxes from anywhere, shops, prices
  +-50 %, enemy drops, encounter groups of nearby chapters too); changing an
  option shows Custom. No preset keeps the box colours, uses the encounter
  groups of similar strength, changes the values of weapons, sub weapons or
  Force Metals, the starting equipment or the enemies' weaknesses.
- Seed (`randomizer_seed`): a number or any text; empty picks a new seed
  for every new game. The same seed and options give the same game.

**Sharing a seed.** Flags is the seed and the options as one code, such as
`MMXCMR1-0000D-W000C-1SK` (Standard, seed 12345). Copy puts it on the
clipboard; whoever gets it presses Paste (or types it into the field and
presses Use) and starts a new game: the same seed and options give the
same boxes, shops, prices, drops, encounter groups, values, starting
equipment and weaknesses. The codes of versions 0.1.0 to 0.4.0 still give
exactly the same game; a code with weapon stats is refused by 0.1.0, one with
sub weapon or Force Metal values also by 0.2.0, one with the box colours, the
encounter groups of similar strength or the starting equipment also by
0.3.0, one with the enemy weaknesses also by 0.4.0, as one of a newer version (a save of such a game loads there with the
original tables: everybody keeps what they have, and who joins later brings
the original equipment; a save made there is no longer randomized, in later
versions either). Letters may be lower case, spaces may stand for the
dashes, and O, I and L are read as 0, 1 and 1 (also in the first characters);
a mistyped code is refused.
"Copy its flags" under "This game" copies the randomizer's code of the game
in play.

**Sharing a run.** A run code holds everything a playthrough was started with:
the randomizer with its seed and options, or none; the rules of the
Challenges window and the fighter of Solo battles; New Game, or New Game+
with its choice for the enemies; the difficulty (enemy life energy, enemy
damage, EXP and zenny in percent) and the encounter rate. So
`MMXCMRUN1-080M0-GCCG` is a New Game on Normal with Zero in Solo battles and
Ironman, without the randomizer. Each game that is randomized or began with a
rule has one:

- The section shows it at the top ("This run") with what it holds in words;
  "Copy its run code" puts it on the clipboard. In the game it stands on the
  Extras pages Challenges and Randomizer, and in the spoiler log. A long code
  is written small on those pages, where 5 and S or 8 and B look much alike:
  rather copy it here.
- It tells how the run began. A rule switched off, Ironman lost or another
  difficulty later do not change it, and every save of the run keeps it.
- Whoever gets it enters it where a randomizer code goes: Paste, or type it
  into "Flags or run code" and press Use, or `run_code=` in `settings.ini`. The
  program tells the two kinds apart by itself (MMXCMRUN1, MMXCMR1).
- Nothing changes at that moment. The next New Game (or New Game+) opens the
  Challenges window with the rules, the fighter and the enemies of the code
  chosen, the randomizer it brings above Start, and the difficulty and the
  encounters it asks for under the title. That line is orange when they are
  not yours: Start then sets them, as if you had done it in the settings menu,
  so they count for your other saves too and stay until you change them. The
  same goes for the enemies of a New Game+: if the code's choice is not yours,
  the line "Enemies" is orange, and Start makes it your setting for every
  New Game+ save.
- Change anything in the window and the run gets a code of its own; the window
  says so. X there or "Remove the code" in the section takes the code out
  again. Until then it stays chosen for further new games. While one is
  chosen, the randomizer's options in the section are grey: the code says what
  is randomized. They come back unchanged without it.
- A code that does not fit is never used in part. The window says why: it is
  mistyped, from a newer version, for a New Game+ or for a New Game. New Game
  then starts with what you choose there.
- What stays each player's own: what a New Game+ carries over, its level limit
  and every other setting. The levels, the equipment and the cycle of a New
  Game+ come from each player's own cleared game, so stronger enemies (by
  cycle or by party level) are not equally strong for everyone with the same
  code.

A run code has 9 to 29 characters after `MMXCMRUN1` (9 for rules alone, 20
with the randomizer, more with percents of your own); case, spaces and
dashes do not matter, O, I and L are read as 0, 1 and 1 (the game's font shows
the 1 as a bare stroke: `MMXCMRUNI` is taken as well). There is a U where a
randomizer code has a Q, which looks like a 0 in the game's font (a Q is read
as U). The last three characters are a check: up to three wrong characters
are always found, two swapped ones as well, and any other mistake but for 1
in about 32,000.

`save\runs\saves.txt` keeps the code of each save (keep it with the saves).
Versions up to 0.4.0 know no run codes: they refuse one ("made by another
version of the randomizer"), do not touch that file and play the run's saves
as described for the randomizer and the challenge rules. A save made there, or
before this version, gets its code from what those saves do tell: the
randomizer, the rules and the fighter. The difficulty and the enemies of a New
Game+ are not known then; the code leaves them out ("difficulty and encounter
rate not in the code"), and whoever uses it keeps their own.

**Spoiler log.** When a randomized game starts, its spoiler log is written
to `save\randomizer\<flags>.txt` (such as `MMXCMR1-0000D-W000C-1SK.txt`,
so the same seed with other options has a log of its own): every box,
shop (with its prices), enemy drop, encounter group, changed weapon, sub
weapon and Force Metal, each character's starting equipment and the enemies'
weaknesses, with what was there in the original game (the log names a Force Metal as this game
does, "Power +5 -> Power +6"). The run's code and what the run started with
stand at its top.
"Show spoiler log" shows the one of the game in play in the section; loading a randomized save writes its log again
when the file is missing or names another run (two runs with the same randomizer code
but other rules share the file). `save\randomizer\saves.txt` remembers which
saves belong to a randomized game: a line per place (quick save,
autosave, each memory card slot) with the contents of the save there and
its flags. Saving to a place again replaces its line, and a save of the
original game there removes it; without the file those saves load as the
original game.

**With the other extras:**

- Achievements and statistics count as in any game: the randomizer is no
  cheat, and no achievement loses its point (the GBA radar's treasures,
  the bosses, the Force Metal Generator and the battle counts are not
  shuffled; obtaining 25 or 50 Force Metals and earning or spending
  100,000 zenny still take as much play, only on other ways). Cheats lock
  achievements as always.
- The enemy lexicon shows the drops of the game in play: a drop the
  randomizer changed is marked "(randomized)" (its tooltip names the
  original one); without a randomized game it shows the original drops.
  The same goes for the elements with other enemy weaknesses.
- A boss rush always fights with the original tables, also from a
  randomized save; the save is randomized again when it is loaded after the
  rush.
- Discord Rich Presence adds "Randomizer" after the chapter while a
  randomized game is played.
- The field menu's Extras entry gets a page Randomizer while a randomized
  game is played: the run's code, seed and options and the treasure boxes opened,
  and on request ("Show spoilers?") what the boxes already opened held,
  never more.

### Challenge runs

After the title's New Game (and a New Game+ started from the Extras tab)
a window "Challenges" in the game's font and language (English, French,
German) offers rules for the new playthrough, all OFF: Up/Down choose, A
or Left/Right switch a rule (once per press; on Solo battles Left/Right
also choose who fights), A on Start or START begins
the game with the rules chosen, B goes back to the title's menu. Under the
title the window says that rules can later only be switched off; the line
below Start says what the cursor's rule blocks, the last one the buttons.
The line above Start says what the randomizer does with this new game:
"Randomizer: Off", or the preset (or Custom) with the code, or "new seed"
while none is set (its options are in the settings menu, Extras). Before a
New Game+ the first two lines are "Carry over" and "Enemies" (New Game+,
above).
With a run code chosen (Sharing a run, above) the window opens with its rules,
its fighter and, before a New Game+, its enemies, and the cursor on Start; the
two lines under the title are the code and the difficulty it brings, and X
removes the code. It then opens with `challenge_select=off` too.
While the window is open, New Game+, a boss rush and a quick load wait
until it is closed. `challenge_select=off` (Hints and
markers, Challenges) skips the window: New Game starts at once, as in the
original.

| Rule | What is blocked, and how |
| --- | --- |
| No items in battle | the battle menu's Item is grey (A gives the buzzer); the Z button's Item shortcut gives the buzzer |
| No Sub Tanks | the battle menu's Sub Tank is grey, the Z shortcut and the field menu's Sub Tank page give the buzzer (as with too little energy) |
| No Hyper Mode | the battle menu's Hyper Mode is grey and the Z shortcut gives the buzzer; Cooldown of a Hyper Mode already on stays |
| No running | the battle menu's Run is grey; the Z shortcut shows the game's own "Cannot run from this battle", as a boss battle does |
| No shop purchases | a shop's Buy and the weapon trade-in give the buzzer on an article (as without the zenny); selling works |
| No Force Metals | the Force Metal page gives the buzzer instead of putting one on (taking one off works); equipment sets leave Force Metals off; a character who joins, and the party of a New Game+, start with their Force Metals in the stock |
| Solo battles | only the first of the party fights, as with `battle_fighters=1`: the field menu's Formation chooses who. The others stay in the party and get no EXP. The three story battles with a lineup of their own keep it. Or one of the seven characters, chosen here, fights the whole game (below) |
| No random battles | no random battle starts while walking, as with `encounter_rate=0`; every battle of the story still does |
| Ironman | the first lost battle ends the rule for this run: Retry is grey and gives the buzzer (below) |
| No EXP | battles give no EXP: everybody keeps the level they start or join with |

Solo battles and No random battles fix a setting instead of blocking an action: the
setting itself is not changed, its rows (More options, and the settings
menu's Gameplay for the encounters) show the value in force and cannot be
changed meanwhile. Switched off during the run, the setting counts again,
for the fighters from the next battle on, for the encounters at once.

**Solo battles with a chosen fighter.** In the Challenges window Left/Right
on Solo battles go from OFF to "First in party" (the rule as above, also
what A switches on) and on through X, Zero, Spider, Massimo, Marino,
Cinnamon and Axl. The character chosen there is in the party from the first
minute of the new game and fights every battle of the playthrough alone:

- They begin with their own starting weapon, sub weapons and Force Metals,
  at the first level at which their normal attack does as much to the first
  enemies as that of Mega Man X at level 1: level 1 for X, Massimo and Axl, 2
  for Spider and Marino, 4 for Cinnamon and 5 for Zero, who joins with that
  level in the story as well. In a New Game+ the levels and the equipment
  that come along count instead. The field menu shows them like every other
  member of the party.
- Only battles change. In the field and in the cut scenes the original
  characters walk and talk as always, and the story's messages stay ("Spider
  left the party" may come up while he is your fighter: he stays).
- When the story brings the character, they simply go on with the level and
  the equipment they have; when it takes them away (Zero, Massimo, Spider),
  they stay. What Zero brings along when he returns in chapter 5 goes into
  the stock. The formation and the setting Fighters make no difference.
- In the three story battles with a lineup of their own Zero or Spider, whom
  the story puts there, fights beside your character, who takes the place of
  Mega Man X.
- The fighter gets all the EXP, the rest of the party none.
- Weapon shops have something for the character from the first one, in
  chapter 2, on. In the original they sell weapons for a character only once
  the story has brought them (Spider from chapter 3, Massimo 4, Marino and
  Cinnamon 5, Zero and Axl 6) and nothing new for Spider after chapter 6. In
  this run some of those weapons are on sale earlier, for about what Mega
  Man X's cost there; the chapter they come from may then have nothing new for
  the character. In chapters 6 to 10 Spider finds the Ace of Clubs, the Ace
  of Spades, the Ace of Hearts, the Ace of Diamonds and the Joker, which no
  shop sells in the original, one new card per chapter and about as powerful
  as Mega Man X's weapons of that chapter (power 33, 50, 60, 75 and 90). What
  the suits do stays: the Ace of Clubs has the lowest power, but it is often
  critical and hits twice at 75 % Weapon Energy or more, so against a single
  enemy it stays the strongest while that much energy is left. As in the
  original the Aces can turn up earlier: the Ace of Clubs is dropped in
  chapters 5 to 7, chapter 6 has two of the others in boxes and one to steal.
  The rest of the stock stays (only chapter 10's list is full: there the
  Joker takes the place of one weapon that neither Spider nor Mega Man X can
  use). The changed powers and prices belong to this run, also for a weapon
  out of a box or from an enemy, and every page shows them; other games are
  not touched. With the randomizer the additions come on top of the shuffled
  shops, and power and price change in proportion to the randomized values.
- Clearing the game earns the badge of Solo battles, whoever fights, and
  beside it one for the character: seven in all. The Extras page
  Challenges shows the fighter's name. Switched off there, the fighters are
  the setting's again and the shops hold the original stock (the weapons
  keep this run's power and price), and the character stays as an ordinary
  member of the party, whom the story may take out later as in the original.

**Ironman.** The first battle lost ends the rule: the party's defeat, in a
random battle or in one of the story. Retry is grey then, A on it gives the
buzzer, and two lines at the top say that Ironman is lost and that your saves
go on without this rule. Load and Game Over work as always. Nothing happens
to the saves: every save of this run loads as before and keeps its other
rules, but Ironman is off in all of them (the Extras page says Lost), so
loading an older one does not bring the rule or its badge back. The one
story battle that goes on with the story after a defeat (Scarface in chapter
9) does not count. Loading a save or running away is no lost battle.

**No EXP.** The results screen shows the game's own line for a battle without
EXP ("Unable to obtain EXP"). Characters still join with the level the story
gives them, and a New Game+ keeps the levels that come along. In a first
playthrough that leaves Mega Man X at level 1, so the rule is only for
experts: strong equipment has to do what levels normally do. No boss of the
story is out of reach by its armour or shield alone, but we worked that out
from the game's numbers and have not played it to the end. Together with
Solo battles it can become impossible: at their first level a normal attack
of Spider or Cinnamon, for example, does no damage to Redips, a boss of the
last chapter, with any main weapon a shop sells, unless it is a critical hit.

While the cursor of the battle menu is on an entry a rule greys, the band
at the top says "Not allowed in this challenge run." (an entry the game
greys itself keeps the game's own line, such as "Cannot run from this
battle" in a boss battle). Every rule blocks the
action the way the game blocks things, never with a penalty afterwards, and
no story battle needs a blocked action (the
story's battles cannot be run from anyway, nothing scripted uses an item
or Hyper Mode for you, key items are never sold), none needs more than one
fighter, and nothing in the story waits for a random battle or for what one
leaves behind. Auto battle (the Extras
page Auto battle) presses only A, the D-pad, X / Y and B, never one of the
entries a rule blocks, so it plays a challenge run by its rules as well.

The rules belong to the playthrough: its memory card saves, the quick save,
the autosave and the save slots of the Extras page carry them
(`save/challenges/saves.txt` records them per save place, by the save's
bytes, as the randomizer's and the equipment sets' records; a deleted save
slot loses its record; keep the file with the saves). Loading any other save, the title
and a boss rush have no rules (a boss rush started from a challenge run's
save fights without them; the save keeps its record). Records and badges of
0.1.0 and 0.2.0 load as they are; those versions do not know the two rules
Solo battles and No random battles, so a run loaded and saved there goes on
without them. 0.3.0 knows Solo battles, but not a chosen fighter: there the
first of the party fights and the character stays in the party. As soon as
0.3.0 saves a challenge run, the choice is lost in every save of that folder.
0.4.0 and older do not know Ironman and No EXP: a run loaded there goes on
without the two, and once such a version saves a challenge run they are gone
from every save of that folder. It also drops the badges and achievements it
does not know when it next writes `badges.json` or `achievements.json`, so
play an older version in a folder of its own. The field menu's Extras page Challenges
lists them; a rule can be switched off there for the rest of the run
(shown as Switched off from then on), but never switched on, neither a new
one nor one switched off.

Badges: clearing the game (the final chapter's clear after the ending and
the staff roll) earns a badge for each rule still on (so on from the first
minute: a rule can only be switched off), and one more, "Three or more
rules at once", when three or more were on; Solo battles with a chosen
character earns that character's badge as well. A run earns none if a cheat
was on or used, or the settings were easier than Normal, at any time of
it, also before a save that was loaded (the save's record keeps the mark).
Easier than Normal: enemy life energy or damage below 100 % (as for the
boss achievements), EXP or zenny above 100 % (Easy, or Custom), or random
encounters below 100 % (`encounter_rate`, Off included; 100 % and more never
count against a run). While the rule No random battles is on
`encounter_rate` does not matter and never counts against the run: with
fewer battles, so less EXP, the run is harder, and it earns that rule's
badge and those of its other rules. When that rule is switched off with
`encounter_rate` below 100 %, the page asks to raise it: set to 100 % or
more before the menu closes, the run goes on without a mark. In the same way
an EXP setting above 100 % does not count while No EXP is on; when that rule
is switched off, the page asks to set EXP to 100 % (Difficulty on Normal, or
the value itself in the F1 menu) before the menu closes, else the run is
marked. The walking speed, battle speed, text speed,
fast-forward, auto battle, the number of fighters, Spider staying and
calling the dispatches back never do. A New Game+ from a save made in
a game with a cheat (the achievements' `save/cheat_saves.txt`) carries
what the cheat gave, so it is marked from its start as well. Badges
are kept for good, with the date, in `save/challenges/badges.json`, and
shown on the Extras page Challenges (a file that cannot be read is kept as
`badges.json.bad` and the badges start over). Discord Rich Presence adds
"Challenge (N rules)" to the end of its second line while a challenge run
with rules on is played (which rules it does not say).

### Cheats

The Cheats tab (F1) offers the port's own cheats. Each one uses the game's
own functions or values the game itself can produce (its limits stay), so
none of the cheats in the groups Battle to Items & money touches the story's
progress (event flags), the location or the party list; the original debug
inputs can (see below). Groups:

- Battle: **Invincible party** (`cheat_invincible`: party members take no
  damage, the numbers show 0, and are immune to instant death; healing
  still works); **Damage to enemies** (`cheat_damage`: 1x, 2x, 4x or 10x
  the party's damage, at most 99,999 a hit, or **One-hit kills**: every
  hit that deals damage defeats the enemy, the number shown is the real
  one); **Infinite Weapon Energy** (`cheat_infinite_we`: always 100 %, so
  Action Triggers and sub weapons are always ready at full power);
  **Unlimited Hyper Mode** (`cheat_unlimited_hyper`: it can always be used
  and does not run out; the gauge is full after a battle); **Immune to
  status effects** (`cheat_status_immune`: virus, bind, freeze, berserk,
  blind, instant death, drains and stat-down effects; one already on stays
  until it ends); **Escape always works** (`cheat_always_escape`: where the
  game allows escaping); **No Force Metal overload** (`cheat_no_fm_overload`:
  no penalty at the start of a battle for too much Force Metal load).
- Rewards: **Battle rewards** (`cheat_rewards`: EXP, zenny and Force Metal
  Energy of a battle 1x, 2x, 5x or 10x, within the game's limits; on top of
  the difficulty's EXP and zenny); **Enemies always drop**
  (`cheat_always_drop`: every item an enemy can drop, rare ones too, while
  there is room for it); **Stealing always works** (`cheat_always_steal`:
  an item the enemy still holds is always taken).
- Party: **Full heal** (life energy, Hyper Mode and sub tanks, as a bed);
  **Party level** +1, +10 or to the limit (level 99, or the level limit
  of a New Game+, where EXP gathered beyond level 99 counts and +1 can give
  more than one level; as winning the EXP would: the game's own level-up
  raises the stats, refills life energy and Hyper Mode; members who have
  not joined yet stay as they are); **Max sub tanks** (10, full); **Sub
  tanks always full** (`cheat_sub_tanks_full`).
- Items & money: **Max zenny** and **Max Force Metal Energy** (9,999,999,
  the game's limit); **All items**, **All Force Metals** and **All sub
  weapons** (up to 9 each, as the game's own debug menu gives them); **All
  weapons** (one of each weapon you do not have yet). Key items are never
  added or taken.
- Original debug inputs: **Controller 2 debug** (`debug_controller2`, off
  by default). The game still holds its developers' test inputs for a
  second controller, but the released game never reads that controller, so
  they cannot be reached on a console. On: controller 2 reaches them (in
  battles L held makes every hit take 75 % of the target's life energy, B
  held makes every hit critical; in the field R starts a battle and A lets
  Mega Man X walk through walls; Start opens debug pages). They can break a
  save: for testing only.

Story and boss battles still play as the story wants with the battle
cheats: they cannot be escaped, and a boss the story keeps alive (at 1
life energy) still ends its fight the scripted way with one-hit kills. The
battle cheats change only that battle's numbers; after it the game keeps
life energy and the Hyper gauge as usual (with Unlimited Hyper Mode a full
one) and what the rewards brought.

Switches are kept in `settings.ini` like other settings; the buttons (one-shot cheats) run once. Buttons only work while
Mega Man X walks freely in the field (not in battles, events, menus or
transitions: the tab says why when they are greyed out), and those that
change your game ask first. All off, Reset tab and Reset all switch every
cheat off; what a button did stays. A button that finds nothing to change
(the party is healed already...) does not count as a cheat used.

While any cheat is on, and in a game where one was on or used until you
load a save made without a cheat or start a new game with every cheat off,
nothing unlocks and the statistics behind the achievements (battles,
enemies, bosses, levels, zenny, chapters, party, treasures, Force Metals,
game overs, Action Triggers...) do not count; play time and distance do.
A challenge run in which a cheat was on or used earns no badges (the tab's
warning and the buttons' confirmation say so).
A save made after a cheat keeps what it changed (levels, items, zenny...):
keep a copy of `save/`, or save to another slot first. Such a save also
keeps the mark (memory card slots, quick save and autosave alike; the port
notes them in `save/cheat_saves.txt`): loading it, a boss rush with its
party or a New Game+ from it counts as a game with a cheat. Saving over the
slot from a game without a cheat removes the mark. A boss rush during which
a cheat was on keeps no best times and counts for no achievement; the
Extras and Cheats tabs say so.

Already in the settings and not cheats: the walking speed (Gameplay; a
cheat in v0.1.0), Gameplay, Difficulty (no random battles, the enemies'
strength, EXP and zenny), battle speed, text speed and fast-forward, and the
dispatches' return (Game; a cheat in v0.1.0). Saves already marked by one of
the two in v0.1.0 keep their mark.

Earlier versions ran Action Replay and Gecko code files from a folder
`cheats/` beside the executable. That folder and its `enabled.ini` are not
read any more (you can delete them); the Action Replay engine stays as a
developer tool (`--ar`).

Automated runs (`--frames`, `--input`, `--turbo`, ...) never use the
remembered cheats, so tests stay the same; `--cheat` switches some on for
such a run.

### Game Boy Advance treasure radar

On the GameCube the game can send a small program over the link cable to a
Game Boy Advance without a Game Pak on controller socket 2, 3 or 4; the GBA
then works as a treasure radar. From chapter 4 on the field menu has the
entry Treasure Radar; once it found and started the GBA, hidden item boxes
(72 in the game, each holding a Treasure Token) appear in the areas, with a
sparkle when Mega Man X comes near and a check mark to open them, and the
GBA shows them around X's arrow (pointing where the camera looks) and beeps,
faster and louder the closer one is. Without a GBA the menu entry says it
cannot activate, and the boxes stay hidden.

The port rebuilds the GBA side natively: `gba_radar` switches a virtual GBA
on socket `gba_port` (2 by default) on, and the game's own link code finds
it, sends it the radar program and talks to it as on a console. The radar's
pictures and sounds are decoded at run time from the program the game sends
(`files/data/bin/gbaradar.bin` of your game data; nothing of it is part of
the port). The game has to start it from the field menu as on the console
(searching the sockets, "Sending Treasure Radar data…", about 4 seconds,
then "Activated"); when the game stops talking to it (the title screen, a
load) the GBA falls back to waiting and the radar has to be started again
from the menu. The GBA's buttons: R zooms in, L zooms out (three levels, with
a click), A makes the picture brighter, B darker (three levels).

`settings.ini` keys (Gameplay tab, Game Boy Advance radar; keys and the
controller layer in the Controls tab):

- `gba_radar`: `off` (default: no GBA connected, the game as before),
  `overlay` (a picture in a corner of the game picture) or `window` (a second
  window, resizable, the GBA screen at a whole multiple of its 240×160
  pixels; closing it puts the radar into the corner, switching to
  `overlay`; in exclusive fullscreen the corner picture stands in for it).
- `gba_port`: the socket of the GBA, 2, 3 or 4 (the game searches them in
  this order, about 1.7 s each; a controller of player 2 to 4 in that socket
  is not seen by the game while the GBA is there).
- `gba_overlay_corner` (`top_left`, `top_right` (default), `bottom_left`,
  `bottom_right`; in the field a corner picture that would cover the
  minimap moves up above it (else beside it), in any aspect ratio, HUD
  mode, size and anchor, and goes back to its corner where the minimap is
  not shown; in battles every corner covers part of the battle display; in widescreen
  the same with `widescreen_hud=edges` (and with `16:9` in 16:9), with
  `center`, or `16:9` in 21:9 and 32:9, the wide corners are mostly beside
  the HUD),
  `gba_overlay_scale` (0: automatic, the largest whole multiple up to a
  quarter of the picture height, at least 1x; 1 to 4; every size is at most
  half the picture's width and height, so 3x needs a 1440×960 picture and 4x
  a 1920×1280 one, and the menu shows the size in use), `gba_overlay_opacity`
  (20 to 100 percent, default 90), `gba_overlay_anchor` (`picture`: the corner
  of the game picture in any aspect ratio and scaling, or `window`: the
  window's corner, for example in the bar beside a 4:3 picture in a wide
  window, where the automatic size fits the radar into the bar, scaled down
  to as little as half size; a narrower bar or a fixed size larger than the
  bar reaches into the game picture), `gba_overlay_field_only` (1: hidden in
  battles, menus, conversations and cut scenes, where the radar
  shows no items, and while the field menu sends the program, whose progress
  the menu shows itself). The corner picture is drawn into the window only
  (under the settings menu), never into the game picture or its screenshots.
- `gba_window_on_top`, `gba_window_x`, `gba_window_y`, `gba_window_width`,
  `gba_window_height` (saved when the window was moved or resized).
- `gba_sound` (the beep and the zoom click), `gba_volume` (percent; the
  master volume applies as well).
- `gba_key_a`, `gba_key_b`, `gba_key_l`, `gba_key_r`: keys for the GBA's
  buttons (numpad 3, 1, 7, 9). `pad_gba_layer` is a controller button to
  hold for them (`back` by default; Back then opens the settings menu only
  when it is released alone, without another button, trigger or stick
  pushed meanwhile), `pad_gba_a`, `pad_gba_b`,
  `pad_gba_l`, `pad_gba_r` the inputs that press the GBA's buttons while it
  is held (south, east, the shoulders and triggers); the game does not see
  them until they are released. `pad_gc_gba_*` are the same for GameCube
  controllers, whose layer is empty by default (they have no free button).

### Discord Rich Presence

While the Discord desktop app runs on the same PC, the game shows on the
player's Discord profile as "Playing Mega Man X Command Mission" with what
happens in it and the time since the game started. It talks to Discord
directly over Discord's local pipe (`\\.\pipe\discord-ipc-0` … `9`, no
Discord library, no network access of its own), connects when Discord starts
later and again after Discord was restarted (it tries again 2 s after a
failed try, then twice as long each time up to once a minute), and sends a new text only when
it changed, at most every 5 seconds. Examples (details, then state; the large
image is the application's `logo` with the chapter as its hover text, for
example "Chapter 1: Infiltrate Giga City!"):

| Where | Details | State |
| --- | --- | --- |
| Logos, title | Starting the game / Title screen | |
| Opening movie | Watching the opening movie | |
| Field | Lagrano Ruins - Entrance Hall | Chapter 1 · Lv. 12 · X, Zero, Axl |
| Field, challenge run | Central Tower - Shaft 999F | Chapter 2 · Lv. 5 · X · Challenge (4 rules) |
| Field menu, map, shop, save | Central Tower - Command Room | In the menu · Chapter 5 (Looking at the map, Shopping, Saving the game) |
| Battle | In battle - Lagrano Ruins | Chapter 1 · Lv. 12 · X, Zero, Axl |
| Boss battle | Boss battle vs. Silver Horn | Chapter 3 · Lv. 20 · X, Zero, Massimo |
| Cutscene | Watching a cutscene | Chapter 1 · Lagrano Ruins |
| Chapter title / clear | Chapter 3: The Paper Hero / Chapter 3 cleared | Lv. 20 · X, Zero, Massimo |
| Other | On the world map, Watching the ending, Watching the credits, Game over | |

The area and stage names are the ones of the game's own area banner, the
boss is the event battle's boss, the party is the active battle party (the
first three) after the leader's level. Loads and transitions shorter than
about a second keep the previous text. `settings.ini` keys (Gameplay tab,
Discord):

- `discord_presence` (1, default): 0 switches it off; the menu connects and
  disconnects at once and shows the status (Connected, Discord not running,
  Off).
- `discord_names` (`english`, default, or `game`): the area, stage and boss
  names and the chapter titles in English or in the language the game runs
  in. The other words are always English.

The presence is visible on the Discord profile while Discord's activity
sharing is on (Discord: User Settings, Activity Privacy, "Share my
activity"); `discord_presence=0` hides it. Automated runs (`--frames`,
`--hidden`, `--input`, `--turbo`, ...) never connect, so tests do not change
anybody's Discord profile; `--discord-test --discord-pipe NAME` runs the
client against a test server instead (Command line).

The Discord application (ID `1575242104056184992`, named "Mega Man X Command
Mission" in the Developer Portal) has one art asset, `logo`. Rich Presence
over the local pipe needs no OAuth, redirect URL or approval.

### Controls

| GameCube | Keyboard | Gamepad | GameCube controller |
| --- | --- | --- | --- |
| Control stick | WASD / arrow keys | Left stick | Control stick |
| C stick | T F G H | Right stick | C stick |
| A | Enter / Space / K | South (A / Cross / Nintendo B) | A |
| B | Backspace / L | East (B / Circle / Nintendo A) | B |
| X | J | West (X / Square / Nintendo Y) | X |
| Y | I | North (Y / Triangle / Nintendo X) | Y |
| Start | Escape | Start | Start |
| L / R | Q / E | Left / right trigger | L / R (analog, click = digital) |
| Z | Z | Right shoulder | Z |
| D-pad | Numpad 8/2/4/6 | D-pad | D-pad |
| GBA radar A / B / L / R | Numpad 3/1/7/9 | Back held + south / east / left shoulder or trigger / right shoulder or trigger | (keyboard) |

F1 (or the controller's Back button, or Z + Start held on a GameCube
controller) opens the settings menu, F11 or Alt+Enter toggles fullscreen,
F12 saves a screenshot into `screenshots/`, holding Tab fast-forwards, Pause
pauses, F5 quick saves, F9 quick loads and F10 starts photo mode (both stick
clicks on a controller). These are the defaults; everything but F1, Back, the GameCube
chord and Alt+Enter can be rebound in F1 → Controls (Nintendo controllers:
`nintendo_buttons=label` for A on the right).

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
| `--input FILE` | play a recorded input script (`FRAME BUTTON DURATION` per line; `GBA_A`, `GBA_B`, `GBA_L`, `GBA_R` press the GBA radar's buttons; `P2_` before a button name (`P2_A`, `P2_R`...) presses it on controller 2, which then counts as connected: the game reads it only with `debug_controller2=on`; `STICK:x,y` and `CSTICK:x,y` tilt the control stick and the C stick, -100..100 each, y up positive) |
| `--shot-every N`, `--shot-from N`, `--screenshot FILE` | write screenshots (to `shots/`; `--shot-from` skips the frames before N) |
| `--dump-audio FILE.wav` | record the mixed sound output |
| `--list-music` | print the song ids for music packs with their names and where they play, and quit |
| `--auto-battle MODE`, `--auto-battle-bosses MODE` | test switches: `auto_battle` (`off`, `attack`, `repeat`) and `auto_battle_bosses` (`pause`, `continue`) for this run; automated runs keep auto battle off without the first. It still waits for a push of the C stick (`CSTICK:x,y` in an `--input` script) |
| `--battle-info MODE` | test switch: `battle_info` (`off`, `hp`, `full`) for this run; automated runs keep `off` without it. A `save/lexicon.json` in the run folder decides which enemies `full` shows as known |
| `--battle-info-enemies WHO` | test switch: `battle_info_enemies` (`target`, `all`) for this run; automated runs keep `target` without it |
| `--pause-extras` | test switch: the field menu's Extras entry (`pause_menu_extras=on`) in this run; automated runs (`--frames`, `--input`, `--turbo` ...) keep the original field menu without it |
| `--load-recap` | test switch: the load recap (`load_recap=on`) in this run; automated runs show no recap without it (`load recap:` in `mmxcm.log` names what it shows) |
| `--chest-markers` | test switch: the chest markers on the field minimap (`chest_markers=on`) in this run; automated runs draw none without it |
| `--challenge` | test switch: the Challenges window after New Game (`challenge_select=on`) in this run; automated runs start New Game at once without it |
| `--test-challenge HEX[:ID]` | test switch: the challenge rules (bit 0 no items in battle, 1 no Sub Tanks, 2 no Hyper Mode, 3 no running, 4 no shop purchases, 5 no Force Metals, 6 solo battles, 7 no random battles, 8 Ironman, 9 no EXP; ID: the chosen fighter of solo battles, 0 X, 1 Zero, 2 Spider, 3 Massimo, 4 Marino, 5 Cinnamon, 6 Axl) apply to every game of the run, also the debug boots; nothing is recorded for them (`challenge:` lines in `mmxcm.log` name every action refused). A clear of the game in such a run earns the badges as a played one would (`save/challenges/badges.json`; `challenge: the game is cleared ...` names them, or why none); with `--boot 1` and `work/dref/trans/ch10_clear.txt` of the main repository as `--ar` the clear comes within 3000 frames |
| `--checklist-log` | test switch: at the first free field frame every chest and hidden item of the Extras page Checklist is logged with its area, flag, item and state (`checklist: ...`), then for every area entered the pickups the game built there against the page's table (`checklist: live pickups in stage S area A: ... -> match`) |
| `--objective-log` | test switch: each change of the next objective while Mega Man X walks freely in the field is logged (`objective: chapter N stage S area A -> rule "text" (place)`), for checks of story states |
| `--battle-speed X`, `--text-speed NAME` | test switches: `battle_speed` / `text_speed` for this run, also in automated runs (each change of the battle state is logged with the frames and the frame rate of the state before it, Action Triggers and Final Strikes too, and every 120 battle frames the frame rate, the frames shown and, with `--null-audio`, the sound output's speed, gaps and dropped frames: `battle speed:` in `mmxcm.log`) |
| `--test-swap-block HZ[:MS[:MODE[:GPU]]]` | test switch: every picture waits for the next refresh of a simulated display of HZ, and each game frame takes MS milliseconds longer (a slower PC), to check the pacing of `battle_speed`, fast-forward and frame interpolation in a hidden run. MODE `0` (default): VSync forced in the driver, the wait in the swap; `1`: the `vsync` setting on; `2` and `3`: the same as `1` and `0`, but the driver waits in the drawing after the swap; `4`: as `1`, but the driver takes 3 pictures before the swap waits. GPU: the milliseconds a simulated graphics card needs for each game frame (a picture is done after them) |
| `--encounter-rate N`, `--difficulty NAME`, `--enemy-hp N`, `--enemy-damage N`, `--exp N`, `--zenny N` | test switches: `encounter_rate`, `difficulty`, `enemy_hp`, `enemy_damage`, `exp`, `zenny` for this run, also in automated runs (`mmxcm.log` names each enemy's life energy, each hit on the party in automated runs and the results' EXP and zenny when they are changed: `difficulty:`) |
| `--fighters N`, `--spider-stays on` | test switches: `battle_fighters` / `spider_stays` for this run, also in automated runs (who fights, the full party after the battle, and Spider joining or leaving are logged: `party:`) |
| `--test-encounter-count` | test switch: every random encounter of the field is logged (`test: random encounter N`) and the walk goes on instead of starting the battle (the encounter counters reset as at a battle) |
| `--test-difficulty F:NAME` | test switch: the difficulty becomes NAME after frame F (a change in the middle of a battle) |
| `--null-audio` | test switch: a hidden run gets SDL's silent `dummy` sound device, which takes the sound at about the real rate (for the sound statistics of `--battle-speed`) |
| `--music-volume N`, `--sfx-volume N`, `--voice-volume N`, `--movie-volume N` | test switches: the volume of that part of the sound for this run, also in automated runs |
| `--music-pack DIR` | test switch: replacement music from DIR, also in automated runs (which otherwise never load one; the log gives the time each file took to open and, in automated runs, each loop jump) |
| `--texture-pack DIR` | test switch: the texture pack folder DIR (`texture_folder`, holding `GXRP08/` ...) with `texture_pack=1`, also in automated runs; the log names each file used and the counts at exit |
| `--texture-pack-async` | test switch: the pack's images are read in the background as in played games (`texture_pack_async=1`), also in automated runs, whose pictures then depend on the PC's speed |
| `--shader-cache` | test switch: `shader_cache.bin` next to the exe is read and written (`shader_cache=1`), also in automated runs |
| `--texture-dump` | test switch: `texture_dump=1` also in automated runs (into `textures_dump/<GameID>/` next to the exe) |
| `--hd-font [MODE]` | test switch: `hd_font=on`, or MODE (`off`, `on`, `over_pack`), also in automated runs (the font pages rebuilt at the internal resolution; `mmxcm.log` names each rebuild with its size and time, and which font is shown when a texture pack has one) |
| `--test-photo F:FILE` | test switch: after frame F the photo mode key is pressed (unless a controller combination of `--test-pad-input` asked for photo mode already); while photo mode is on, one command of FILE (`#` comments) runs per picture: `dump` (every draw and copy of the recorded frame with its priority and part: shadow pass, scene 3D, screen effect, HUD; `photo dump:` in `mmxcm.log`), `shot NAME` (the photo camera's picture as `shots/photo_NAME.png`), `window NAME` (the window picture with the help panel, `shots/photo_NAME_window.png`; needs the overlay: `--test-settings`), `reset`, `move X Y Z` (units along the camera's right, up and forward axes), `rise U` (along the world's up axis), `turn YAW PITCH ROLL` (degrees: left, up, the camera's top to the right), `zoom F`, `hud 0/1`, `panel 0/1`, `key NAME` (an SDL key name pressed through the event queue: `H`, `F12`, `Escape`...), `wait N` (pictures), `exit` (the photo mode key); a script that ends while photo mode is still on ends it in an automated run (with a warning in the log) |
| `--test-texture-menu F` | as `--test-settings`; after frame F the settings menu opens at the Graphics tab scrolled to its texture pack section and writes its window picture `texture_pack_menu.png`, then it closes |
| `--music-thread`, `--test-music-rescan F` | test switches: music pack files open on their loader thread as in a played game; the music folder is read again at frame F (Rescan) |
| `--dump-movie-audio FILE.wav` | record the movies' sound as the output mixes it (with `movie_volume`) |
| `--boot 1` / `--boot 4` | start in the debug stage select / debug battle menu |
| `--boot 5` … `--boot 8` | the other debug menus: sound test, cut-scene menu, face viewer, dialogue test |
| `--ar FILE` | Action Replay codes in Dolphin's text format (`$Name`, then `XXXXXXXX YYYYYYYY` lines), run every frame like Dolphin does; for comparison runs against Dolphin |
| `--cheat NAME[=VALUE][,...]` | test switch: built-in cheats on for this run, also in automated runs (which otherwise keep them off): `invincible`, `damage=2` / `4` / `10` / `kill` (alone: kill), `infinite_we`, `unlimited_hyper`, `status_immune`, `always_escape`, `no_fm_overload`, `rewards=2` / `5` / `10` (alone: 10), `always_drop`, `always_steal`, `sub_tanks_full`, `debug_controller2`; also the walking speed, which is no cheat: `walk_speed=1.5` / `walk_speed=2` (alone: 2). `mmxcm.log` names each change the battle cheats make (`cheats:`: enemies' drop and steal chances, one-hit kills, the results, an escape, the overload level; in automated runs also each hit the party does not take and each enemy hit `damage` scales, with the combo totals shown as they are) |
| `--test-cheat-action F:NAME[@F2][,...]` | test switch: after frame F the one-shot cheats run in order, each at the first frame Mega Man X walks freely in the field (and not before frame F2): `heal`, `level1`, `level10`, `level99` (to the level limit), `sub_tanks`, `zenny`, `fm_energy`, `items`, `force_metals`, `weapons`, `sub_weapons`, `dispatch` (the dispatches' return, no cheat); `state` only logs. The log (`test: cheats state`) shows zenny, Force Metal Energy, sub tanks, the party's levels, EXP and life energy, the item lists, the dispatches and the cheat lock before and after each one |
| `--test-cheats F` | as `--test-settings`; after frame F the settings menu opens at the Cheats tab: window pictures `cheats_top.png`, `cheats_middle.png`, `cheats_end.png`, the party level button's confirmation `cheats_confirm.png`, the Extras tab's notes `cheats_extras.png` and `cheats_bossrush.png`, then All off and `cheats_off.png`, then it closes |
| `--debug-text`, `--trace-tasks N`, `--trace-draw N`, `--trace-gx N` | development diagnostics (`--trace-gx`: every GX draw of frame N with its blend, TEV and colour state in `mmxcm.log`) |
| `--check-be` | test switch: logs (`be-check:` in `mmxcm.log`) every native consumer (`draw_poly`, the `disp_*` draw helpers, the matrix and vector library, GX matrix, array, light and texture calls) handed memory the port keeps big-endian (DOL data, archive memory, ...) or a big-endian reader handed native memory (`draw_poly`'s quads and lines: words that look byte-swapped for the order they are read in), once per consumer and caller, with the region, the scene, the callers and the first values read both ways; a summary when the run ends (docs/ARCHITECTURE.md, memory model) |
| `--force-seed N` | the game's random state is reset to N every frame (comparisons with other runs) |
| `--dvd-timing` | as `dvd_timing` in `settings.ini` |
| `--console-boot` | boot in PAL 50 Hz like the console until the 60 Hz question, so the boot takes as long as there (comparison runs; without the question, held B at boot, the game stays at 50 Hz) |
| `--aniso N` | anisotropic filtering N (also in automated runs) |
| `--msaa N` | MSAA with N samples (2, 4 or 8; also in automated runs; lowered like the `settings.ini` value when the card or the 512 MB limit does not allow it) |
| `--widescreen [SHAPE]` | native widescreen (as `widescreen=1`, or SHAPE: `16:9`, `21:9`, `32:9`, `auto`; also in automated runs, whose screenshots are then 854x448, 1138x448 or 1706x448 times the internal resolution) |
| `--widescreen-hud MODE` | test switch: `widescreen_hud` for this run (`center`, `edges` or `16:9`), also in automated runs |
| `--test-rescale F:S` | switch the internal resolution to S after frame F (the live change of the settings menu) |
| `--test-msaa F:N` | switch MSAA to N samples (1 = off) after frame F (the live change of the settings menu; with `--test-rescale` at the same frame both change in one step, as with Apply; N is lowered like `--msaa` to a level the menu offers) |
| `--test-widescreen F[:SHAPE]` | switch native widescreen on (16:9; off with `--widescreen`), or to SHAPE (`0`, `16:9`, `21:9`, `32:9`, `auto`), after frame F (the live change of the settings menu) |
| `--frame-interp RATE` | test switch: `frame_interpolation=1` with `frame_interpolation_rate=RATE` (`auto`, `120`, `144`, `240`) in an automated run (paced runs only: not with `--turbo`); every 2 seconds `mmxcm.log` gives the game frames and the pictures shown a second, the in-between ones, the time a game frame and an in-between picture took and the gaps between two pictures (`frame interpolation:`) |
| `--interp-shots F0:F1:K` | test switch: for each game frame F of F0..F1 the K - 1 in-between pictures before it (`shots/ip_<F-1>_<k>.png`, k / K of the way from frame F-1 to F; the frame's own picture where the two cannot be blended, as the window shows it) and the frame itself (`shots/ip_<F>_0.png`), with the frame's interpolation counts in `mmxcm.log` (`interp frame F:` draws found, jumped, blended, camera turn and move, cut, movie...); K = 1: the counts only. Works in any run, `--turbo` too, and does not change the game's frames (without MSAA bit for bit; with MSAA single pixels by 1, as between two runs without it) |
| `--interp-log FILE` | test switch: every picture shown with frame interpolation as CSV (time in ms, frame, blend position, in-between or not, the time on the game frames' time line the picture shows in ms, when its swap started, when it is on the display (`--test-swap-block`; else the end of the swap) and when the controller was read for it; while it is off for now, such as in the timed presses of an Action Trigger, the frames shown at once with blend position 1), and every game frame in `FILE.frames.csv` (when it was due, let go and done, when the controller was read for it, the thread's CPU time, the sound output's counts); both are written when the run ends |
| `--test-early-input` | test switch: the controller is read only before the wait for the next frame, as up to version 0.2.0, for comparisons |
| `--interp-clock` | test switch: with VSync, too, frame interpolation's pictures go by the game's clock instead of the display's refreshes, for comparisons |
| `--test-vsync N` | test switch: `vsync=N` in an automated run (which has none otherwise; a hidden window waits for the display as well) |
| `--interp-timed-inputs off\|on` | test switch: `frame_interpolation_timed_inputs` for this run; `mmxcm.log` names the frames where frame interpolation stops and resumes around the timed presses (`off for now (an Action Trigger or a Final Strike reads timed presses) at frame N`, `on ... (timed presses over) at frame N`) |
| `--perf-log FILE` | test switch: one CSV row per game frame with the time of its phases (task loop, draw commands and GX backend, display copy, alarms and sound, `host_frame`, in-between pictures, waiting) and of the GX backend's parts (shader lookup, uniforms, texture checks, vertex upload, draw calls, EFB copies, Z peeks, frame interpolation's record, the end of its frame and the wait for its matching thread (`match_wait`), replays, present, overlay, swap) in ms, and counters (draws, vertices, programs, texture checks...), for the game's frame and its in-between pictures |
| `--perf-sample FILE` | test switch: a sampling profile of the main thread (about 1000 samples a second): functions by exclusive and inclusive samples and the time in libraries and the driver by caller, overall and per phase (needs `MMXCM_PC.pdb` beside the executable) |
| `--perf-range F0:F1` | test switch: `--perf-log` and `--perf-sample` only for game frames F0..F1 |
| `--test-ff F0:F1` | test switch: the fast-forward key held for frames F0..F1 |
| `--test-settings` | an automated run that still uses the settings menu keys of `settings.ini` and the overlay (never writes the file) |
| `--test-save` | as `--test-settings`, but the menu and the exit write `settings.ini` as in a played run (to test the file round trip in a scratch folder) |
| `--test-save-all` | as `--test-save`, and every key counts as changed: the exit writes each one as it was read (the whole file's round trip) |
| `--open-settings N` | as `--test-settings`, and opens the settings menu after frame N for 130 paused frames: shows each page and writes its window picture as `settings_menu_<page>.png` (graphics, capture, keyboard, gamepad, hotkeys, audio, audio_end, gameplay, gameplay_end, gameplay_gba, game, about, about_end; `_end` is the page scrolled down, `gameplay_gba` the Gameplay page scrolled to the GBA radar, `game` the Game tab with the running game's dispatches, or "No game runs" on the title), binds Tab to Walk and a controller's left shoulder to Z from synthetic events on the way (logged), then closes it. Then the pause key pauses the game with the fast-forward key held, the screenshot key saves a 4:3 picture into the screenshot folder, `settings_menu_paused.png` shows the "Paused" box, the fast-forward mark and the notification, and the pause key continues the game |
| `--window-shot FILE` | write the window picture (picture options and overlay included) when the run ends |
| `--glyphs SET` | the button prompt set for this run, also in automated runs (which otherwise always keep the game's own images): `automatic`, `gamecube`, `xbox`, `playstation`, `nintendo`, `keyboard`, or a controller family (`ps4`, `ps5`, `switch`, `switch2`, `wiiu`, ... as for `--test-pad-family`): that family's automatic prompts as the device used last |
| `--glyph-sheet DIR` | writes every button image page (`gx_glyphs.cpp`) patched for every controller family with the default bindings, cropped and 4x (the help controller pages whole), as `DIR/<family>/<texture>[_<language>].png` (a file per language where the language's image or entries differ; `gamecube/` holds the originals), and quits |
| `--test-pad-family F` | the device used last reads as family F without hardware (prompts, binding set, the Gamepad page): `keyboard`, `xbox`, `ps4`, `ps5`, `switchpro`, `switch2pro`, `wiiupro`, `gamecube`, `generic` |
| `--test-family-switch N:F[,N:F...]` | from frame N on the device used last reads as family F (switches the automatic button prompts during a run: `--glyphs automatic`) |
| `--test-pad F` | attaches a virtual SDL controller of family F with the USB IDs and name of the real one, so it goes through the same detection and binding set; every change of player 1's controller state is logged (`test controller: frame N: buttons ...`). `F@D,F@D...`: several controllers, each pressing the `--test-pad-input` script D frames late (D 0: one controller seen twice, as with DS4Windows; a larger D: a hand-over) |
| `--test-pad-feedback` | the controller feedback (light bar, adaptive triggers, trigger rumble) in an automated run, only to the `--test-pad` controllers, which then report a light bar, trigger effects and trigger motors to SDL and log every colour, effect report (47 bytes: the valid flags, then the right and the left trigger effect) and trigger rumble they get (`test controller #N: frame F: ...`); the feedback's scene changes and moments are logged as `controller feedback: frame F: ...` |
| `--test-pad-input FILE` | presses for the `--test-pad` controller: `FRAME INPUT[+INPUT] DURATION` per line with SDL names (`a b x y` = south east west north, `start`, `rightshoulder`, `misc3`, `dpup` …, `lefttrigger` fully pulled or `lefttrigger=16384`, `leftx=-32768`); with the presses of an `--input` script at the same frames the run is bit-identical to it |
| `--discord-pipe NAME` | Discord Rich Presence uses the pipes `\\.\pipe\NAME0` … `NAME9` (a test server such as `work/discord/fake_discord.py`) instead of Discord's `discord-ipc-N`; names starting with `discord-ipc` are refused |
| `--discord-test` | starts the Discord client in an automated run, only together with `--discord-pipe`; without it the client stays off in every run, interactive ones included, so a test never reaches the real Discord; every presence text is logged |
| `--discord-interval MS` | the least time between two activities sent to a `--discord-pipe` server (default 5000, Discord's limit) |
| `--gba-radar MODE` | the GBA radar for this run, also in automated runs: `off`, `overlay`, `window` (automated runs never open the window: the GBA is connected, the corner picture stays off) or `headless` (connected, nothing shown) |
| `--gba-port N` | the GBA's controller socket (2, 3 or 4) for this run |
| `--gba-connect F` | after frame F the field menu's Treasure Radar choice (the game's start request, without the menu) |
| `--gba-boot-frames N` | the program transfer takes N GBA frames (default 240, about 4 seconds) |
| `--gba-shot FILE`, `--gba-shot-every N` | write the GBA screen (240×160) when the run ends / every N frames as `shots/gba_<frame>.png` |
| `--gba-window-shot FILE` | write the radar window's picture (`gba_window_width` × `gba_window_height`) when the run ends; with `gba_radar=window` an automated run then opens the window hidden and reads the picture back from its renderer |
| `--gba-log` | every link cable transfer, beep and zoom of the GBA in `mmxcm.log` |
| `--test-quicksave F[,F...]` | test switch: the quick save key after frame F (saved, or the reason it is refused, in `mmxcm.log` with the state saved: chapter, stage, area, entrance, position, play time, party, and CRCs of the event flags, the status block and the rest of the save data) |
| `--test-quickload F[:auto\|:slotN][,...]` | test switch: a confirmed quick load of the quick save (`:auto`: the autosave, `:slot3`: save slot 3 of the Extras page) after frame F; on the title screen at once, in the field back through the title; the state at the first free frame in the field is logged (`quick save: back in the field`) |
| `--test-quickload-dialog F[:KEYS]` | as `--test-settings`, and after frame F the quick load key: in the field the confirmation opens, its window picture is written as `quickload_dialog.png` and the keys KEYS answer it, one every 4 frames (`+` between them: `return`, `space`, `escape`, `left`, `right`; default `return`; `right+return` moves to Cancel and presses Return there); still open 20 frames later, it is closed |
| `--test-load-popup F[:N]` | as `--test-settings`, and after frame F the settings menu opens at Gameplay, scrolls to the quick save section, and the quick save slot's Load button, or that of save slot N (1..10), asks for its confirmation (`load_popup.png`; on the title screen it loads at once); Escape answers it, the menu stays open (`load_popup_escape.png`); asked again, F1 closes the menu; a frame later the menu opens at Gameplay again without it (`load_popup_reopened.png`) and closes |
| `--test-autosave M` | autosave on area change in this run, at least M minutes apart (automated runs otherwise keep `autosave=off`) |
| `--test-load-entrance` | quick loads start at the area's entrance (`quick_load_position=entrance`) |
| `--test-achievements` | as `--test-settings`; achievements and statistics are written to `save/achievements.json` and unlocks show their popup in an automated run (each popup's window picture is written as `achievement_<id>.png`), battles of the debug menus count, and `mmxcm.log` names every battle's end, Action Trigger, Hyper Mode and Final Strike, and the Force Metal counts and the party's Force Metal slots whenever they change |
| `--ngplus-level-limit N` | test switch: the level limit of a New Game+ (`99`, `150`) for this run |
| `--test-level-table FILE` | test switch: writes every character's levels 1 to 150 (EXP of the step and in all, gains, stats) as text to FILE at start, with checks of the table, the level-up loop and damaged levels; the count of failed checks is logged (`test: level table`) |
| `--test-ngplus F[:SLOT]` | as `--test-settings`; after frame F, once the title screen waits, New Game+ starts from memory card slot SLOT (1..8, default 1); the source, the carried levels and each character joining with carried data are logged (`new game+:`) |
| `--test-ngplus-join F:ID[,F:ID...]` | test switch: after frame F a character joins as a story script adds one (`pl_add(ID)`, 0 X ... 6 Axl; also 17, 19 and 33, the ids of the characters who come back), or leaves with a negative ID (`pl_del`), with its level, EXP, weapon, sub weapons, Force Metals and Erosion logged (`new game+: test:`); in a New Game+ cycle it keeps its carried data |
| `--ngplus-enemies MODE` | test switch: `ngplus_enemies` (`off`, `cycle`, `level`) for this run; automated runs keep `off` without it. `mmxcm.log` names every enemy raised with its values (`new game+: enemies by`) |
| `--test-ngplus-enemies FILE` | test switch: writes every enemy's raised values at both level limits (party levels to 99 and 150, cycles 2 to 10) to FILE at start and checks them: never below the original, growing with the level and the cycle, never stronger against fewer fighters, within the limits, and at the limit of 99 those of the first version (`mmxcm.log`: `0 faults`) |
| `--ngplus-carry WHAT` | test switch: what a New Game+ of this run carries over: `everything`, `levels`, or the groups of Custom separated by commas (`levels`, `equipment`, `items`, `money`, `library`; `none`) |
| `--test-bossrush F[:all][:win][:count=N]` | as `--test-settings`; after frame F, once the title screen waits, a boss rush starts with the party of `boss_rush_party` (`:all` every boss, whatever chapters the slot's save has cleared; `:win` keeps every enemy at 1 life energy, so one hit defeats it, for tests only; `:count=N` the first N bosses); each boss, the result and the splits are logged, the results window's picture is written as `bossrush_results.png` and the window closes |
| `--test-win F` | test switch: from frame F on, the enemies of every battle (story, random, debug) keep at most 1 life energy, so one hit defeats them (for tests that have to get past a battle, such as an event battle followed by a cut scene; another switch in the place of F: from frame 0, with a warning in `mmxcm.log`) |
| `--test-hang SECONDS` | test switch: after frame 60 the game presents no frame for SECONDS while it writes the log and uses the heap all the time; the hang watchdog must report it after 5 seconds (stack in `mmxcm.log`, minidump) and the game must go on afterwards (`hang: test: over`) |
| `--test-extras F` | as `--test-settings`; after frame F the settings menu opens at the Extras tab: window pictures `extras_top.png`, `extras_statistics.png`, `extras_bossrush.png`, `extras_end.png`, `extras_list_end.png` (the end of the achievement list), `extras_bosses.png` (its story bosses), `extras_force_metals.png` (its Force Metal achievements), `extras_ngplus.png` (the New Game+ section), `extras_randomizer.png` (the randomizer), then it closes |
| `--randomizer CODE` | test switch: the next new game of this run (also the debug stage select's start, `--boot 1`) is randomized with this code, or with the Standard options and a plain seed (`--randomizer 12345`); a run code (`MMXCMRUN1-...`) is chosen as with `run_code`: the Challenges window shows it and Start takes it (`--boot 1` takes it at once; `run code:` in `mmxcm.log`) |
| `--randomizer-tables FILE` | test switch: writes the tables of the randomizer options (with `--randomizer`) as numbers to FILE at start: two runs of one code write the same file |
| `--test-randomizer-codes` | test switch: the self-test of the randomizer codes (round trips, case, O / I / L, typos, other versions), of the run codes (`run code: test:`; the same, and every single wrong character, swapped neighbours, characters missing or twice, what a newer version could add, codes that must never change) and of the shops of 200 seeds (every row as long as before without repeats, everything that was for sale sold again, within one chapter of the rows that sold it, the cures kept) and of the weapon stats of 200 seeds per option (every value within its range, no value lost in the shuffle, the starting weapons, no other table changed) and of the sub weapon and Force Metal values of 200 seeds per range (ranges and limits, the starting equipment, the names in three languages, nothing else changed in memory, the originals back) and of the box colors (200 seeds with each way to shuffle: every color holds what it held, the chapter limit) and the encounter groups of 200 seeds per option (every group once, within the option's limits, no other table changed) and the starting equipment of 200 seeds per option (only what the character can equip, the option's limits, no Hazard, the other options' tables as without it, the originals back, and what comes into the stock at the joins) and the weaknesses of 200 seeds per option (who keeps its values, every entry of an enemy alike, no value lost or new, the levels, and the enemy table a battle loads: only the elements change, the states of Incentas and Twotails in the same way) at start; `mmxcm.log` names the results (`randomizer: test: codes:`, `randomizer: test: shops:`, `randomizer: test: weapon stats:`, `randomizer: test: sub weapon and Force Metal values:`, `randomizer: test: box colors:`, `randomizer: test: encounters:`, `randomizer: test: starting equipment:`, `randomizer: test: weaknesses:`) and, for the groups by strength, each chapter's variety and strongest enemies against the original (`randomizer: test: encounters by strength:`) |
| `--test-encounter-group REC` | test switch: every random encounter brings the enemy group of record REC (the third number of an `enc` line of `--randomizer-tables`), whatever the area, to fight any group in any arena; `mmxcm.log` names the group |
| `--test-randomizer-box F[,F...]` | test switch: after frame F the treasure boxes of the area are logged with their items and the original ones, and X stands next to the first closed box (an input of B dashes into it) |
| `--test-randomizer-shop F[:KIND]` | test switch: after frame F a shop of KIND (0 items, 1 weapons, 2 sub weapons: the weapon shop, whose second list they are, 3 Force Metals) opens over the field with the chapter's stock, which is logged with its prices |
| `--test-randomizer-ui F` | as `--test-settings`; after frame F the settings menu opens at the Extras tab's randomizer section: the Standard preset, Chaos, custom options, their flags copied and pasted back in lower case with spaces, a mistyped code, a run code (taken, a mistyped one refused) and the spoiler view of the game in play, each logged (`randomizer: test: ui:`) with its window picture (`randomizer_standard.png`, `randomizer_chaos.png`, `randomizer_custom.png`, `randomizer_pasted.png`, `randomizer_mistyped.png`, `randomizer_run_code.png`, `randomizer_spoiler.png`), then it closes; the clipboard of an automated run is the program's own, never the system's |
| `--color-filter NAME`, `--color-filter-strength N`, `--menu-scale N`, `--reduce-flashing` | test switches: `color_filter`, `color_filter_strength`, `menu_scale`, `reduce_flashing=1` for this run, also in automated runs (with `--reduce-flashing`, `mmxcm.log` names each full-screen flash it dims: `accessibility:`) |
| `--action-trigger-time X` | test switch: `action_trigger_time` (`off`, `1.5`, `2`) for this run, also in automated runs |
| `--test-accessibility F` | as `--test-settings`; after frame F the settings menu opens at the Graphics tab scrolled to its Accessibility section: window pictures `accessibility_menu.png` and `accessibility_graphics_top.png` (the tab's top), then it closes |
| `--test-dispatch F` | as `--test-settings`; a test fixture for the Mettaur dispatch timers (test only: it writes the game's dispatch state, which no played run does): at the first frame from F on where a game runs, a window picture of the Game tab with the game's own state (`dispatch_before.png`), then destinations 0..5 get every state the Game tab shows (away with 15 s left, away with 27:50 left, back with results waiting, available, explored, time over) with units, from the play time of that frame. Window pictures of the Game tab 2 frames later (`dispatch_away.png`), 602 frames later (`dispatch_away_later.png`, 10 s less), of the notice when the first time runs out 900 frames after the fixture (`dispatch_notice.png`) and 1000 frames after it (`dispatch_back.png`, then the names in the game's language: `dispatch_game_language.png`); `mmxcm.log` names each state with its time left (`dispatch: test:`). With a quick save: `--input work/in_qs_title.txt --test-quickload 850 --test-dispatch 1000`. With `--pause-extras` and an `--input` script that opens the field menu's Extras page before F (Y, Up, A), that page shows the same states (`--shot-every`), and the Game tab's pictures show it behind the settings menu |
| `--test-lexicon F` | as `--test-settings`; the enemy lexicon is written to `save/lexicon.json` in an automated run, battles of the debug menus count, and `mmxcm.log` names each enemy met and defeated (`lexicon:`); after frame F the settings menu opens at the Extras tab's lexicon: window pictures `lexicon_list.png` (the first enemy met selected), `lexicon_details.png` (its details), `lexicon_most_met.png` (ordered by most met) and `lexicon_search.png` (a search for "Preon"), then it closes |
| `--window-shot-at F:FILE` | the window picture with the overlay after frame F (repeatable) |

Saves go to `save/cardA/` next to the executable (the quick save and the
autosave to `save/quick/`, the achievements and statistics to
`save/achievements.json`, the enemy lexicon to `save/lexicon.json`, the boss
rush's best times to `save/bossrush.json`, the field menu's equipment sets
of each save to `save/equipsets/saves.txt`) and the screenshot key's
pictures to `screenshots/`; the log is written to
`mmxcm.log` (the run before's log stays as `mmxcm.previous.log`). A crash
(an exception, `std::terminate`, `abort`, an invalid C runtime parameter) or
a hang (no frame for 5 seconds) also writes a minidump, `mmxcm_crash.dmp`,
and the log up to it, `mmxcm_crash.log`; both are replaced together at the
next one. Failures that Windows ends at once (`__fastfail`: a `/GS` check, a
corrupted heap) leave neither.

## Documentation

- [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md): how the port is put
  together (memory model, reconstructed modules, platform layer, sound).
- [AGENTS.md](AGENTS.md): rules for working on the code.

## Legal

Mega Man X Command Mission is © Capcom. MMXCM_PC is a fan project, not
affiliated with or endorsed by Capcom or Nintendo. The repository and the
release packages contain no game data (no disc files, graphics, sound, text
or movies) and no original executable bytes: the game logic is C++
reconstructed from an analysis of the original `main.dol` (including the
libraries linked into it, such as the MusyX sound system and the Metrowerks
runtime), and everything else is read from your own copy of the game at run
time. Please use your own legally obtained copy.

MMXCM_PC's own code and documentation are under the [MIT license](LICENSE).
It covers the work of this project only and gives no rights to Mega Man X
Command Mission, its data, its characters or its name, which belong to
Capcom. Code by others keeps its own license: miniaudio and stb_vorbis in
`third_party/`, the reconstructed fdlibm functions of the game's math library
(notice in `src/game/msl_math.h`), and the libraries the build downloads (SDL
3, Dear ImGui, Zstandard, zlib, bzip2, LZMA SDK, libusb); a release package names
them all in `THIRD_PARTY_NOTICES.txt`.
