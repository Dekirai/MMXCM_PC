# Manual

Everything the PC version adds or lets you change, for looking things up. If
you just want to play, the [README](../README.md) is enough.

There are two menus:

- **The settings menu** opens with F1, or with the Back button of a controller
  (View on Xbox, Share or Create on PlayStation, Minus on Nintendo controllers).
  It pauses the game and saves your changes when you close it.
- **The field menu's Extras** is a book of pages inside the game's own menu (Y
  in the field, last entry; "Bonus" in French). L and R turn the pages.

Buttons are called by their GameCube names here (A, B, X, Y, Z, L, R, Start);
[Controls](#controls) says where they are on your device. All settings are
stored in `settings.ini` next to `MMXCM_PC.exe`, where every line is explained.

Out of the box the game plays like the original. What the port shows in addition
(the entry Extras, the chest markers on the minimap, the next step of the story
after loading, the Challenges window after New Game) can be switched off: see
[Extras in the field menu](#extras-in-the-field-menu).

## Contents

- [The game data](#the-game-data)
- [Controls](#controls): [controllers](#controllers),
  [changing the controls](#changing-the-controls),
  [button prompts](#button-prompts),
  [light bar, adaptive triggers and trigger rumble](#light-bar-adaptive-triggers-and-trigger-rumble)
- [The settings menu](#the-settings-menu)
- [Graphics](#graphics): [widescreen](#widescreen),
  [frame interpolation](#frame-interpolation), [shaders](#shaders),
  [HD font](#hd-font), [accessibility](#accessibility)
- [Sound](#sound): [music shuffle](#music-shuffle)
- [Gameplay options](#gameplay-options): [speed](#speed),
  [enemy info](#enemy-info), [difficulty](#difficulty),
  [party options](#party-options), [other options](#other-options)
- [Extras in the field menu](#extras-in-the-field-menu)
- [Auto battle](#auto-battle)
- [Quick save, autosave and save slots](#quick-save-autosave-and-save-slots)
- [Achievements and statistics](#achievements-and-statistics)
- [Enemy lexicon](#enemy-lexicon)
- [Dispatch timers](#dispatch-timers) and [Sky Room films](#sky-room-films)
- [The EXP bonus of boss battles](#the-exp-bonus-of-boss-battles)
- [Boss rush](#boss-rush)
- [New Game+](#new-game)
- [Randomizer](#randomizer)
- [Run codes](#run-codes)
- [Challenge runs](#challenge-runs)
- [Cheats](#cheats)
- [Treasure radar](#treasure-radar)
- [Music packs](#music-packs)
- [Replacement sounds](#replacement-sounds)
- [Texture packs](#texture-packs)
- [Photo mode](#photo-mode)
- [Screenshots](#screenshots)
- [Discord](#discord)
- [Files and folders](#files-and-folders)
- [Saves and older versions](#saves-and-older-versions)
- [If something goes wrong](#if-something-goes-wrong)

## The game data

The first start asks for a disc image of the PAL release (game ID `GXRP08`),
extracts it into the folder `GameData` next to `MMXCM_PC.exe` (about 1.4 GB) and
remembers that folder. The image is not needed after that. These formats are
read directly: `.iso`, `.gcm`, Dolphin's `.rvz` and `.wia`, `.gcz`, `.ciso` and
NKit images. Wii images and `.wbfs` files hold other games.

If you already have an extracted copy (Dolphin: right-click the game,
Properties, Filesystem, Extract Entire Disc), name its folder in
`settings.ini`:

```ini
path=D:\Games\MMXCM - Extracted
```

## Controls

| GameCube | Keyboard | Controller | GameCube controller |
| --- | --- | --- | --- |
| Control stick | W A S D or arrow keys | Left stick | Control stick |
| C stick | T F G H | Right stick | C stick |
| A | Enter, Space or K | Bottom button (A, Cross) | A |
| B | Backspace or L | Right button (B, Circle) | B |
| X | J | Left button (X, Square) | X |
| Y | I | Top button (Y, Triangle) | Y |
| Start | Escape | Start | Start |
| L / R | Q / E | Left / right trigger | L / R |
| Z | Z | Right shoulder | Z |
| D-pad | Numpad 8 / 2 / 4 / 6 | D-pad | D-pad |
| Radar A / B / L / R | Numpad 3 / 1 / 7 / 9 | Hold Back, then bottom / right button / left / right shoulder or trigger | |

| Key | What it does |
| --- | --- |
| F1 | Settings menu (controller: Back; GameCube controller: hold Z, then Start, for a second) |
| F5 / F9 | Quick save / quick load |
| F10 | Photo mode (controller: both stick clicks together) |
| F11 or Alt+Enter | Fullscreen |
| F12 | Screenshot |
| Tab (hold) | Fast-forward |
| Pause | Pause |

Everything can be changed in F1, Controls, except F1, Back, Z + Start and
Alt+Enter. All of these but fullscreen can also have a controller button, for
example fast-forward on a stick click: see
[Hotkeys on a controller](#hotkeys-on-a-controller).

### Leaving the game

"Exit game" is on the title screen, in the field menu (Extras, first page) and at
the bottom of F1. It asks first and works with a controller. In a running game the
question also says how long ago you last saved. Closing the window and Alt+F4 quit
without a question, so save first. A save to the memory card that has begun is
always finished.

### Controllers

Recognised automatically: Xbox 360 / One / Series, DualShock 4, DualSense,
Switch Pro, Switch 2 Pro (USB cable), Wii U Pro (Bluetooth) and GameCube
controllers (official adapter, Mayflash adapter, Switch 2 GameCube controller).
Most others work as well.

- The controller you used last is player 1's. "Controller for player 1" (F1,
  Controls, Gamepad) keeps one for good.
- **Nintendo controllers** go by position by default: the bottom button is the
  GameCube A. "Nintendo controllers: Buttons by label" makes the button printed
  A the A button.
- **GameCube controllers** have bindings of their own, exactly as printed, with
  analog L and R and their click.
- The Switch 2 Pro Controller and the GameCube adapters need `libusb-1.0.dll`
  next to `MMXCM_PC.exe` (it is in the download). The official adapter and
  Mayflash adapters in "Wii U" mode also need the WinUSB driver, installed with
  [Zadig](https://zadig.akeo.ie/) as for Dolphin. Only one program can use an
  adapter at a time, so close Dolphin while you play.

### Changing the controls

F1, Controls has the pages Keyboard, Gamepad and Hotkeys. Click a slot, then
press the key or button within five seconds. An input that is bound to two
things is shown in orange.

- Keyboard: up to three keys for each GameCube input, and a walk key that tilts
  the control stick halfway while it is held.
- Gamepad: up to two inputs for each button (a trigger or a stick direction
  works too), which stick or the D-pad moves the control stick and the C stick,
  Xbox or GameCube button positions, a stick deadzone (for a worn stick that no
  longer rests in its middle; it counts in photo mode as well), and rumble with its
  strength. "Bindings for" switches between standard and GameCube controllers.
- Hotkeys: the keys of the second table above, a controller button for them, and
  the camera speeds of [photo mode](#photo-mode).

### Hotkeys on a controller

The last column of F1, Controls, Hotkeys takes one controller button (or trigger,
or stick direction) each for fast-forward, screenshot, pause, quick save, quick
load and photo mode. All are empty at first. Fullscreen has none: with a
controller, use "Display mode" in F1, Graphics.

- **Free buttons**: the game does not use the stick clicks (L3 and R3) or the left
  shoulder button. A button that the game uses as well does both and is shown in
  orange.
- **Fast-forward** follows "Fast-forward key" in F1, Gameplay: hold the button, or
  press it once for on and once more for off. With both the key and the button
  held, it ends when both are released.
- **Photo mode**: as soon as L3 or R3 is a hotkey, both stick clicks together no
  longer open photo mode. Give it a button of its own, or use F10. B always goes
  back to the game. The button itself does too, unless the camera uses it: the
  left shoulder, for example, opens photo mode and then rolls the camera.
- **GameCube controllers** have buttons of their own ("Controller buttons for"
  switches the column). They have no stick clicks, and the game uses every button.
  But the control stick does everything the D-pad does: clear a D-pad direction on
  the Gamepad page, and it is free for a hotkey. ZL, C and Capture of the Switch 2
  GameCube controller are free as well.
- Back (and Z + Start on a GameCube controller) stays with the settings menu.
  While that menu is open, the buttons only work the menu. While you hold the GBA
  radar's layer button, the radar's buttons are no hotkeys.

### Button prompts

The button images in texts, battles, menus and on the help pages change to the
controller or the keyboard you used last, and they follow your own bindings.
"Button prompts" (F1, Controls, Gamepad) fixes them to one kind; "GameCube
(original)" keeps the game's own images.

### Light bar, adaptive triggers and trigger rumble

Player 1's controller can do a little more than a GameCube controller could.
Each part is on by default and can be switched off in F1, Controls, Gamepad.

- **Light bar** (DualSense, DualShock 4): the colour of the character whose turn
  it is, in the field that of the leader. It turns gold in Hyper Mode and
  flashes red when life energy is low.
- **Adaptive triggers** (DualSense): in battle R (Action Trigger) pulls like a
  gun's trigger while there is enough Weapon Energy and is stiff otherwise, and
  L (change party members) resists softly. In the field L and R click. The
  triggers also pulse when an Action Trigger or a Hyper Mode starts.
- **Trigger rumble** (Xbox One / Series): the motors in the triggers pulse at
  the same moments.

## The settings menu

F1, Esc, Back or B closes it. Rest the mouse on a row to read what it does.

With a controller: LB / RB change the tab, the D-pad moves through the rows and
scrolls where there is only text, and both sticks scroll, faster the further you
tilt them. If a stick is already tilted when you open the menu or use another
control, let it return to the centre before scrolling. A long list (the enemy
lexicon, the randomizer's spoiler log) scrolls
once the D-pad has reached it; B leaves it again. In the lexicon A goes into the
list. The line at the bottom names the buttons of your controller.

| Tab | What is in it |
| --- | --- |
| Graphics | [Display, picture, texture packs, accessibility](#graphics) |
| Audio | [Volumes, music shuffle, replacement music and sounds](#sound) |
| Controls | [Keys, buttons, hotkeys, controller options](#changing-the-controls) |
| Gameplay | [Difficulty, speed, enemy info, fast-forward](#gameplay-options), [quick save](#quick-save-autosave-and-save-slots), [radar](#treasure-radar), pause, [screenshots](#screenshots), on-screen display, language, [Discord](#discord) |
| Extras | [Achievements, statistics](#achievements-and-statistics), [enemy lexicon](#enemy-lexicon), [boss rush](#boss-rush), [New Game+](#new-game), [randomizer](#randomizer) |
| Game | [The dispatches of the running game](#dispatch-timers) |
| Cheats | [Cheats](#cheats) |
| About | Version, graphics card, buttons that open the folders, the current controls |

"Reset tab" sets the tab you see to its defaults, "Reset all..." everything.

## Graphics

- **Display mode**: windowed, borderless or exclusive fullscreen. A change of the
  mode has to be confirmed within 15 seconds, or the old one comes back.
- **VSync**: off, on or adaptive. On a display below 60 Hz the game runs slower
  with it.
- **Internal resolution**: 1x (the original) to 8x. It is switched with Apply, or
  when the menu closes.
- **Anti-aliasing (MSAA)**: smooths the edges of the 3D models. High internal
  resolutions leave less room for it; the menu says why a level is missing.
  For smoother textures and leaves as well, choose an internal resolution larger
  than your window and the screen filter "Area".
- **Aspect ratio** and **Widescreen HUD**: see [Widescreen](#widescreen).
- **Picture scaling**: keep the shape, stretch to the window, or whole multiples
  only.
- **Screen filter**, **brightness** and **gamma** act on the window only, never on
  screenshots.
- **Anisotropic filtering**: sharper floors and walls at a slant.
- **Console display filter**: the slightly soft picture of a console on a TV. Off
  by default.
- **HD texture pack** and **Dump textures**: see [Texture packs](#texture-packs).
- **Prepare shaders**: see [Shaders](#shaders).

### Widescreen

The widescreen aspect ratios show more of the 3D scene at the sides instead of
stretching it: 16:9, 21:9, 32:9, or the shape of your window. Menus, texts,
movies and title cards stay 4:3 in the centre. The game itself does not notice,
so saves and gameplay are the same.

The sides show what the 4:3 picture hid. Now and then you will see actors
waiting for their entrance in a cut scene, or the edge of a room.

"Widescreen HUD" places the battle panels, the turn order bar, the area name and
the field minimap:

- **Centred (4:3)**: where they are on the console.
- **At the screen edges**: moved out to the edges of the wide picture.
- **At the 16:9 edges**: moved out as far as the edges of a 16:9 picture, which
  keeps them in view on very wide displays.

A wide picture needs more video memory, so fewer anti-aliasing levels are on
offer at high internal resolutions, and 32:9 is not available with the highest
ones. To try 21:9 on a normal display, choose the window size 1720 x 720.

### Frame interpolation

For displays faster than 60 Hz. The game runs at 60 pictures a second; with this
option the window shows in-between pictures, so the camera and the characters
move more smoothly. "Interpolation rate" follows the display or uses 120, 144 or
240. The game itself plays exactly as before.

- The picture comes up to one frame later than without it. While Action Triggers
  and Final Strikes read your timed presses, the newest frame is shown at once
  instead; the row "Action Triggers" can switch that off.
- It looks best with VSync on. On a PC that is too slow for it, pictures are left
  out; the game keeps its speed.
- Movies, fast-forward and some effects keep the game's own pictures.

### Shaders

Shaders are small programs for the graphics card. The driver has to translate each
one once, and that can hold up the picture for a moment. With "Prepare shaders"
(on by default) the ones the game uses are translated in the background as soon as
it starts, and the menu shows how many are ready. They are kept in
`shader_cache.bin` next to `MMXCM_PC.exe`, so the next start has them at once.

- You can take `shader_cache.bin` along to a new version of the port: copy it next
  to the new `MMXCM_PC.exe`. What the new version changed is prepared again.
- After an update of the graphics driver, or with another graphics card, the
  shaders are prepared again by themselves.
- Texture packs need no shaders of their own. The same file serves with and
  without a pack, and with every internal resolution and aspect ratio.
- Anti-aliasing and frame interpolation need further shaders. They are prepared
  when you switch them on and kept in the same file.

### HD font

Redraws the game's font at the internal resolution, so texts are sharp from 2x
on. Letters, colours and sizes stay the same. A texture pack with a font of its
own wins, unless you choose "On, over a pack's font".

### Accessibility

The last section of the Graphics tab:

- **Colour vision filter** with its strength, for protanopia, deuteranopia and
  tritanopia: shifts colours that look alike into ones that can be told apart.
- **Menu size**: the settings menu and the notices at 100 to 200 %.
- **Reduced flashing**: the full-screen flashes of the game brighten the picture
  only slowly, so sudden ones stay dim. Flashes of effects on characters stay.
- **Action Trigger time** (1.5x or 2x): more time for the timed presses of Action
  Triggers and Final Strikes. The time bar runs down more slowly while the game
  waits for your next press, and Marino's reels turn more slowly. It helps slow
  presses; the best possible result stays the original one. X's charge and
  Spider's cards have no time limit, so nothing changes there. The
  [boss rush](#boss-rush) keeps no best times with it on. It is on the field
  menu's page More options too ("Trigger time").

## Sound

The Audio tab has the master volume and one volume each for music, sound
effects, voices and movies. The sound can be muted while the window is in the
background and during fast-forward. For your own files see
[Music packs](#music-packs) and [Replacement sounds](#replacement-sounds).

### Music shuffle

Switch on Shuffle music under F1, Audio to change the music in areas, normal
battles and boss battles. Areas get the songs of other areas or one of two songs
from cut scenes. Battles get other battle songs or a character's theme. The save
and load screens and the dispatch desk draw from a separate group of short
loops. No song is drawn twice.

- A place keeps its song, also after a restart of the game, until you press
  Shuffle again. Then every place gets another song.
- A song belongs to the original one: areas that share a song in the game share
  the new one too, and a boss brings his song along, also in the boss rush and
  where the randomizer has moved him.
- Cut scenes, the title screen, the chapter titles, results, the escape in
  chapter 2, game over, the staff roll and the Sky Room's music list keep
  the original music.
- You can switch it on and off at any time: the song that plays fades out and the
  other one starts.
- With a [music pack](#music-packs) you hear your file for the song that was
  drawn.

It only changes what you hear. It is not part of the randomizer, of a save or of
a code. The number behind "Drawing" is `music_shuffle_seed` in `settings.ini`:
with the same number another PC draws the same songs.

## Gameplay options

Most of these are in F1, Gameplay, and also on the field menu's page More
options.

### Speed

- **Battle speed** (1.5x, 2x, 3x): battles run faster, from the encounter to the
  results. The timed presses of Action Triggers and Final Strikes stay at normal
  speed, so they are as hard as ever. Holding a direction in a battle menu
  repeats faster, and the sound plays faster and higher. 2x and 3x need a fast
  processor; a slower PC goes as fast as it can.
- **Text speed**: "Normal" is the game's own option, "Fast" writes quicker,
  "Instant" shows the whole page at once. You still turn the pages yourself.
- **Walking speed** (1.5x, 2x): X walks and runs faster in the field; the dash
  stays. Random battles come after the same distance. Where a faster walk would
  beat a countdown, a guard or an alarm, the original speed holds. This is on
  purpose: a short notice says so once per visit, and the row in F1 "1x here".
- **Fast-forward**: held or toggled, unlimited or at 2x to 4x. It speeds up
  everything. Unlimited skips parts of the sound. It can have a
  [controller button](#hotkeys-on-a-controller).

None of them counts as a cheat.

### Enemy info

A small bar with the life energy under the enemy you aim at, or under all
enemies ("Enemy info for"). "Life energy and weak points" adds the elements that
deal more or less damage, but only for kinds of enemies you have defeated
before; the others show "???".

### Difficulty

- **Random encounters**: from off to 200 % of the original rate. Story and boss
  battles always come.
- **Difficulty**: Easy, Normal (the original), Hard, or Custom with your own four
  values.

| | Enemy life energy | Damage enemies deal | EXP | Zenny |
| --- | --- | --- | --- | --- |
| Easy | 75 % | 50 % | 150 % | 150 % |
| Normal | 100 % | 100 % | 100 % | 100 % |
| Hard | 150 % | 150 % | 100 % | 100 % |
| Custom | 25 to 400 % | 25 to 400 % | 0 to 500 % | 0 to 500 % |

Custom's sliders are in F1, Gameplay, and move in steps of 5 %; Ctrl+click types
any value, and the button beside each goes back to 100 %.

The enemies' life energy changes with the next battle, the rest at once. Fights
easier than the original unlock no boss feats
([Achievements](#achievements-and-statistics)), and settings that are too easy
cost a challenge run its badges ([Challenge runs](#challenge-runs)). With Custom,
the tooltips of the four sliders in F1 say whether your values keep the badges.

### Party options

These two are only on the field menu's page More options:

- **Fighters** (3, 2 or 1): how many of the party fight, from the next battle on.
  The first ones of the formation go. The others wait and get no EXP. There is
  no Rotation and no Final Strike with fewer than three. Three story battles keep
  the lineup the game forces, and the boss rush always fights with three. Seven Force
  Metal recipes that need a Final Strike ask for something else as long as fewer
  than three fight (the list is in [Challenge runs](#challenge-runs), "Recipes
  without a Final Strike").
- **Spider** (Leaves or Stays): in the original Spider leaves for good at the end
  of chapter 6. With Stays he is back as soon as X walks freely in chapter 7 or
  later, with his level and the equipment you still have, also in a save that is
  long past that point. The story's scenes do not know about it. Leaves takes him
  out again; his equipment goes back into the stock.

**Selling starting weapons** works in every run. On a shop's Sell page, a spare
starting weapon such as the X Buster is worth 1 zenny. Weapons that already
have a shop price keep it. You cannot sell what someone is wearing. While a
character is away, the shop keeps one copy of their first weapon for them if
you still have it. Keep a weapon without an element for enemies that absorb
elemental attacks.

### Other options

- **Pause**: the pause key stops the game anywhere. The game can also pause by
  itself while its window is in the background.
- **On-screen display**: the frame rate, notifications, hiding the mouse cursor,
  and remembering the window's size and place.
- **Language**: English, German or French, from the next start on.
- **Console loading times**: loading takes as long as on the GameCube. Off by
  default, from the next start on.

## Extras in the field menu

Open the field menu (Y) and choose Extras at the end of the list. L and R turn
the pages, B goes back, and the book opens at the page you saw last. It is in
the language of the game. "Extras in the field menu" (F1, Gameplay) takes the
entry out.

| Page | What it is for |
| --- | --- |
| Next objective | Chapter, place and the next step of the story. It never tells more than the next step. The same window shows for a few seconds after loading a save. At the bottom: [Exit game](#leaving-the-game) |
| Save slots | [Ten save slots with pictures](#quick-save-autosave-and-save-slots) |
| More options | Battle speed, text speed, enemy info, trigger time, walking speed, encounters, difficulty and the [party options](#party-options); in a New Game+ also its enemies and its level limit |
| Auto battle | [Auto battle and what it does](#auto-battle) |
| Hints and markers | Switches the dispatch notice, the load recap, the chest markers and the Challenges window on or off |
| Challenges | The rules and badges of [challenge runs](#challenge-runs) |
| Checklist | Every treasure chest and hidden item, by place and area |
| Equipment sets | Three sets of equipment for each character |
| Statistics | What you have done so far |
| Chapters and records | Time in each chapter, fastest boss victory, games cleared |
| Dispatched units | [Which units are away, and for how long](#dispatch-timers) |
| Force Metal recipes | The recipes of the Force Metal Generator |
| Enemy lexicon | [The enemies you have met](#enemy-lexicon) |
| Achievements | [What is unlocked and what is left](#achievements-and-statistics) |
| Randomizer | Only in a [randomized game](#randomizer): its code, its options and the boxes opened |

Some of them in more detail:

- **Chest markers**: the field minimap marks every unopened treasure chest with a
  small diamond in the colour of the chest. Hidden items stay a matter for the
  [treasure radar](#treasure-radar).
- **Checklist**: areas you have not visited are "???" and share one row, so the
  list does not tell how many are left. A on an area lists its pickups: opened
  ones with what was in them, unopened ones as "???", hidden items marked
  "Radar". Nothing in the list can be missed for good.
- **Equipment sets**: a set holds the main weapon, the two sub weapons and the
  Force Metals. Left and Right choose the character, Y stores what is on now, A
  puts a set on, X clears it. What you have sold, or what someone else wears, is
  skipped. If the Force Metals of a set are too heavy for the character, the
  value is orange. Every save remembers its own sets.
- **Force Metal recipes**: tells as much as the generator's own list. Recipes you
  do not know yet show the game's hint. X filters the list: all, known, ready
  now.

## Auto battle

For gaining levels. In battle, push the C stick to switch it on, and push it
again to switch it off. It stays on from battle to battle until you switch it
off, load a save or go back to the title. Turning it off in the middle of a turn
hands that turn to you.

The field menu's page Auto battle chooses what it does:

- **Attack**: everybody attacks with the main weapon.
- **Repeat**: everybody repeats the last command you gave in this battle.
- **Off**: the C stick does nothing.

It never uses items or Hyper Mode and presses no Action Trigger and no Final
Strike. It waits while a fighter is low on life energy, and in boss battles
unless "Boss battles" says Continue. The small "AUTO" badge in the battle shows
what it is doing. It is no cheat.

## Quick save, autosave and save slots

Besides the save points, which save to the memory card, there are twelve places
of the port's own: the quick save, the autosave, and ten save slots on the field
menu's page Save slots. They never touch the memory card.

- **F5** saves and **F9** loads while X walks freely in the field. F9 works on the
  title screen as well. Elsewhere (battles, cut scenes, menus, shops, the timed
  escape of chapter 2) a notice says why not.
- In the field F9 asks first: Enter, Space or A loads, Esc or B cancels.
- **Save slots**: Y saves, A loads, X deletes; each asks before anything is lost.
  A slot shows the chapter, the place, the play time and a picture.
- **Autosave** (F1, Gameplay, Quick save; off by default) saves when you enter
  another area, at most as often as you choose.
- "Quick load starts" puts X where he was saved, or at the area's entrance like
  the game's own saves.

The same section of the Gameplay tab lists the used slots with a Load button
each, and has a Save now button for controllers.

## Achievements and statistics

The port watches the game and counts: battles, bosses, Action Triggers, zenny,
treasures, the time in each chapter and more. There are 63 achievements, from
clearing chapters to a boss without damage, the Force Metal Generator, the boss
rush, New Game+ and Solo battles. Hidden ones do not tell what they are, and a
boss's name shows once you have beaten it. Everything stays on your PC.

- F1, Extras shows both lists. "Track achievements" and "Unlock popups" switch
  them off, "Reset achievements and statistics..." starts over.
- The story achievements also count what a loaded save has behind it. Loading an
  older save takes nothing away.
- Every difficulty counts, except for the feats: a story boss without damage or
  in under 90 seconds, the boss rush achievements, and the last enemy of a New
  Game+ with stronger enemies. They need enemy life energy and damage at 100 % or
  more, and a shuffled story boss who has less life energy than the original one
  does not count for them.
- With a [cheat](#cheats) nothing unlocks.

## Enemy lexicon

Lists every enemy of the game, as "???" until you meet it. F1, Extras shows all
there is to know: level, life energy, the other values, elements, status
effects, drops with their chances, what can be stolen, and where you met it
first. You can search, sort, and show bosses only.

The page in the field menu shows what matters in a fight: level, life energy,
elements, status immunities, drops and steals. It shows them once you have
defeated the enemy, and only the name before that.

The values are those of the game you are playing: difficulty, stronger New Game+
enemies and randomized drops and weaknesses are included.

## Dispatch timers

From chapter 4 on the dispatch center at the Hunter Base sends out units, but the
game never says how long they are away. F1, Game and the field menu's page
Dispatched units show the eight destinations with the time left.

- The time is play time: it stops while the game is paused and runs faster with
  fast-forward.
- When it is over, a short notice appears. The units are back once you open the
  dispatch menu at the Hunter Base.
- **Units return now** (F1, Game; X on the page) ends the wait of all units on
  their way, while X walks freely in the field. What they bring was decided when
  they left, so it is no cheat.
- What they bring is not shown. A longer time than usual for the same team and
  place is a hint that a unit will fail.

### Sky Room films

You start with film 1, including in New Game+. A question mark means the film is
still missing. Finishing a chapter does not add its films, and skipping a scene
does not cost you the film.

Send units to the destination below for each missing film. Stars next to **Disk**
in the dispatch menu show where disks remain. Units also bring back most of the
music.

| Films | Destination |
| --- | --- |
| 2–5 | Lagrano Ruins |
| 6–15 | Central Tower |
| 16–19 | Tianna Camp |
| 20–26 | Gaudile Laboratory |
| 27–32 | Ulfat Factory |
| 33–39 | Gimialla Mine |
| 40–42 | Vanallia Desert |
| 43–47 | Melda Ore Plant |

Two films come as special rewards even if no Disk stars remain. Film 15 comes
with the second successful dispatch to Central Tower and film 39 with the third
to Gimialla Mine.

Find films 48–55 and 57 in the Special Sealed Area. Film 56 comes with the ending.

## The EXP bonus of boss battles

The results of a boss battle show the turns and an EXP bonus. In every chapter,
the game awards points for finishing quickly.

| Turns, up to | 8 | 16 | 24 | 32 | 40 | 48 | 64 | more |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Points | 100 | 50 | 40 | 30 | 20 | 10 | 5 | 0 |

- 10 more if nobody was defeated, 10 for hitting a weak point at least once (an
  attack the enemy takes more damage from, for a boss a fire, water or thunder
  attack; the Analyzer shows which), and 10 if nobody used a Hyper Mode. Critical
  hits do not count.
- 5 if an Action Trigger ends the battle. A Final Strike that ends it gives one for
  each of its hits.

| Points, up to | 10 | 20 | 40 | 60 | 80 | 100 | more |
| --- | --- | --- | --- | --- | --- | --- | --- |
| EXP bonus | 0 % | 10 % | 20 % | 30 % | 50 % | 75 % | 100 % |

At the usual limits, 20 turns give 50 % if all three 10-point conditions are met.
Otherwise the bonus is at most 30 % unless an Action Trigger or Final Strike ends
the battle. Everybody's turn counts, the enemies' as well. Against Dr. Psyche the
count starts again when Mad Nautilus appears.

Some bosses have no weak point, for example Hippopressor and Mad Nautilus, so
those 10 points are out of reach there. If the [randomizer](#randomizer) has moved
such a boss to the place of one who has a weak point, you get them all the same.

When the randomizer moves a boss, a smaller party gets more time to earn the
bonus. For every 8 turns in the table, two fighters get 9 turns and one fighter
gets 10. For example, the limit for 50 points is 16 turns with three fighters,
18 with two or 20 alone. A guest counts, as does a fighter who fell. The
results still show how many turns the battle actually took.

## Boss rush

All story bosses in story order, one after the other. It starts from the title
screen: F1, Extras, Boss rush.

- "Party from" takes the party, levels and equipment of your quick save or your
  autosave. The bosses are those of the chapters this save has cleared.
- "Heal between battles" refills life and weapon energy after each boss. Off:
  the damage stays.
- Each boss is fought as in the story, with the game's own retry after a loss.
  Giving up ends the run.
- A timer shows the boss, its time and the total. The results list your best
  times.
- Best times are only kept for fights with the original enemy life energy and
  damage, without cheats and without more Action Trigger time.
- Nothing of a run reaches your saves.

## New Game+

A new game that starts with what you built in a cleared one. The original has
nothing like it.

You need a memory card save made after the ending (save when the game asks after
the credits). On the title screen open F1, Extras, New Game+, choose the save and
press "Start New Game+". It does not matter whether the Challenges window of a new
game is already open. The old save is only read; one from an older version of the
port works as well. Save the new game in another slot to keep the cleared one.

**What comes along** is chosen in the window that opens first, in the line "Carry
over": everything, the levels only, or your own choice of these groups:

| Group | What is in it |
| --- | --- |
| Levels and stats | Levels, EXP, stats, Action Trigger levels, Hyper Mode data |
| Equipment | Weapons, sub weapons, Force Metals and the Force Metal slots |
| Items and Sub Tanks | All items, the sub tanks and their energy |
| Money | Zenny, Force Metal Energy, vending machine tokens |
| Data library | The records of weapons and Force Metals |
| Mechaniloids | The units of the Deployment Center, their levels, and the parts some of them need |

The story, the party, the treasure chests and hidden items start over.
Characters who join later bring their old level and equipment along. Force
Metals too heavy for someone who starts at a low level wait in the stock. The
vending machines have the extra lines of a cleared game from the start.

Mechaniloids you have do not stand in the field again; the ones you never found
are still there. Units that were on a deployment are back home, without what they
were sent for. The Deployment Center opens in chapter 4 as before, and its areas
start over. The six boxes that hold parts for Mechaniloids stay open if you
opened them in the cleared game. The Checklist and the achievements count them
as opened, so you can still find everything in the new game. (The one in chapter
4's Rare Item Storage Room is not on their list, as in a first game.) The same
goes for the two parts that are in no box, both in chapter 7: the hammer on the
ground and the Mini Battery a broken Mechaniloid gives you.

If you made your own choice in an older version, the Mechaniloids are off in it
until you switch them on. "Everything" always includes them.

**Enemies** (the second line of the window, later on the field menu's page More
options as "NG+ enemies"):

- **Original**: as in a first game.
- **By cycle**: stronger with every New Game+. The weakest enemies are raised to
  level 40 in cycle 2, then to 55, 70, 85 and, from cycle 6 on, 99. If you did
  not carry the levels over, they are raised less. If your party is far above
  these levels, the enemies follow it at a distance: they are raised at least to
  25 levels below your party, bosses to 10 below it.
- **By party level**: regular enemies stay a little below your party's level,
  bosses a good deal above it.

No enemy is ever weaker than in the original. Stronger ones give more EXP and
zenny, and the [Difficulty](#difficulty) options count on top.

Which one suits you: **By cycle** is made for a party that starts low or climbs
from cycle to cycle. If you brought levels more than 25 above the cycle's number,
the enemies grow with you there, too, but the fights stay easier and levels come
more slowly than with **By party level**: every level from 50 on needs 65,535
EXP. Random battles for one level in cycle 2, for a chosen Solo fighter at level
85 (level limit 150, EXP 100 %; at 400 % a quarter of it):

| | Chapter 1 | Chapter 5 | Chapter 10 |
| --- | --- | --- | --- |
| Original | 4600 | 110 | 28 |
| By cycle | 57 | 27 | 22 |
| By party level | 32 | 17 | 12 |

In a full party of seven everybody gets a share. With stronger enemies each
character needs up to twice as many battles. With the level limit at 150, one
fighter faces half the usual increase in enemy levels and two face two thirds.
At 99 the same adjustment applies only to the minimum level based on your
party. The normal increase for each cycle still applies in full.

**Level limit**: 99 as in the original, or 150 (F1, Extras, New Game+, or More
options). It counts in a New Game+ only; a first game always ends at 99. The
limit of 150 is meant for stronger enemies: they then grow up to level 150 as
well (by cycle in cycles 7 to 9) and give enough EXP for the way there. With one
or two fighters they are raised less and give less EXP. If you go back to 99,
nobody loses a level.

Such saves are not made for older versions, see
[Saves and older versions](#saves-and-older-versions).

## Randomizer

Shuffles a new game. Set it up in F1, Extras, Randomizer: switch on "Randomize"
and start New Game or New Game+. A game in progress never changes. Every save
remembers its own randomizer, so you can keep a randomized and a normal game side
by side.

| Option | What it does |
| --- | --- |
| Treasure boxes | Shuffles what the boxes hold, within nearby chapters or anywhere |
| Box colours | Whether the colour of a box still tells what kind of thing is inside: blue items and zenny, green weapons and Force Metals, yellow Tank Energy, pink Tank Parts. Either each colour is shuffled by itself, or all boxes are shuffled together and each takes the colour of what it holds now |
| Shop inventories | The shops sell other things of the same kind. Everything is still sold somewhere, and healing items stay in the item shops |
| Prices | Up to 10, 25 or 50 % up or down |
| Enemy drops | Shuffled among the enemies |
| Random encounters | Whole enemy groups change places (see below) |
| Weapon stats | Main weapons swap their values within a character, or change by up to 25 or 50 % |
| Sub weapon values | Cost, power and the like change by up to 25 or 50 % |
| Force Metal values | Erosion and amounts change by up to 25 or 50 %; "Power +5" may become "Power +6" |
| Starting equipment | Something else for everybody, of similar strength or anything they can equip. What they bring in the original goes into the stock if it is found nowhere else |
| Enemy weaknesses | Fire, water and thunder hurt other enemies than usual, so the Analyzer is worth using |
| Story bosses | Experimental: 15 of the 18 story bosses change places, freely or only for a fight of similar difficulty (see below) |

Random encounters:

- **Groups of the same chapter**: about as hard as the original.
- **Groups of nearby chapters too**: some fights are far harder, already in
  chapter 1.
- **Groups of similar strength**: from every chapter, but only where the group
  that was there was about as strong. More variety, about as hard as the
  original.

Story bosses (experimental):

- **The scenes before and after a fight still show the original boss.** Another
  one stands in the arena, and the story goes on as if nothing had changed.
- **A boss always takes over the strength of the place he comes to.** He brings
  his attacks, helpers, music, weaknesses and second form, but he fights with the
  level, life energy, power, armour, shield and speed of the boss he replaces,
  and gives that one's EXP, zenny and drops. So a boss of chapter 8 in chapter 2
  is as strong as the one of chapter 2. The
  [EXP bonus](#the-exp-bonus-of-boss-battles) allows a smaller party more turns,
  and a boss without a weak point does not cost you the points for one.
- **Shuffled**: any boss who suits the place. What differs is how he fights, so
  some fights take twice as long or cost two to three times as much life energy.
  Bosses who are far too hard for a place do not come up there.
- **Shuffled, similar difficulty**: only bosses whose fight at that place was
  measured to be about as hard as the original one, or easier. One who takes much
  longer or costs much more than the original boss has less life energy there. This
  is the better choice for Ironman and Solo battles. Epsilon and Redips stay at
  their places.
- The original fights against Spider in chapter 2 and the first one against
  Shadow in chapter 6 give no EXP and no zenny. Another boss in their place does:
  500 EXP and 400 zenny in chapter 2, 10,000 of each in chapter 6. This also goes
  for games you started with version 0.5.0.
- Some bosses absorb an element. If a fight goes nowhere, change your weapons.
- Axl still learns the forms of Mach Jentra and Incentas, even if you beat them
  before he joins.
- Achievements and statistics count the place in the story: "Dehorned" is for the
  boss of chapter 3, whoever that is.
- The second fight against Botos, the last two fights, the rematches in the last
  chapter, the secret boss and the boss rush stay as they are.

Presets:

| | Light | Standard | Chaos |
| --- | --- | --- | --- |
| Treasure boxes | nearby chapters | nearby chapters | anywhere |
| Shops and prices | | shuffled, 10 % | shuffled, 50 % |
| Enemy drops | | yes | yes |
| Random encounters | | same chapter | nearby chapters too |

The options from "Weapon stats" on, the box colours and the groups of similar
strength are in no preset. The menus, descriptions and shops always show the
values of the game you are playing.

**What never changes**: key items (cards, keys, armour parts, the radar), the
hidden treasures of the radar, the collectibles, items the story hands over, boss
drops, what can be stolen, boss and event battles (except with "Story bosses"),
and the story. A few scripted
fights take their enemies from the area's random encounters, as in the original;
those are shuffled too. Seven enemies whose behaviour depends on one element keep
their weaknesses.

**Seed and flags**: the seed is a number or any text; empty means a new one for
every game. The same seed and options give the same game. "Flags or run code"
shows both as one code, such as `MMXCMR1-0000D-W000C-1SK`. Copy it to share it;
whoever gets it presses Paste, or types it in and presses Use, and starts a new
game. To share the rules and the difficulty as well, use a
[run code](#run-codes).

**Spoiler log**: "Show spoiler log" lists everything the running game changed. It
is also a text file in `save\randomizer`, which always fits the save you loaded last.
With a controller, up / down or a stick scrolls it and left / right jumps to the next
chapter or section; with the mouse you can mark and copy text. The field menu's page
Randomizer shows on request only what you have already found.

In a run with a chosen fighter in [Solo battles](#challenge-runs) the weapons he
cannot use are replaced after the shuffling, and with the rule No Sub Tanks the
Tank Energy and the Tank Parts. Seed and flags stay as they are, and the spoiler log
lists what you really find.

The randomizer is no cheat; achievements count as always. A boss rush always
fights with the original tables.

## Run codes

A run code holds everything a playthrough started with: the randomizer (or none),
the [challenge rules](#challenge-runs), the fighter of Solo battles, whose weapons are
found and Axl's forms, New Game or New Game+ with its enemies, the difficulty and the
encounter rate. Every game that is randomized or began with a rule has one; a game that
began with neither has none, also after you add a rule. It looks like
`MMXCMRUN1-080M0-GCCG`.

- **Sharing**: F1, Extras, Randomizer, "Copy its run code". The code is also on
  the field menu's pages Challenges and Randomizer. It tells how the run began;
  what you change later, such as adding or giving up a rule, does not alter it.
- **Using one**: paste it into "Flags or run code" (F1, Extras, Randomizer) and
  start New Game or New Game+. The Challenges window opens with everything the
  code brings. Nothing changes before you press Start there.
- An orange line in that window means that the code asks for another difficulty,
  another encounter rate or other New Game+ enemies than you have set. Start then
  sets them, and they stay set for your other saves too.
- X in the window, or "Remove the code" in F1, takes the code out again. If you
  change something in the window, the run gets a code of its own.
- A mistyped code, or one from a newer version, is refused as a whole.

In a New Game+ the levels and the equipment come from each player's own cleared
game, so the same code is not equally hard for everybody.

## Challenge runs

After New Game a window offers rules for the playthrough. All are off; press Start
to play the original game. A switches a rule on or off, Start begins the game. To
get no window at all, switch Challenges off on the field menu's page Hints and
markers. You can then still add rules before the first boss (see below).

| Rule | What it means |
| --- | --- |
| No items in battle | Item cannot be chosen |
| No Sub Tanks | Sub tanks are blocked, also in the field menu. The boxes of Tank Energy and Tank Parts hold something else (see below) |
| No Hyper Mode | Hyper Mode cannot be started |
| No running | You cannot run from battles |
| No shop purchases | Shops sell nothing; selling works |
| No Force Metals | Force Metals cannot be equipped |
| Solo battles | Only the first of the party fights, or one character of your choice (see below) |
| No random battles | Only the battles of the story |
| Ironman, Standard | The first lost battle ends this rule for the whole run, in every save of it |
| Ironman, True | The first lost battle ends the whole run, and its saves can no longer be loaded |
| No EXP | Nobody gains EXP. For experts |

The field menu's page Challenges shows the rules of the run. A there switches a rule
off for the rest of the run, or on until the first boss (see the next part). Blocked
menu entries are grey, and no story battle needs one of them.

**Adding rules later**: until the boss of chapter 1 you can still switch rules on,
also in a game that began without any and in chapter 1 of a New Game+. A on a rule that
is off asks first. From then on it counts like one chosen at New Game, badge included.
After that boss, rules can only be switched off.

| Rule | Can it be added? |
| --- | --- |
| No running | Yes, unless you have run from a battle |
| No shop purchases | Yes, unless you have bought something |
| No random battles | Yes, unless there was a random battle |
| No EXP | Yes, unless a battle has given EXP |
| No items in battle, No Sub Tanks, No Hyper Mode | Yes. The game keeps no record of these, so it takes your word for the start of chapter 1 |
| No Force Metals | Yes. The ones you wear go into your stock |
| Solo battles | Yes, with the first of the party |
| Ironman | Yes, the kind Standard |
| A fighter of your choice, Axl's forms, True Ironman | No, only in the window after New Game |

- If a rule cannot be added any more, the page says why.
- A rule you gave up or lost does not come back in the same run.
- A save made before you added a rule is without it. Load it, and the page offers the
  rule again.
- What keeps a run from earning badges (below) counts here too: the difficulty from
  the moment the rule is on, a cheat also if it was on in this game before. The page
  says so in orange.

**No Sub Tanks** and the treasure boxes: while the rule is on, the 54 boxes of
Tank Energy and Tank Parts are blue boxes with items, zenny or Force Metal Energy
of the kind you find in the other blue boxes of the chapter (in chapter 1 only items).
They stay the same after loading, and saves from older versions get them too, in the boxes that are
still closed. If you add a rule before the first boss, the boxes from chapter 2 on may
hold other things than before. Switch No Sub Tanks off and the closed boxes hold Tank
Energy and Tank Parts again; the Tank Parts of the ones you have opened are gone, and
the question says how many. The story, the achievements and the checklist do not need them. Only
two recipes of the Force Metal Generator do, Auto Recover and Auto Sub Tank: they
ask for a lot of stored Tank Energy. In a randomized game whose box colours tell
nothing, the shuffled boxes keep the colour of their place.

**Badges**: clearing the game earns a badge for every rule that is still on, and
one more for three or more rules at once. They are kept for good and shown on
the same page (X). A run earns none if, at any time of it,

- a cheat was on or used,
- a battle was fought with enemy life energy or damage below 100 %,
- a battle was won with EXP or zenny set higher than both enemy life energy and
  enemy damage, or
- random encounters were below 100 % while you played.

So more EXP and zenny are fine as long as the enemies are stronger too:

| Life energy | Damage | EXP | Zenny | Badges |
| --- | --- | --- | --- | --- |
| 400 % | 100 % | 400 % | 400 % | kept |
| 100 % | 400 % | 300 % | 100 % | kept |
| 150 % | 150 % | 200 % | 100 % | lost: EXP is above 150 % |
| 100 % | 100 % | 110 % | 100 % | lost: EXP is above 100 % |
| 99 % | 400 % | 100 % | 100 % | lost: life energy is below 100 % |

Hard keeps the badges, Easy does not. The order in which you set the values does
not matter, only what is set when a battle is fought and won. Raising life energy
or damage in the middle of a battle does not help that battle any more: its
lowest values count. If you lose and choose Retry, it starts again with the values
set then.

The EXP setting does not matter while No EXP is on, and the encounter rate does
not while No random battles is on. The page says so in orange if your settings
would cost the badges, for example after you switched such a rule off, and the
window after New Game does too. The speed options, auto battle, more Action
Trigger time, the party options and stronger New Game+ enemies never cost a
badge.

Versions 0.4.0 and 0.5.0 were stricter: any EXP or zenny above 100 % cost the
badges at once. A run that lost its badges there does not get them back.

**Solo battles with a chosen fighter**: in the Challenges window, Left and Right
on Solo battles choose X, Zero, Spider, Massimo, Marino, Cinnamon or Axl. That
character is in the party from the first minute and plays the whole game alone.

- They begin with their own equipment, at a level that lets them stand up to the
  first enemies.
- Nobody else is in the party: menus, shops, results and the save screen show
  this character only, who gets all the EXP. In the field you still walk as
  Mega Man X, and the scenes stay as they are.
- Whoever the story brings waits outside the party. Their sub weapons and Force
  Metals go into your stock, so your fighter can use them.
- Only the boss of chapter 1 is too much for one character: Zero helps there,
  unless you chose him, with his own weapon and sub weapons. When he leaves, his sub
  weapons go into your stock (you will not see Heat Haze there, see the next point).
  He gets no EXP for that battle, and if your fighter is down at its end, nobody does.
- The field menu shows only weapons your fighter can use. The shop's Sell page
  also lists the others' spare weapons, including [starting weapons](#party-options).
  Both hide what the others wear and things only another fighter can use and
  no shop buys. These include Heat Haze (Zero), X Heart (X), Bluff (Spider),
  Massimo Plus (Massimo) and Fat Slicer (Marino). Hidden equipment stays in
  your save and is listed again when you switch the rule off.
- Switch the rule off and everybody the story has brought so far is in the party
  at once. Give them sub weapons and Force Metals from your stock again.
- The Force Metal Generator goes by your fighter's level instead of Cinnamon's,
  who gets no EXP outside the party. Ten recipes ask for something else, see
  "Recipes without a Final Strike" below.
- The weapon shops sell something for the character from chapter 2 on, and Spider
  finds new cards in chapters 6 to 10.
- Each of the seven has a badge.

**Recipes without a Final Strike**: only three fighters can start a Final Strike, and
the Force Metal Generator has recipes you learn with one. With Solo battles, or with
Fighters at 2 or 1 on the page More options, seven of them ask for something one
fighter can do:

| Recipe | With three fighters: in one Final Strike | With fewer |
| --- | --- | --- |
| Protect +3 | 60 hits | 60 Action Triggers used |
| Protect +5 | 100 hits | 100 Action Triggers used |
| Protect +10 | 180 hits | 180 Action Triggers used |
| Full specs +1 | 7,500 damage | 750 damage in one turn |
| Full specs +3 | 15,000 damage | 1,500 damage in one turn |
| Full specs +5 | 100,000 damage | 5,000 damage in one turn |
| Full specs +10 | 200,000 damage | 10,000 damage in one turn |

Three more, Fire, Water and Thunder Resist, want Cinnamon to be hit by the element. In
a run with another chosen fighter, he or she has to be hit instead.

- The Force Metal Generator and the page Force Metal recipes show the condition that
  counts at the moment.
- The Action Triggers are counted by the game itself, over the whole save and for
  everybody. Those you used before count too, so an older save can know some of the
  Protect recipes as soon as you open the field menu, or, when you lower Fighters there,
  as soon as you look at the recipes. Damage has to be dealt anew.
- What you have learned stays learned when you switch the rule off or fight with three
  again. Then the original conditions are back for the rest.
- End to All and FS Canceller keep their conditions, 100 and 50 Final Strikes. Both only
  have to do with the Final Strike, so with fewer than three fighters you miss nothing.
- One of the figures in X's Room is for 100 Final Strikes. With fewer than three fighters
  you cannot get it, nor the figure for having all the others.

**Whose weapons are found**: many boxes, bosses and enemies hold a weapon that only
one character can use. In a run with a chosen fighter you decide what becomes of
those of the others:

- **Own weapons** (what a new run starts with): you find a weapon of your fighter
  in their place, about as good as what the shops of the next chapter sell.
  Nobody has enough weapons for every place, so some give a sub weapon instead,
  and three places late in the game a Force Metal.
- **All weapons**: everything as in the original game.

Y on the line Solo battles of the Challenges window changes it. During the run the
line "Weapons found" on the field menu's page Challenges does, as often as you like
and without costing a badge; it counts for boxes that are still closed and for the
next battles. The colours of the boxes stay true, and items, Force Metals,
collectibles and the shops are not touched. Runs begun with version 0.5.0 or older
go on finding everyone's weapons until you change it there.

**Axl's forms**: Axl's Action Trigger turns him into bosses he knows. With Axl as
the chosen fighter the Challenges window has a line for them:

- **From the start** (what a new run starts with): he knows Wild Jango, Silver Horn
  and Mad Nautilus at once and learns five more, as in the original game.
- **Boss by boss**: he begins with none and learns all eight by beating them. The
  message after the battle tells you.

| Boss | Where |
| --- | --- |
| Wild Jango, Silver Horn, Mad Nautilus, Mach Jentra, Incentas | The bosses of chapters 2 to 6 |
| Rafflesian, Ninetails, Depth Dragoon | Optional bosses in Tianna Camp, the Central Tower and the Far East HQ |

Until he has his first form the Action Trigger is grey, as with too little weapon
energy. With randomized story bosses the boss counts, not the place. If a battle has
no results, the message comes after the next one. In a New Game+ he learns all eight
again.

One story battle goes on after a defeat: the first one against Scarface in chapter 9.
If another boss stands there and beats you, Axl still learns his form, because you
meet each of these bosses only once.

The line "Axl's forms" on the field menu's page Challenges counts them. Until he has
the first forms, A there gives him those for good (in a New Game+ also the ones he
brought along), and so does switching Solo battles off. The choice earns and costs
no badge. In versions up to 0.5.0 such a run has the first forms from the start.

**Ironman** has two kinds, chosen in the row Ironman of the Challenges window (A, or
Left and Right).

- *Standard*: the lost battle costs this rule and its badge, nothing more. You can
  retry the battle, load or go back to the title as usual (up to version 0.6.0
  Retry was refused). Your saves go on without the rule, and loading an older one
  does not bring it back.
- *True*: the lost battle ends the run. Only the way back to the title is left, and
  every save of this run is locked: memory card, quick save, autosave and save
  slots. A locked save is marked in the lists and does not load, nor does it work for
  New Game+ or a boss rush. Nothing is deleted, and you can save over it as usual.
  The defeat counts at once, so closing the game on that screen changes nothing.

Running away does not count, and neither does the one battle of the story that goes on
after a defeat (Scarface in chapter 9). Your other games are never touched; a New
Game+ is a run of its own.

True Ironman can be given up on the field menu's page Challenges, as every rule: the
badge is gone, and a defeat no longer ends the run. Saves made before that still have
the rule. Once you have seen the ending, a defeat no longer locks anything of that
run. A cleared run earns the Ironman badge, whichever kind it was.

True Ironman relies on your word. Quitting before a battle is lost, copying files
or deleting `save/challenges/saves.txt` gets around it, and versions up to 0.5.0 do
not know it: they load a locked save, and playing on there can remove the locks of
all runs for good.

**No EXP**: strong equipment has to do what levels normally do. We worked out
from the game's numbers that no story boss is out of reach, but have not played
it to the end. Together with Solo battles it can become impossible, for example
with Spider or Cinnamon.

## Cheats

F1, Cheats. The switches stay on until you turn them off; the buttons work while
X walks freely in the field, and those that change your game ask first.

- **Battle**: Invincible party, Damage to enemies (2x, 4x, 10x or one-hit kills),
  Infinite Weapon Energy, Unlimited Hyper Mode, Immune to status effects, Escape
  always works, No Force Metal overload
- **Rewards**: Battle rewards (2x, 5x, 10x), Enemies always drop, Stealing always
  works
- **Party**: Full heal, Party level (+1, +10, to the limit), Max sub tanks, Sub
  tanks always full
- **Items & money**: Max zenny, Max Force Metal Energy, All items, All Force
  Metals, All weapons, All sub weapons, All Mechaniloids. Key items are never
  touched, except the parts some Mechaniloids need.
- **Original debug inputs**: Controller 2 debug gives a second controller the
  developers' test functions. They can break a save.

Story battles still cannot be escaped, and bosses end their fights the way the
story wants.

"All Mechaniloids" gives you every unit of the Deployment Center you do not have
yet, as if you had just found it. Units you have keep their level and stay on
their deployment. The others are gone from the field, and the parts some of them
need (Mini Battery, Bone Key and so on) count as used, so their boxes are open.
You can press it early in the game, but the Deployment Center itself still opens
in chapter 4.

**What a cheat costs**: while one is on, and in a game where one was used,
achievements do not unlock and their statistics do not count, the boss rush keeps
no best times, and a challenge run earns no badges. Achievements count again once
every cheat is off and you load a save made without one, or start a new game. A
save made after a cheat keeps what it changed and stays marked. Save to another
slot first, or keep a copy of the folder `save`.

The walking speed, the difficulty, the speed options and "Units return now" are
no cheats.

## Treasure radar

On the GameCube a Game Boy Advance on the link cable worked as a radar for hidden
treasures. The port has that Game Boy Advance built in, off by default.

1. F1, Gameplay, Game Boy Advance radar: show it as a picture in a corner or as a
   second window.
2. From chapter 4 on, choose Treasure Radar in the field menu. The game finds the
   radar, sends its program and says "Activated".
3. Walk around. The radar shows hidden items around X and beeps faster the closer
   one is. Near one a sparkle and a check mark appear, and you can open it.

After loading a save, or a visit to the title screen, start it again from the
field menu. Its R and L buttons zoom in and out, A and B make its picture brighter
and darker. On a controller hold Back and press the button; Back alone then opens
the settings menu when you let it go.

The same section sets the corner, the size, the opacity, the sound and the
controller socket (a second to fourth controller in that socket is not seen while
the radar is on).

## Music packs

Your own music can play instead of the game's songs. The port comes with none.

1. In F1, Audio, Replacement music, press Write beside "Song list". It writes
   `music_list.txt` into the folder `music` next to `MMXCM_PC.exe`: every song with
   its number, its name and where it plays in the original game. Without the menu:
   open a command prompt in the folder of `MMXCM_PC.exe` and run
   `MMXCM_PC.exe --list-music music\music_list.txt`, which writes the same file;
   without a file name it shows the list.
2. Put your files into the folder `music`, named by the number (`013.ogg`) or by the
   name (`zako_battle.ogg`). Ogg Vorbis, FLAC, WAV and MP3 work.
3. If the game is running, press Rescan (F1, Audio, Replacement music). The same
   section shows how many songs are replaced, and can name another folder.

Songs without a file play as in the game. Fades and the music volume of the game
apply to your files too.

A file repeats from start to end. A text file of the same name (`013.txt`) can
change that:

```
loop_start = 10.0s       ; seconds with an s, or samples: 441000
loop_end = 120.0s        ; default: the end of the file
loop = off               ; play once
volume = 80              ; percent
```

## Replacement sounds

Your own files can play instead of the game's sound effects: shots, hits, steps,
doors, menu sounds. The port comes with none.

1. **Find the number of a sound**: play until you have heard it, then open F1,
   Audio. The list "Last sounds" at the end of the page shows the numbers of the
   last twelve different sounds, the newest first. Play lets you hear one again.
   A hit or an attack can be several sounds at once, each with its own number.
2. **Name your file by the number** and put it into the folder `sounds` next to
   `MMXCM_PC.exe`: `180.wav`, or with a note behind it, `180 menu cursor.wav`.
   WAV, Ogg Vorbis, FLAC and MP3 work. The numbers go from 2 to 516.
3. **Press Rescan** if the game is running. The status line says how many sounds
   are replaced, and the list names the file in use.

What to expect:

- Your sound starts and stops with the game's, at its volume and position. The
  volume of the sound effects applies too.
- Sounds that the list calls "repeats" go on until the game stops them. Your file
  repeats from start to end for as long.
- A file that is longer than the game's sound plays to its end, unless the game
  stops it: a new sound in the same place, for instance the next step, or a
  change of the area.
- Your file always plays at its own pitch, also where the game plays the same
  sound higher or lower.
- Stereo files are mixed to mono, as the game places each sound itself.
- A file can be up to 30 seconds and 32 MB long; all files together up to about
  17 minutes. `mmxcm.log` names every file that is not used, with the reason.
- The spoken lines cannot be replaced, and the port does not export the game's
  sounds.

Switch "Replacement sounds" off to hear the game's own again. `sound_folder` in
`settings.ini` names another folder.

## Texture packs

HD texture packs made for Dolphin work as they are. The port comes with none.

**Using one**: put the pack's folder `GXRP08` into the folder `textures` next to
`MMXCM_PC.exe` and switch on F1, Graphics, HD texture pack. A pack for the US
release (`GXRE08`) works too. If you add files while the game runs, press Rescan.

- The images have to be PNG files with Dolphin's names (`tex1_...`). DDS files are
  not read.
- With a large pack some textures turn sharp a moment after they appear.
- Movies are not replaced.
- With other button prompts than the GameCube's, the button images are drawn onto
  the pack's pages. That works if the pack's image is a whole multiple of the
  original's size.
- `mmxcm.log` names every file that is used and says when one cannot be read.

**Making one**: switch on F1, Graphics, Dump textures. Every texture the game
shows is saved once in `textures_dump\GXRP08`, with the right name. Edit the
images, keep the names and put them into `textures\GXRP08`.

## Photo mode

F10, or both stick clicks on a controller, stops the game and gives you a free
camera without the HUD. The same key or Esc goes back, and the game continues
where it stopped. The stick clicks work as long as neither has a use of its own;
photo mode can also have a [controller button](#hotkeys-on-a-controller).

| | Keyboard and mouse | Controller |
| --- | --- | --- |
| Move | W A S D, Q / E for up / down | Left stick, left / right trigger for down / up |
| Look | Arrow keys, or hold a mouse button and move | Right stick |
| Roll | Z / C | Shoulder buttons |
| Zoom | Mouse wheel, + / - | D-pad |
| Faster / slower | Hold Shift / Ctrl | Hold the left stick click for faster |
| Save a picture | F12 | A |
| Show the HUD | H | X |
| Reset the view | R | Y |
| Hide the help panel | Tab | Start |
| Back to the game | F10 or Esc | B |

The pictures are saved in the screenshot folder, at the internal resolution. The
faster movement is six times the normal one and grows to ten times on a long way.
The camera speeds are in F1, Controls, Hotkeys.

The game only draws what its own camera needs, so things behind it or in other
rooms may be missing, and flat effects keep facing the original camera. During
movies there is no free camera.

## Screenshots

F12 saves the picture of the game, without the settings menu, in the folder
`screenshots` next to `MMXCM_PC.exe`. F1, Gameplay, Screenshots changes the
folder and the size: the internal resolution, or the shape you see in the window.

## Discord

While the Discord app runs on the same PC, your profile shows that you are
playing, with the chapter, the place, the leader's level and the party, or the
boss you are fighting. It shows the randomizer and the number of challenge rules
too, but not which rules.

F1, Gameplay, Discord switches it off and chooses the language of the names.
Others only see it while Discord's activity sharing is on (Discord: User
Settings, Activity Privacy).

## Files and folders

Everything is next to `MMXCM_PC.exe`:

| Path | What it is |
| --- | --- |
| `settings.ini` | All settings, with an explanation for each |
| `GameData` | The extracted game |
| `save` | All saves. Back up this folder as a whole |
| `save\cardA` | The memory card |
| `save\quick` | Quick save, autosave and the ten save slots |
| `save\randomizer` | The spoiler logs |
| `screenshots` | Screenshots and photo mode pictures |
| `music`, `sounds`, `textures` | Your music, sound effects and texture packs |
| `mmxcm.log` | The log of the last start; `mmxcm.previous.log` is the one before |

The other files in `save` hold the achievements, the lexicon, the boss rush
times, and what belongs to single saves: equipment sets, challenge rules,
randomizer, run codes and the marks of cheats. Copy them together with the saves.

`shader_cache.bin` holds the prepared [shaders](#shaders) and can be deleted at any
time. The folder `cheats` of early versions is not used any more.

## Saves and older versions

A new version always loads the saves of the older ones. The other way round, take
care:

- Give an older version a folder of its own. It does not know newer challenge
  rules, badges and achievements and drops them when it saves.
- Versions up to 0.3.0, and the original game, are not made for levels above 99.
  A save with such a level can be damaged there.
- Older versions refuse randomizer codes with options they do not know, and
  versions up to 0.4.0 know no run codes. The codes of older versions still give
  the same game here.
- A New Game+ of version 0.6.0 or earlier leaves the Mechaniloids behind. A game
  that has them already can be played there.
- A randomized game with an option the older version does not know (for example
  "Shuffled, similar difficulty" in version 0.5.0) goes on there as the original
  game, and a save made there stays that way.
- Runs that began in version 0.4.0 or earlier get a run code too, but it cannot
  tell the difficulty.

## If something goes wrong

- **The game cannot write to its folder**: move the whole folder to a place you can
  write to, for example `C:\Games`, not to `Program Files`.
- **The disc image is refused**: only the PAL release of the GameCube version works
  (game ID `GXRP08`).
- **The game data is damaged or incomplete**: delete the folder `GameData`. The
  next start asks for the disc image again.
- **The picture stutters**: lower the internal resolution or the anti-aliasing,
  switch frame interpolation off, and leave "Prepare shaders" on.
- **A controller is not recognised**: see [Controllers](#controllers) for the
  driver and the DLL.
- **The button images are those of another controller**, for example because a
  tool turns yours into an Xbox controller: choose them yourself under "Button
  prompts" (F1, Controls, Gamepad).
- **A setting made the game unusable**: close it and delete `settings.ini`. The
  next start uses the defaults and finds the folder `GameData` by itself.
- **The game stops or freezes**: please
  [open an issue](https://github.com/Dekirai/MMXCM_PC/issues) and add `mmxcm.log`.
  If there are files `mmxcm_crash.log` and `mmxcm_crash.dmp`, add them too. After
  another start the log you need is `mmxcm.previous.log`.
