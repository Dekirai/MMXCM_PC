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
  C stick         -                        right stick
  A               Enter / Space / K        south button (A / Cross)
  B               Backspace / L            east button (B / Circle)
  X               J                        west button
  Y               I                        north button
  Start           Escape                   Start
  L / R           Q / E                    left / right trigger
  Z               Z                        right shoulder
  D-pad           numpad 8 / 2 / 4 / 6     D-pad

  F1 or the controller's Back button: settings menu
  F11 or Alt+Enter: fullscreen    F12: screenshot    Pause: pause
  hold Tab: fast forward

  These are the defaults: every key, controller button and hotkey can be
  changed in the settings menu (F1, Controls).

Settings
--------
Press F1 (or Back on a controller) for the settings menu. The game pauses
while it is open; F1, Esc, Back or B closes it and saves the changes in
settings.ini.
  Graphics: display mode (windowed, borderless or exclusive fullscreen),
  window size, VSync, internal resolution, aspect ratio, screen filter,
  brightness, gamma, anisotropic filtering, the console's display filter.
  Audio: volume, mute in the background, mute during fast-forward.
  Controls: up to three keys per GameCube button, two controller inputs
  per button (a trigger or stick direction works too), a walk key (half
  tilt while held), keys for the C stick, which stick or the D-pad moves
  the control stick and the C stick, button layout presets (Xbox or
  GameCube positions, or the printed labels), a stick deadzone, rumble
  strength, the controller for player 1, and the hotkeys. Click a slot,
  then press the key or button; inputs bound twice are shown in orange.
  Gameplay: fast-forward held or switched on and off, at full speed or
  2x/3x/4x (the sound plays faster then instead of skipping); pause in the
  background; the screenshot folder and picture size; a frame rate display,
  notifications, hiding the mouse cursor, remembering the window; the
  language and the console's loading times (both apply at the next start).
  None of these change the game itself.
  About: version, graphics card, buttons that open the game data, save,
  screenshot and log folders and settings.ini, and the current controls.
All keys are also explained in settings.ini itself.

Saves, screenshots and logs
---------------------------
Memory card saves are files in save\cardA\ next to the executable.
Screenshots (F12) go to the folder screenshots next to the executable as
MMXCM_PC_<date>_<time>.png (another folder can be chosen in the settings
menu, Gameplay). The log is mmxcm.log; if the game ever stops with an
error, that file has the details (MMXCM_PC.pdb next to the executable makes
them readable) - please include it in a bug report.

Legal
-----
Mega Man X Command Mission is (c) Capcom. This project is not affiliated
with or endorsed by Capcom or Nintendo, and it does not distribute any of
their code or assets. Third-party licenses: THIRD_PARTY_NOTICES.txt.
