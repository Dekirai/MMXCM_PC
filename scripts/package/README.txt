MMXCM_PC - Mega Man X Command Mission as a native Windows program
=================================================================

The GameCube game, rebuilt to run directly on a PC. It is not an emulator.
You need your own copy of the game: the GameCube version, PAL release (game
ID GXRP08). No game data is included.

The full manual:
https://github.com/Dekirai/MMXCM_PC/blob/main/docs/MANUAL.md

Setup
-----
1. Unzip everything into a folder you can write to, for example
   C:\Games\MMXCM_PC (not Program Files).
2. Start MMXCM_PC.exe and choose your disc image (.iso, .gcm, .rvz, .wia,
   .gcz, .ciso or NKit). It is unpacked once into the folder GameData (about
   1.4 GB). After that the image is not needed any more.
3. Play. F1 opens the settings, Exit game on the title screen quits.

If you already have an extracted copy, write its folder into settings.ini:
path=D:\Games\MMXCM - Extracted

Requirements: Windows 10 or 11, a graphics card with OpenGL 3.3.

To update from an older version, make a copy of the folder save. Then move save,
GameData and settings.ini into the new folder, and music, sounds and textures if
you use them.

Controls
--------
  GameCube        Keyboard                 Controller
  Control stick   W A S D / arrow keys     left stick
  C stick         T F G H                  right stick
  A               Enter / Space / K        bottom button (A, Cross)
  B               Backspace / L            right button (B, Circle)
  X               J                        left button (X, Square)
  Y               I                        top button (Y, Triangle)
  Start           Escape                   Start
  L / R           Q / E                    left / right trigger
  Z               Z                        right shoulder
  D-pad           numpad 8 / 2 / 4 / 6     D-pad

  F1              settings (controller: Back, View or Share; GameCube
                  controller: hold Z, then Start, for a second)
  F5 / F9         quick save / quick load
  F10             photo mode (controller: both stick clicks together)
  F11             fullscreen (or Alt+Enter)
  F12             screenshot
  Tab (hold)      fast-forward
  Pause           pause

Everything but F1, Back, Z + Start and Alt+Enter can be changed in F1,
Controls. Xbox, PlayStation, Nintendo and GameCube controllers are
recognised automatically, and the button images in the game follow the
controller or keyboard you use. GameCube adapters (also Mayflash in "Wii U"
mode) need the WinUSB driver, installed with Zadig as for Dolphin.

The settings menu (F1)
----------------------
The game pauses while it is open. Changes are saved in settings.ini when you
close it.

  Graphics   display mode, resolution, anti-aliasing, widescreen, frame
             interpolation, HD font, texture packs, accessibility
  Audio      volumes, music shuffle, your own music and sounds
  Controls   keys, buttons, hotkeys, button images, rumble
  Gameplay   difficulty, battle and text speed, enemy info, fast-forward,
             quick save, treasure radar, screenshots, language, Discord
  Extras     achievements, enemy lexicon, boss rush, New Game+, randomizer
  Game       how long your dispatched units are still away
  Cheats     the port's cheats (they stop achievements and badges)
  About      version, folders, controls

In the game
-----------
The game's own field menu (Y) has the entry Extras at its end: ten save
slots, the next objective, a checklist of the treasure chests, auto battle,
equipment sets, recipes, the enemy lexicon and more. L and R turn its pages.

After New Game a window offers rules for a challenge run. They are all off:
press Start to play the original game.

New Game+ needs a memory card save made after the ending: F1, Extras, on the
title screen.

Saves and other files
---------------------
  save              all saves; copy this folder to back them up
  screenshots       pictures taken with F12 and in photo mode
  music, sounds,    your own music, sound effects and texture packs (see the
  textures          manual)
  settings.ini      all settings, each with an explanation

Do not open your saves with an older version of MMXCM_PC. It does not know
everything they hold and can drop some of it: give it a copy.

If something goes wrong
-----------------------
The manual has a list of common problems. If that does not help, please open
an issue at https://github.com/Dekirai/MMXCM_PC/issues, say what you did,
and add the file mmxcm.log. After a crash add mmxcm_crash.log and
mmxcm_crash.dmp too. After another start the log you need is
mmxcm.previous.log.

Legal
-----
Mega Man X Command Mission is (c) Capcom. MMXCM_PC is a fan project, not
affiliated with or endorsed by Capcom or Nintendo. It contains no game data
(no disc files, graphics, sound, text or movies): the game logic is C++
reconstructed from an analysis of the original program, and everything else
is read from your own copy of the game. Please use your own legally obtained
copy.

MMXCM_PC's own code is under the MIT license (LICENSE.txt). It covers the
work of this project only and gives no rights to the game itself, its
characters or its name. Code by others keeps its own license, see
THIRD_PARTY_NOTICES.txt (the source of libusb, which is under the LGPL, is
in third_party_source).
