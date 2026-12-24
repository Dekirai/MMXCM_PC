MMXCM_PC - a native PC port of Mega Man X Command Mission (GameCube)
=====================================================================

This is not an emulator: the game logic is reconstructed C++ that runs on
Windows directly. No game data is included - you need your own copy of the
game (PAL release, game ID GXRP08) as a disc image or extracted from it.

Setup
-----
1. Start MMXCM_PC.exe. On the first start it asks once for your disc image,
   extracts the game data next to MMXCM_PC.exe into the folder GameData
   (about 1.4 GB of free space needed) and saves that folder as path= in
   settings.ini. The disc image is not needed after that.
2. The usual GameCube image formats are read directly: .iso, .gcm,
   Dolphin's .rvz and .wia, .gcz, .ciso and NKit images (.nkit.iso,
   .nkit.gcz). Wii images and .wbfs files hold other games.
3. Manual extraction still works: in Dolphin right-click the game,
   Properties, Filesystem, right-click the disc, Extract Entire Disc, and
   set path=<that folder> in settings.ini (or start MMXCM_PC.exe
   --data "<that folder>"). Without any window,
       MMXCM_PC.exe --extract-disc "<disc image>" [--extract-to "<folder>"]
   extracts the image and saves path= as well.

Requirements: Windows 10/11, a graphics card with OpenGL 3.3.

Controls
--------
  GameCube        Keyboard                 Gamepad
  Control stick   WASD / arrow keys        left stick
  C stick         T F G H                  right stick
  A               Enter / Space / K        south button (A / Cross)
  B               Backspace / L            east button (B / Circle)
  X               J                        west button
  Y               I                        north button
  Start           Escape                   Start
  L / R           Q / E                    left / right trigger
  Z               Z                        right shoulder
  D-pad           numpad 8 / 2 / 4 / 6     D-pad
  GBA A/B/L/R     numpad 3 / 1 / 7 / 9     hold Back + A / B / LB / RB

  F1 or the controller's Back button: settings menu
  (GameCube controller: hold Z, then Start, for a second)
  F11 or Alt+Enter: fullscreen    F12: screenshot    Pause: pause
  hold Tab: fast forward          F5: quick save     F9: quick load
  F10 (controller: both stick clicks together): photo mode

  These are the defaults: every key, controller button and hotkey can be
  changed in the settings menu (F1, Controls).

