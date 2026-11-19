MMXCM_PC - a native PC port of Mega Man X Command Mission (GameCube)
=====================================================================

This is not an emulator: the game logic is reconstructed C++ that runs on
Windows directly. No game data is included - you need your own copy of the
game (PAL release, game ID GXRP08), extracted from the disc.

Setup
-----
1. Extract the disc with Dolphin: right-click the game, Properties,
   Filesystem, right-click the disc, Extract Entire Disc. The result is a
   folder with sys\main.dol, sys\boot.bin and files\.
2. Open settings.ini next to MMXCM_PC.exe and set
       path=<that folder>
   (or start MMXCM_PC.exe --data "<that folder>").
3. Start MMXCM_PC.exe.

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
