MMXCM_PC - a native PC port of Mega Man X Command Mission (GameCube)
=====================================================================

This is not an emulator: the game logic is reconstructed C++ that runs on
Windows directly. No game data is included - you need your own copy of the
game (PAL release, game ID GXRP08) as a disc image or extracted from it.

Setup
-----
1. Start MMXCM_PC.exe. On the first start it asks once for your disc image
   (.iso or .gcm), extracts the game data next to MMXCM_PC.exe into the
   folder GameData (about 1.4 GB of free space needed) and saves that
   folder as path= in settings.ini. The disc image is not needed after
   that.
2. Compressed images (RVZ, WIA, GCZ, CISO, WBFS) cannot be read directly:
   convert them to ISO in Dolphin first (right-click the game, Convert
   File..., Format: ISO, Convert), then choose the .iso. NKit images have
   to be restored to a full ISO with NKit.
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
  C stick         -                        right stick
  A               Enter / Space / K        south button (A / Cross)
  B               Backspace / L            east button (B / Circle)
  X               J                        west button
  Y               I                        north button
  Start           Escape                   Start
  L / R           Q / E                    left / right trigger
  Z               Z                        right shoulder
  D-pad           numpad 8 / 2 / 4 / 6     D-pad

  F11 or Alt+Enter: fullscreen    F12: screenshot    hold Tab: fast forward

Settings
--------
See the comments in settings.ini: resolution scale, window size,
fullscreen, stretch, the console's display filter, console loading times
and the language.

Saves and logs
--------------
Memory card saves are files in save\cardA\ next to the executable. The log
is mmxcm.log; if the game ever stops with an error, that file has the
details (MMXCM_PC.pdb next to the executable makes them readable) - please
include it in a bug report.

Legal
-----
Mega Man X Command Mission is (c) Capcom. This project is not affiliated
with or endorsed by Capcom or Nintendo, and it does not distribute any of
their code or assets. Third-party licenses: THIRD_PARTY_NOTICES.txt.