Controllers
-----------
Xbox 360 / One / Series, DualShock 4, DualSense, Switch Pro, Switch 2 Pro
(USB cable), Wii U Pro (Bluetooth) and GameCube controllers (official
adapter, Mayflash adapter, Switch 2 GameCube controller) are recognised
automatically; most other controllers work as well. The controller you use
last becomes player 1's, and the button prompts follow the controller or
keyboard used last (settings menu, Controls, Gamepad: Button prompts): the
game's button images (texts, battle screens, menus, "Press START") change
to that controller's buttons, or to the keys you play with, as soon as you
use it. The help pages draw that controller (or a keyboard) in place of
the GameCube controller photo.
  - Nintendo controllers (Switch Pro, Switch 2 Pro, Wii U Pro): by default
    the buttons go by position (the bottom button is the GameCube A); set
    "Nintendo controllers: Buttons by label" for A on the right.
  - GameCube controllers have their own bindings, 1:1 as printed, with the
    analog L / R and their click.
  - DualSense and DualShock 4: the light bar shows the colour of the
    character in action (in battle the one whose turn it is, in the field
    the leader), turns gold in Hyper Mode and flashes red at low life
    energy. DualSense adaptive triggers: in battle R (Action Trigger) pulls
    like a gun's trigger with enough Weapon Energy and is stiff without,
    L (change party members) resists softly, in the field L / R (camera)
    click, and the triggers pulse when an Action Trigger or Hyper Mode
    starts; menus and the pause relax them. Xbox One / Series controllers:
    the trigger motors pulse at the same moments. Each can be switched off
    in Settings, Controls, Gamepad.
  - The Switch 2 Pro Controller and the GameCube adapters need
    libusb-1.0.dll next to MMXCM_PC.exe (included). The official adapter
    and Mayflash adapters in "Wii U" mode need the WinUSB driver, installed
    with Zadig as for Dolphin (not in Mayflash's "PC" mode); close Dolphin
    while playing, only one program can use the adapter.

Settings
--------
Press F1 (or Back on a controller, Z + Start held on a GameCube controller)
for the settings menu. The game pauses while it is open; F1, Esc, Back or B
closes it and saves the changes in settings.ini.
  Graphics: display mode (windowed, borderless or exclusive fullscreen),
  window size, VSync, frame interpolation (smooth motion on 120, 144 or
  240 Hz displays: in-between pictures of the game's 60 frames a second,
  the picture up to one frame later; off by default; during the timed
  presses of Action Triggers and Final Strikes each frame is shown at
  once unless its "Action Triggers" row is set to On), internal
  resolution, anti-aliasing (MSAA 2x, 4x or
  8x: smoother polygon edges, applied together with the internal
  resolution), aspect ratio (4:3, or native widescreen in 16:9, 21:9,
  32:9 or the window's own shape: more of the 3D scene at the sides while
  menus and movies stay 4:3 in the centre), picture scaling (keep the
  shape, stretch to the window, integer scale), the widescreen HUD
  (centred as on the console, at the screen edges: the battle status
  panel with the battle menus above it, turn order bar and command
  navigator, the area name and the field minimap move out to the edges of
  the wide picture, or at the 16:9 edges:
  as far as the edges of a 16:9 picture in the middle, for 21:9 and 32:9
  displays). Without an ultrawide display, 21:9 can be tried in a 1720 x
  720 window (Window size; the tab offers only sizes that fit the screen)
  or at 2560 x 1080 with width and height in settings.ini; at 7x and 8x
  internal resolution the window's own shape is drawn narrower in a very
  wide window. Screen filter, brightness, gamma, anisotropic filtering,
  the HD font (the game's own font redrawn at the internal resolution:
  sharp text at 2x and above, same letters, colours and outline; off by
  default; "On, over a pack's font" also replaces the font of a texture
  pack), the console's display filter, HD texture packs and texture dumping
  (below). Accessibility: a colour vision filter for protanopia,
  deuteranopia or tritanopia with its strength (the picture in the
  window), the size of the menu and its text (100 to 200 %), reduced
  flashing (the game's full-screen flashes brighten the picture only
  slowly, so sudden flashes stay dim), and more time for the timed presses
  of Action Triggers and Final Strikes (1.5x or 2x: the time bar runs down
  slower while the game waits for your next press, and Marino's reels turn
  slower; the best possible result stays the original one, and the boss
  rush keeps no best times with it on).
  Audio: volume, the volumes of music, sound effects, voices and movies,
  mute in the background, mute during fast-forward, replacement music
  (below).
  Controls: up to three keys per GameCube button, two controller inputs
  per button (a trigger or stick direction works too), a walk key (half
  tilt while held), keys for the C stick, which stick or the D-pad moves
  the control stick and the C stick, button layout presets (Xbox or
  GameCube positions), separate bindings for GameCube controllers, Nintendo
  buttons by position or label, the button prompts, a stick deadzone, rumble
  strength, the light bar, adaptive triggers and trigger rumble, the
  controller for player 1, and the hotkeys. Click a slot,
  then press the key or button; inputs bound twice are shown in orange.
  Gameplay: the battle speed (1.5x, 2x or 3x while a battle is on screen,
  from the encounter to the results; the battle itself plays as at 1x, only
  quicker; the timed presses of Action Triggers and Final Strikes stay at
  1x, so their timing is the original one, while holding a direction in a
  battle menu repeats faster; 2x and 3x need a fast CPU, which VSync does
  not hold back; a slower PC runs the battle as fast as it can, the sound
  following, and mmxcm.log names the reasons), the text
  speed of dialogue windows (normal as the game's own option, fast, or
  instant: the whole page at once; A still turns the page); enemy info in
  battles (off, life energy bars, or also the weak points of enemy types
  defeated before, in a small row in the game's font under the enemy you
  aim at or under every enemy); the walking speed in the field (1.5x or
  2x; no cheat: X keeps the original speed where a countdown, an alarm,
  guards or a conveyor belt run); the difficulty (below);
  two party options, on the field menu's Extras page More options only:
  Fighters (3, 2 or 1 of the party fight, the first ones of the formation;
  only they get EXP, no Rotation, no Final Strike below 3; the three story
  battles with a forced lineup and the boss rush stay as they are) and
  Spider (Leaves as in the original, or Stays: from chapter 7 on he is back
  in the party with his level and equipment, also in older saves; choosing
  Leaves again takes him out, his equipment goes back into the stock; a
  save that has him keeps him until then);
  fast-forward held or switched on and off, at full speed or 2x/3x/4x (the
  sound plays faster then instead of skipping); pause in the background;
  the Extras entry of the field menu (below);
  the quick save and autosave slots with Load buttons, the autosave and
  where a quick load starts (below); the screenshot folder and picture
  size; a frame rate display,
  notifications, hiding the mouse cursor, remembering the window; the
  language and the console's loading times (both apply at the next start);
  Discord Rich Presence and the Game Boy Advance radar (below). Only the
  walking speed, the two party options, the difficulty and the radar change
  the game itself (the radar as a GBA on a console does).
  Extras: achievements and play statistics, the enemy lexicon, the boss
  rush, New Game+ and the randomizer (below; buttons at the top jump to the
  last three).
  Game: the Mettaur dispatches with the time each one has left, and a button
  that calls them back at once (below).
  Cheats: the port's own cheats (below).
  About: version, graphics card, buttons that open the game data, save,
  screenshot and log folders and settings.ini, and the current controls.
All keys are also explained in settings.ini itself.

Difficulty
----------
Settings menu, Gameplay, Difficulty (the defaults are the original game):
- Random encounters: how often random battles start while you walk in the
  field, 0 % (none at all) to 200 % of the original rate (encounter_rate).
  At 200 % the way between two random battles is half as long, at 50 %
  twice as long. Story, event and boss battles always start. Below 100 %
  (0 % included) a challenge run earns no badges, unless its rule No random
  battles is on.
- Difficulty: Easy (enemies with 75 % life energy dealing half the damage,
  1.5 times the EXP and zenny), Normal (the original), Hard (enemies with
  1.5 times the life energy and damage, EXP and zenny as in the original)
  or Custom (enemy life energy and damage 25 to 400 %, EXP and zenny 0 to
  500 %; difficulty, enemy_hp, enemy_damage, exp, zenny). Every battle
  counts, story bosses included. Enemy life energy is set when the enemies
  appear (a battle under way keeps it), damage changes from the next hit,
  EXP and zenny on the next results screen, as shown and as credited.
- The boss rush keeps best times only with enemy life energy and damage at
  100 % (Normal) and without more time for Action Triggers.

Game Boy Advance treasure radar
-------------------------------
On the GameCube the game could send a radar program to a Game Boy Advance
on controller socket 2, 3 or 4; the GBA then showed hidden item boxes near
Mega Man X and beeped faster the closer one was. The port has that GBA
built in: settings menu, Gameplay, Game Boy Advance radar: "Picture in a
corner" or "Second window" (gba_radar=overlay / window). Then, from chapter
4 on, choose Treasure Radar in the field menu (Y): the game finds the GBA,
sends it the program (a few seconds) and the hidden boxes appear in the
areas - walk up to one and open it. Off (the default), no GBA is connected,
as on a console without one. The GBA's buttons: R zooms in, L zooms out, A
makes the picture brighter, B darker - numpad 9 / 7 / 3 / 1 on the keyboard,
or hold Back on a controller and press the right / left shoulder (or
trigger), A or B (Back alone still opens the settings menu). Corner, size,
opacity, the window, the sound and the buttons can be changed in the
settings menu (Gameplay, Controls); a corner picture that would cover the
field minimap moves up above it. The radar's pictures and sounds are read
from your game data.

Replacement music
-----------------
Your own music files can play instead of the game's songs (none come with
the game). Run MMXCM_PC.exe --list-music in a command prompt: it prints
each song id, its name and where it plays. Put a file per song into the
folder music next to MMXCM_PC.exe, named by the id (013.ogg) or by the name
(zako_battle.ogg); Ogg Vorbis, FLAC, WAV and MP3 work. A file loops as a
whole; a text file of the same name (013.txt) can set the loop:
    loop_start = 441000   ; samples of the file, or seconds: 10.0s
    loop_end = 5292000    ; default: the end of the file
    loop = off            ; play once
    volume = 80           ; percent
The replacement starts, fades, pauses and stops where the game's song does
and follows the music volumes. A song without a file plays as in the game.
Settings menu, Audio: switch it off, open the folder, Rescan after adding
files (a song that plays goes on if its file stays the same).

Photo mode
----------
F10 (or both stick clicks together on a controller, while neither is bound)
pauses the game and shows it from a free camera, without the HUD. W A S D
move, Q / E up / down, Z / C roll, hold a mouse button to look around, the
wheel zooms, Shift is faster, Ctrl slower, R resets the view, H shows the
HUD, Tab hides the help panel. On a controller: left stick move, right stick
look, triggers down / up, shoulder buttons roll, D-pad zoom, Y reset, X HUD.
F12 (or A) saves the picture as MMXCM_PC_photo_<date>_<time>.png in the
screenshot folder. F10 again, Esc or B goes back to the game, which continues
exactly where it was. A, B, X and Y are in the Xbox positions (Cross saves
and Circle goes back on a PlayStation controller), as labelled on a GameCube
controller; the help panel names the buttons of your controller. The game only drew what its own camera sees, so things
behind the original view may be missing, and effects drawn on the screen
stay in place. Camera speeds: settings menu, Controls, Hotkeys.

HD texture packs
----------------
Texture packs made for Dolphin (custom textures: tex1_*.png files) work as
they are, since the port names every texture exactly as Dolphin does. Put
the pack's GXRP08 folder (a pack for the US release, GXRE08, or a GXR folder
works too) into the folder textures next to MMXCM_PC.exe and switch on
Settings menu, Graphics, HD texture pack. Subfolders are read (Rescan
after changes). The files are loaded in the background: with a large pack a
texture may turn sharp a moment after it appears. To make
your own pack, switch on Dump textures: every texture the game draws is
written once as a PNG into textures_dump/GXRP08 next to MMXCM_PC.exe under
its Dolphin name. Edit or upscale them (keep the names and the shape) and
put them into textures/GXRP08 (at most 16384 pixels a side and 64
megapixels; larger files are skipped). Screen effects and the movies are
never replaced. While another controller's button prompts are shown, its
buttons are drawn on the pack's pictures; that needs pictures of 2, 3, 4 ...
times the original size (for any other size the game's own picture is shown
there). If the pack has its own font, that font is shown; to see the port's
HD font instead, set HD font to "On, over a pack's font".

Discord
-------
While Discord runs on this PC, your Discord profile shows that you play
Mega Man X Command Mission and what you do: the area (for example "Lagrano
Ruins - Entrance Hall"), the chapter, the party and the leader's level,
battles and boss battles, cutscenes, the menu, the map, shops, with the time
since the game started. The game talks only to the Discord app on your PC;
it connects by itself when Discord starts later or restarts.
It is visible on your Discord profile while activity sharing is on
(Discord: User Settings, Activity Privacy, "Share my activity"). To turn it
off, untick Rich Presence in the settings menu (Gameplay, Discord) or set
discord_presence=0 in settings.ini. The same section shows the status
(Connected, Discord not running, Off), and Names switches the area, boss
and chapter names to the language the game runs in.

Quick save and autosave
-----------------------
Besides the save points (memory card), F5 saves the game into a quick save
slot of its own while Mega Man X walks in the field; during battles, cut
scenes, events, conversations, menus and transitions it says why not. F9
loads it: on the title screen at once, in the field after a confirmation
(the game goes back through the title, as after a game over's Continue).
Mega Man X starts where he was saved (or at the area's entrance, settings
menu, Gameplay). The autosave (off by default; Gameplay: "When entering an
area") saves into a second slot when you enter another area, at most every
2 minutes (adjustable). Both slots can be loaded from the settings menu
(Gameplay). They hold what a memory card save holds and are files in
save\quick\; they never change the memory card. Ten more slots with a
picture of the scene are on the field menu's Extras page Save slots
(below); the settings menu (Gameplay) loads the used ones too, also on the
title screen.

Achievements, statistics and boss rush
--------------------------------------
While you play, the port counts what happens (time per chapter, battles,
enemies and bosses defeated, Action Triggers, Hyper Modes, Final Strikes,
levels, zenny, the GBA radar's hidden treasures, Force Metals obtained and
made...) and unlocks 63 achievements; a small notice shows when one unlocks. It only watches the
game, never changes it, and keeps everything on this PC in
save\achievements.json. Settings menu, Extras: the list (hidden ones stay
masked until they unlock, boss names show once you beat the boss), the
statistics, switches, and a reset.
The enemy lexicon (Extras) lists every enemy of the game, "???" until you
meet it in a battle; then its own name, level, life energy, power, armor,
shield, speed, EXP, zenny and Force Metal Energy, the damage it takes from
fire, water and thunder, its chances against status effects, its drops and
what can be stolen from it, as the game's enemy table holds them, with how
often you met and defeated it and where you met it first (save\lexicon.json;
counted while achievements are tracked). Bosses are shown in gold; a search,
an order and "Bosses only" help to find one. At another difficulty than
Normal it also shows the life energy enemies have in battle. The field
menu's Extras entry has it as a page too (below).
The boss rush (Extras, from the title screen) fights the story bosses in
story order back to back with the party of your quick save or autosave
(make one with F5 in the field), the bosses of the chapters that save has
cleared, with a timer per boss, a results window and best times
(save\bossrush.json; kept only at Normal difficulty and without cheats). It
never touches the memory card, the quick saves or your story; afterwards the
title screen comes back. With easier fights than Normal (enemy life energy
or damage below 100 %) a story boss without damage or in less than 90
seconds, the boss rush and the last enemy of a New Game+ with stronger
enemies unlock no achievements.
New Game+ (Extras, from the title screen) starts a new game with the levels,
equipment, Action Trigger levels, items, Force Metals, sub tanks and zenny
of a cleared game: a memory card save made after the ending (the game's
clear data). The story, the party and the treasure start over; characters
who join later bring their levels and equipment along. The memory card is
only read; save the new game in another slot to keep the cleared one.
What comes along is your choice: the window that opens before the New Game+
starts (see Challenge runs) has a line "Carry over" with Everything, Levels
only and Custom (Left/Right; A opens the page with the groups Levels and
stats, Equipment, Items and Sub Tanks, Money and Data library, each ON or
OFF). Without Equipment everybody, also who joins later, starts with the
equipment of a new game; with Equipment but without Levels, Force
Metals too strong for the starting levels wait in the stock. The last choice
is remembered (ngplus_carry and ngplus_custom in settings.ini).
The window's second line, "Enemies", makes the enemies of a New Game+
stronger (Original by default). By cycle: harder with every New Game+, in
cycle 2 from level 40 up, the level of the last chapter. By party level:
regular enemies are raised to 5 levels below your fighters, bosses to a
third above them (15 levels at most). If your levels were not carried over,
By cycle stays close to the original up to level 20 and grows with you from
there. Raised enemies have more life energy, hit harder and give more EXP
and zenny; no enemy gets weaker than it was. You can change it at any time
on the Extras page More options ("NG+ enemies", from the next battle on;
ngplus_enemies in settings.ini). The Difficulty options count on top.
The enemies stop at level 99, or at 150 with the level limit at 150 (next
paragraph; by cycle 115, 130 and 150 follow in cycles 7 to 9, regular enemies
at most at your fighters' level). Then they also give much more EXP, so that
a party gains about 5 to 10 levels in the first cycles and 10 to 20 in later
ones, and fewer than three fighters meet weaker ones.
Level limit (the Extras page More options while a New Game+ runs, and F1,
Extras, New Game+; ngplus_level_limit in settings.ini): 99 as in the original
(the default), or 150 while a New Game+ runs, and after its ending if a
character is above level 99. A level above 99 needs 65,535 EXP like every one
from level 50 on and gives about as much as one in the middle of the game. It
is meant to go with stronger enemies (above): the original ones give one level
in about 200 battles. EXP gathered beyond level 99 counts, the levels come
with the next battle won or when the character joins. Switched back to 99
nobody loses a level. Saves with levels above 99 are not made for versions up
to 0.3.0 and for the original game: the menus there show only two digits, and
a won battle can raise such a character's level and stats to nonsense that
stays in the save.
While it runs the Extras tab shows "New Game+ (cycle 2)" (the game's own
count of cleared games, which also opens the vending machines' extra lines).
The randomizer (Extras) shuffles what the treasure boxes hold, what the
shops sell (within one chapter of where it was sold; everything that was
for sale is still sold somewhere), the prices (+-10, 25 or 50 %), what
enemies drop and which enemy groups random encounters bring: whole groups
change places, within the chapter, with nearby chapters too (some fights
are far harder), or "Groups of similar strength": from every chapter, but
only where the group that was there was about as strong. "Box colours"
(part of no preset) shuffles the treasure boxes of each colour by
themselves, so the colour still tells what is inside. If you ask
for it ("Weapon stats", part of no preset) also the power, armor, shield
and speed of the main weapons: shuffled among a character's weapons, or
every value within +-25 or 50 % (the starting weapons keep theirs, or
change by at most 10 %). In the same way "Sub weapon values" varies the
Weapon Energy cost, power and amounts of the sub weapons and "Force Metal
values" the Erosion and amounts of the Force Metals, whose names follow
("Power +5" becomes "Power +6"); recipes stay as they are, and nobody
starts in a Force Metal Hazard. "Starting equipment" (part of no preset)
gives X at the start and the others when they join another weapon, other
sub weapons and Force Metals: of similar strength (as many as originally, so
X, Zero, Cinnamon and Axl have no Force Metals), or anything they can equip
(the start can then be far easier or harder). The original starting
weapon, and the original Force Metals found nowhere else, are in the stock;
equipment carried into a New Game+ stays. "Enemy weaknesses" (part of no
preset) changes what the enemies take from fire, water and thunder: every
enemy keeps its values but on other elements, or enemies of similar level
swap them as well. The colour of an enemy is no hint any more; the Analyzer,
the enemy information in battles and the lexicon show the new values. Version
0.4.0 continues a game with other enemy weaknesses, and 0.3.0 one with similar
strength, box colours or starting equipment, as the original game, and a save
made there is no longer randomized. The randomizer applies to the
NEXT new game (New Game or New Game+ from the title), from a seed (empty: a
new one every game) or a shared code such as MMXCMR1-0000D-W000C-1SK (Copy
/ Paste in the section; a code for a whole run: see Sharing a run). A
randomized game stays randomized in its saves;
every other game, the title and a boss rush are the original. Key items,
the GBA radar's hidden treasures, the collectibles, story items, the
bosses' drops and the boss and event battles stay as they are (a few
scripted fights that roll their enemies from the area's random encounters
get the shuffled groups too).
Achievements count as always; the enemy lexicon marks randomized drops.
The spoiler log is save\randomizer\<flags>.txt, such as
MMXCMR1-0000D-W000C-1SK.txt (also "Show spoiler log" in the section); keep
save\randomizer\saves.txt with your saves. Enemy strength, EXP and zenny:
Gameplay, Difficulty.

Sharing a run
-------------
Every game that is randomized or began with a challenge rule has a run code,
such as MMXCMRUN1-080M0-GCCG (Solo battles with Zero and Ironman). It holds
all that the run started with: the randomizer (seed and options) or none, the
challenge rules and the fighter, New Game or New Game+ with its choice for the
enemies, the difficulty and the encounter rate. You find it in the settings
menu, Extras, Randomizer ("This run", with a button to copy it), on the Extras
pages Challenges and Randomizer of the field menu and in the spoiler log.
What you change during the run does not change the code.
To play the run of a code: paste it into the same section ("Flags or run
code": Paste, or type it and press Use), or write it into settings.ini
(run_code=). The next New Game (or New Game+, if the code is for one) opens
the Challenges window with everything chosen; Start begins the run. If the
code asks for another difficulty or encounter rate than you have, an orange
line says so, and Start sets them: they are your settings then, for your other
saves too. The same goes for the enemies of a New Game+: their line is orange
if the code's choice is not yours. If you change something in the window, your
run gets a code of its own. X in the window or "Remove the code" takes the
code out; until then it stays chosen for the next new game as well.
A mistyped code, one of a newer version, or one for a New Game+ in a New
Game (and the other way round) is refused with the reason, and nothing of it
is used. Upper and lower case, spaces and dashes do not matter, and O, I and L
are read as 0, 1 and 1 (in the game's font a 1 looks like an I). A long code is
written small in the field menu, where 5 and S or 8 and B look much alike:
rather copy it in the settings menu.
What a New Game+ carries over and its level limit are not part of the code.
Levels, equipment and cycle come from each player's own cleared game, so
stronger enemies in a New Game+ are not equally strong for everyone with the
same code.
Keep save\runs\saves.txt with your saves. Version 0.4.0 and older do not know
run codes. The code of a run begun there leaves out what its saves do not
tell: the difficulty, the encounter rate and the enemies of a New Game+.

Challenge runs
--------------
After New Game on the title screen (also a New Game+) a window "Challenges"
lets you choose rules for the new playthrough; all are off, so A on Start
(or START) begins the game as always and B goes back to the title (A or
Left/Right switch the rule under the cursor; on Solo battles Left/Right
also choose who fights). Before a New Game+ its first line, "Carry over",
chooses what comes along, the second, "Enemies", how strong the enemies
are; the line above Start tells
what the randomizer does with this new game (off, or its preset and code):
- No items in battle: the battle menu's Item is grey.
- No Sub Tanks: Sub Tank is grey in battle, the field menu's Sub Tank page
  only buzzes.
- No Hyper Mode: Hyper Mode is grey in battle (its Cooldown stays).
- No running: Run is grey, as in a boss battle ("Cannot run from this
  battle").
- No shop purchases: Buy and the weapon trade-in only buzz; selling works.
- No Force Metals: the Force Metal page puts none on (taking one off
  works); characters who join (and a New Game+ party) start without theirs,
  they wait in the stock.
- Solo battles: only the first of the party fights (Formation in the field
  menu chooses who); three story battles keep their own lineup. Or choose
  one of the seven characters with Left/Right: they are in the party from
  the start, at a level that fits the beginning (1 to 5; a New Game+ keeps
  the carried one), and fight every battle of the playthrough alone, also
  before the story brings them and after it takes them away. In the three
  story battles with their own lineup Zero or Spider fights beside them. In
  the field and in the cut scenes the original characters walk and talk as
  always. Weapon shops have something for the character from the first one
  on (in the original only once the story has brought them): some weapons
  are on sale earlier and cheaper (so a later chapter may have nothing new
  for the character), and Spider finds one of the four Aces or the Joker in
  each of the chapters 6 to 10, about as powerful as Mega Man X's weapons
  there. These powers and prices belong to this run only.
  Version 0.3.0 does not know the choice: there the first
  of the party fights, and once it saves a challenge run the choice is lost
  in all saves of the folder.
- No random battles: none starts while you walk; the story's battles do.
- Ironman: the first lost battle ends the rule. Retry is grey then, Load
  and Game Over work as always. Your saves stay as they are and go on
  without this rule, also older ones of the same run (the Extras page says
  "Lost"); the other rules stay. The one story battle that goes on after a
  defeat (Scarface, chapter 9) does not count.
- No EXP: battles give no EXP, everybody keeps the level they start or join
  with (a New Game+ keeps the carried levels). Only for experts: Mega Man X
  stays at level 1 in a first playthrough. We have not played it to the
  end; with Solo battles on as well it can become impossible.
Solo battles and No random battles fix a setting (Fighters, Encounters) while they are on: its
row shows the value in force and cannot be changed; your own setting comes
back when the rule is switched off (or in any other game).
Each rule blocks the action the way the game blocks things (a grey entry,
the buzzer), also through the Z button's shortcut, and never punishes you
afterwards; no story battle needs a blocked action. Auto battle never uses
a blocked action either, so it keeps the rules too. The rules stay with the
playthrough: its memory card saves, quick saves, the autosave and the save
slots of the Extras book keep them (keep save\challenges\saves.txt with
your saves); any other game has none.
The field menu's Extras page "Challenges" shows them; A switches a rule off
for the rest of the run (it shows "Switched off" from then on), but a rule
can never be switched on later. Hints and markers, Challenges: OFF (or
challenge_select=off) starts New Game at once, as in the original.
Badges: clearing the game (after the ending and the staff roll) earns a
badge for every rule still on, one more for three or more rules at once,
and with Solo battles one for the character you chose. A run in which a
cheat was on or the settings were easier than Normal at any time earns none
(easier: enemy life energy or damage below 100 %, EXP or zenny above 100 %,
or random encounters below 100 %); so does a New Game+ from a save made with
a cheat. With the rule No random battles the encounter setting never counts
against the run, with No EXP the EXP setting. If you switch such a rule off
with random encounters below 100 % or EXP above 100 %, set the value to
100 % before you close the menu. A boss rush has no rules.
Badges stay for good, with their date
(save\challenges\badges.json); the Extras page shows them (X switches
between the run's rules and the badges). Versions up to 0.4.0 do not know
Ironman, No EXP and the badges of the characters: a run loaded there goes on
without the two rules, and what such a version writes to the two files no
longer has them (nor its achievements.json the new achievements): play an
older version in a folder of its own. Discord shows "Challenge (N
rules)" while such a run is played.

Extras in the field menu
------------------------
The field menu (Y) has one more entry at the end of its list: Extras
("Bonus" in French). It opens pages of the port inside the game's own menu,
in the game's windows, font and language: L and R turn the pages, B goes
back to the list (from an area's pickups in the checklist, an enemy's
details or the randomizer's spoilers first a step back), Y closes the menu
(on Equipment sets Y stores a set, on Save slots Y saves); the page last
shown opens again. The pages, in the book's order:
- Next objective: the chapter, the place and the next step of the story in
  a sentence or two, never more than the next step. The same window shows
  for a few seconds after you load a save (load_recap=on; A or B closes
  it; Hints and markers switches it off).
- Save slots: ten save slots under the quick save and the autosave (those
  two only load), each with the chapter, the place, the play time, the
  date and a picture of the scene it was saved in. Y saves into a slot
  (asks before it replaces a save), A loads and X deletes (both ask first;
  A: yes, B: no). Saving and loading follow the rules of F5 and F9: where
  those are refused the page buzzes and says why. Files:
  save\quick\slot1.sav .. slot10.sav with a .png each.
- More options: battle speed, text speed, enemy info, more time for Action
  Triggers ("Trigger time"), walking speed, random encounters and
  difficulty (the same settings as in F1), the number of
  fighters and Spider after chapter 6 (only here), in a New Game+ also its
  enemies and level limit, in the look of the game's Options page: Up/Down
  choose, Left/Right change; saved to settings.ini when you leave the page. A
  custom difficulty's four values are shown in grey and set in F1. Easier than
  Normal, the difficulty's help line says that no boss achievements unlock.
- Auto battle: its mode and its boss battles row, like the page before.
  Auto battle (for levelling; Attack by default): in a battle, push the C
  stick (any direction) to turn it on, push it again to take over. While
  it is on, the party fights by itself with the presses a player would
  make: Attack = every fighter attacks the enemy under the game's cursor
  with its main weapon; Repeat = every fighter repeats the last command
  you gave it in the battle (same enemy while it lives, same sub weapons
  whenever the Weapon Energy suffices), else attacks. It never uses items,
  Hyper Mode, Action Triggers or Final Strikes. It stays on from battle to
  battle (the title screen and loading a save turn it off) and pauses
  while a fighter has less than 30 % of its life energy, and in boss
  battles (Boss battles: Continue lets it fight them). A small "AUTO" badge
  under the command window shows the mode or why it paused.
- Hints and markers: the dispatch notice, the load recap and the chest
  markers (chest_markers=on: every unopened treasure chest of the area
  shows on the field minimap as a diamond in its colour, blue, green,
  pink or yellow, and goes once opened; the game itself marks them only
  with a small cyan square, like an open door; hidden items stay for the
  Treasure Radar), the same way.
- Challenges: in a challenge run each rule ON, OFF, Switched off or Lost,
  what the run can still earn and the run's code; A asks "Switch it off for
  this run?" (A yes, X no); X shows the badges (earned with their date, the others
  grey; the last bar has the seven characters of Solo battles, Up/Down
  scroll). Outside a run only the badges and how to start one.
- Checklist: every treasure chest and hidden item (Treasure Radar), per
  place and area with opened / total and the totals for the whole game.
  Places you have not been to yet share one "???" row, areas you have not
  been to are "???" without a count. Up/Down choose, Left/Right jump
  between places, A shows a visited area's pickups: opened ones with item
  and amount, unopened ones as "???"; B goes back to the areas.
- Equipment sets: three sets per party member of the main weapon, the X
  and Y sub weapons and the Force Metals. Left/Right choose the character,
  Up/Down the row (Current, Set 1..3); the right half shows the row's
  equipment, grey what cannot be put on now. Y stores what is on now
  (replacing a set asks first), A puts the set on with the game's rules
  (items sold or worn by another character are skipped: "2 items
  missing", and their slots keep what is on), X clears it (asks first).
  "Immunity 11 > 9" is the game's erosion check for those Force Metals
  (orange: they would overload). The sets are kept with your saves in
  save\equipsets\saves.txt (keep it with them); loading a save brings back
  the sets it was made with.
- Statistics: time played, battles, enemies and bosses defeated, Action
  Triggers, zenny earned and spent, Force Metals found, distance walked.
- Chapters and records: time per chapter, achievements unlocked (of 63),
  the fastest boss victory, games cleared.
- Dispatched units: the Mettaur dispatch (below), from chapter 4 on; X calls
  the units back at once.
- Force Metal recipes: every recipe of the Force Metal Generator, showing
  no more than the generator itself does (from when it is in the field
  menu): unknown names as "???", the required level, the energy used and
  in stock, ingredients in stock / needed, refined before (a star), ready
  now, and the description or the game's hint how to get the recipe.
  Up/Down choose, Left/Right jump 8, X filters: all, known, ready.
- Enemy lexicon: the enemy lexicon (above) in the game's names: every
  enemy by number, "???" until met, then its name and how often you met
  and defeated it. Up/Down choose, Left/Right jump 7, X filters (all, met,
  defeated), A opens the enemy: level, life energy, fire / water / thunder
  (orange weak, cyan resists, grey immune, green absorbs), status
  immunities, drops and steals with their chances, only once you defeated
  it (before that its name, counts and "???"). Up/Down there step through
  the enemies met, B goes back to the list. At the bottom: met and
  defeated of all 115.
- Achievements: the 63 achievements (Extras tab in F1) in English, French
  or German: the date once unlocked, otherwise "Locked" or the count so
  far ("9 / 100"); the description of the one under the cursor below the
  list. Boss names and hidden achievements show only once unlocked.
  Up/Down choose, Left/Right jump 6, X filters (all, unlocked, locked).
  Orange: easier than Normal, these cannot unlock now.
- Randomizer (only while the game in play is randomized): the run's code, the
  seed and preset, the options, and how many shuffled treasure boxes are
  open. X asks "Show spoilers?"; A then lists the boxes you opened with
  what each held and what it holds in the original game (B goes back).
  Nothing you have not found is shown.
Gameplay, "Extras in the field menu" (pause_menu_extras=off) gives the
original menu back.

Mettaur dispatch timers
-----------------------
The Game tab (F1) lists the eight Mettaur dispatch destinations (from
chapter 4 on, the dispatch center at the Hunter Base) with the game's own
names: Locked ("???"), Available, Away with the time left (h:mm:ss),
Back or Explored, and the units sent. The times count the game's own clock
(the play time of its pause menu): they stop while the game is paused and
run faster with fast-forward or a higher battle speed. When a time is over
the tab says "Back: open the dispatch menu at the Hunter Base" (the game
ends a dispatch only there) and a short notice shows while you play
(dispatch_notify=0 turns it off). Names in English or the game's language:
dispatch_names. What the units bring back is decided when they leave and is
not shown, but the time is part of that roll: each unit that fails adds 5,
3 or 1 minutes (slot 1, 2 or 3), so a longer time than usual for the same
team and destination hints at failed units; items, zenny and level gains
stay hidden. "Units return now" ends the wait of every dispatch on its way
(while Mega Man X walks freely in the field): it is back the next time you
open the dispatch menu. This is no cheat (in 0.1.0 it was one): what the
units bring back does not change.
The same list, in the game's windows, font and language, is the eleventh
page (before the Force Metal recipes) of the field menu's Extras entry: each
destination's state (Deployable, Deployed with the time left, Returned,
Explored, "???" while locked); the time keeps counting while that menu is
open, and X calls the units back at once there. The units sent are named in
the Game tab only.

Cheats
------
Settings menu, Cheats: the port's own cheats. Battle switches: invincible
party (no damage, no instant death), damage to enemies 2x / 4x / 10x or
one-hit kills, Weapon Energy always 100 %, unlimited Hyper Mode, immune to
status effects, escape always works (not from story and boss battles), no
Force Metal overload penalty. Rewards: EXP, zenny and Force Metal Energy of
a battle 2x / 5x / 10x, enemies always drop their items, stealing always
works. Story bosses still end their fights the way the story wants. Other
switches: sub tanks always
full, and "Controller 2 debug" (the
developers' test inputs left in the game, which the released game never
reads; on: controller 2 reaches them, e.g. L held in battle: every hit takes
75 % of the target's life energy; they can break a save). Buttons (one-shot,
only while Mega Man X walks freely in the field; those that change your
game ask first): full heal, party level +1 / +10 / to the limit (99, or a
New Game+'s level limit, where +1 can give more levels if the EXP is there
already), 10 full sub tanks, 9,999,999 zenny or Force Metal Energy, all
items, Force Metals, weapons and sub weapons (key items are never touched).
A button that finds nothing to change does not count as a cheat used.
While any cheat is on, and in a game where one was on or used until you
load a save made without a cheat or start a new game with every cheat off,
achievements do not unlock and their statistics do not count; the boss
rush keeps no best times, and a challenge run in which one was on or used
earns no badges. The walking speed (Gameplay) and calling the dispatches
back (Game) were cheats in 0.1.0 and are none any more; saves they marked
there keep the mark. A save made after a cheat keeps what it changed
and the mark (save\cheat_saves.txt): loading it, a boss rush or a New
Game+ from it counts as a game with a cheat. Keep a copy of the save folder
or save to another slot first.
The folder cheats (Action Replay and Gecko code files of earlier versions)
is not read any more; you can delete it.

Saves, screenshots and logs
---------------------------
Memory card saves are files in save\cardA\ next to the executable, the
quick save, the autosave and the ten save slots in save\quick\,
achievements, the enemy lexicon and boss rush times in save\achievements.json, save\lexicon.json and
save\bossrush.json.
Screenshots (F12) go to the folder screenshots next to the executable as
MMXCM_PC_<date>_<time>.png (another folder can be chosen in the settings
menu, Gameplay). The log is mmxcm.log; if the game ever stops with an
error, that file has the details (MMXCM_PC.pdb next to the executable makes
them readable) - please include it in a bug report. The next start keeps
it as mmxcm.previous.log. Most crashes, and a freeze of 5 seconds or more,
also write mmxcm_crash.dmp and mmxcm_crash.log (the log up to that moment):
please include both files too.

Legal
-----
Mega Man X Command Mission is (c) Capcom. MMXCM_PC is a fan project, not
affiliated with or endorsed by Capcom or Nintendo. It contains no game data
(no disc files, graphics, sound, text or movies): the game logic is C++
reconstructed from an analysis of the original program, and everything else
is read from your own copy of the game. MMXCM_PC's own code is under the MIT
license (LICENSE.txt), which gives no rights to the game itself. Third-party
licenses: THIRD_PARTY_NOTICES.txt (the source of libusb, which is under the
LGPL, is in third_party_source).
