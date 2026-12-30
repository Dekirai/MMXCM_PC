# Architecture

MMXCM_PC runs the reconstructed game code of Mega Man X Command Mission
(GameCube, PAL `GXRP08`) as a native 32-bit Windows program. The game code
calls the same functions it called on the console (Dolphin SDK, GX, MusyX);
those are implemented natively on SDL3 and OpenGL. No PowerPC code is
executed: the user's `main.dol` is only loaded for its data sections.

```
src/common     types, main.dol data loader, logging
src/game       reconstructed game modules (one file per original object file)
  battle/        battle system (btl_*.o, d_battle.o)
  efc/           effects and particles
  menu/          menus, map, shops, memory card screens, NPCs
  snd/           Capcom sound driver (slib.a) and MusyX (musyx.a)
src/platform   native platform layer
  host.cpp       SDL3 window, events and hotkeys, frame pacing, command line
  input.cpp      key and controller bindings, controller slots and families,
                 the device used last, button prompt state, host_read_pad
  settings.cpp   settings.ini: key table, loader, writer that keeps the file
  overlay.cpp    Dear ImGui overlay: settings menu (settings_menu.cpp,
                 controls_menu.cpp, settings_tabs.cpp), OSD
  menu_scroll.cpp the settings menu's scrolling with a controller
  menu_ui.cpp    its sliders with steps, texts beside buttons (menu_ui.h: rows, tooltips)
  gx/            GX graphics API on OpenGL
  sdk/           Dolphin SDK subset: OS, DVD, CARD, PAD, MTX, AR/ARQ
  audio.cpp      SDL audio output
  dsp_ax.cpp     AX DSP microcode, high-level emulation
  music_pack.cpp music packs: the player's files instead of the game's songs
                 (audio_decoders.c: miniaudio and stb_vorbis from third_party/)
  music_shuffle.cpp areas, battles and menus play another song (Shuffle music)
  sound_pack.cpp the player's files instead of the game's sound effects
  game_state.cpp what the game shows (battle_speed's battle state), read only
  party_options.cpp Spider after chapter 6, fighters in battle (Party options)
  picture_times.cpp what pictures and game frames cost (battle_speed's pacing)
  refresh_pacing.cpp frame interpolation with VSync: a picture for each refresh
  refresh_clock.cpp when the display's next refreshes come, by the ends of the waits
  picture_log.cpp   --interp-log: every picture and game frame of a run as CSV
  test_display.cpp  --test-swap-block: a simulated display for hidden runs
  movie.cpp      THP movie player (jpeg.cpp: THP's JPEG frames)
  disc_image.cpp first-run extraction of the user's disc image; disc_reader.h
                 reads plain, RVZ/WIA (disc_wia.cpp), GCZ and CISO images
  discord_rpc.cpp      Discord Rich Presence: IPC client of the Discord app
  discord_presence.cpp what the game shows, read for the presence
  quicksave.cpp  quick save, autosave and save slots beside the memory card (Saves)
  achievements.cpp achievements and play statistics, read only (Extras)
  bossrush.cpp   boss rush: story bosses back to back from a saved party (Extras)
  new_game_plus.cpp New Game+: a new game with a cleared game's progress (Extras)
  mechaniloids.cpp the Deployment Center's 24 units, their parts and where both are found (Cheats, New Game+)
  level_limit.cpp New Game+'s level limit: the level table's steps above level 99
  ngplus_enemies.cpp Stronger enemies in New Game+: the level an enemy is raised to, its values there
  run_code.cpp   run codes: one code for the randomizer, the challenge rules, New Game+ and the difficulty
  extras_tab.cpp the settings menu's Extras tab; mini_json.h their files
```

## Memory model

The original data formats and tables hold 32-bit absolute pointers, so the
port is a 32-bit process that keeps the GameCube address layout:

- The main RAM window `0x80000000-0x81800000` is reserved in the process at
  the same addresses (`src/common/dol.h`). The data sections of `main.dol`
  are loaded there unchanged, big-endian, so pointer tables in the original
  data are valid native pointers.
- Global variables (the original `.bss`/`.sbss`) live at their original
  addresses in the same window, in native byte order. They are declared with
  `MMX_BSS(type, name, address)` or reached by address with `G<T>(addr)`
  (`src/common/bss.h`). Every global has exactly one home, and structures
  that the game indexes by byte offset keep their layout.
- File data loaded from the disc (archive memory) stays big-endian.

Code that walks memory by address uses `mem<T>(addr)` and `at<T>(ptr, off)`
from `src/game/memory.h`. They return `MemRef<T>` proxies that pick the byte
order from the address (`be_region`): big-endian for the DOL data, archive
memory, the sound heap, the sound libraries' BSS and their stack frames, the
player/item status block (`0x804A2C94`, saved to the memory card as is) and
the memory card header, native everywhere else. 64-bit values keep the original word order in any
memory, because the game also writes them as two 32-bit halves. `gc<T>(addr)`
turns an original address into a pointer. File structures that are only read
use the `be<T>` wrappers from `src/common/types.h`.

Hand-written consumers read the structures game code hands them as native
data: the `disp_*` draw helpers' matrices, the matrix and vector library
(`gclib.cpp`, `platform/sdk/mtx.cpp`) and the GX matrix, array and light
calls. `draw_poly`'s index lists and `set_vertex_array` pick the byte order
with `is_original_data`, its screen quads and lines (`POLY_DIRECT`, `LINE`)
the one `mem<T>` stores them in (big-endian in a big-endian region: effects
fill them in work buffers in archive memory), texture data and
`disp_sprite2`'s tables are always big-endian. A structure that translated
code writes through `mem<T>` into a big-endian region and a native consumer
then reads comes out byte-swapped: the heat haze (`moyamoya`), the Charge
Shot beams and other battle beams (`beam00_disp`), the afterimages
(`zanzou01`, e.g. Lightning Rod) and the lasers with their light parts
(`laser` -> `lparts000/001/003`: enemy attacks such as Metacrush, the laser
of the chapter 1 opening cut scene `d01040`) drew nothing or stray lines
while `draw_poly` read their quads natively. Two known spots stay consistent
only because both sides are native: `Se_On`/`Se_PanChange` (`slib.cpp`) keep
a `Vec` in their big-endian stack frame and hand it to `PSMTXMultVec`, read
and written natively throughout; a translation that reached that `Vec`
through `mem<T>` would break it. `--check-be` (`src/game/be_check.h`, a test switch) checks the
pointer at each of these consumers and logs the first hit per consumer and
caller (`be-check:` in `mmxcm.log`): the region (with the archive level and
the `alloc_arc_memory` block that holds it), the scene, the caller chain from
the PDB and the first element read natively and byte-swapped, with a guess
which one is plausible (for the quads and lines: words that look the other
way than they are read); a summary of all hits ends the log. Off, each check
is one test of a flag.

## Game code

Each original object file becomes one source file (`gclib.o` ->
`src/game/gclib.cpp`) with the original function names (demangled). Every
function is preceded by a header comment with its original address:

```cpp
// 800240A8 draw_movie__FP6cmd_st
void draw_movie(cmd_st* c) {
```

The game keeps function pointers in its data (task callbacks, tables of
handlers). `src/game/func_table.cpp` maps original code addresses to the
reconstructed functions, generated from those header comments, and
`call_fn` / the task loop dispatch through it.

The game is organised as a tree of tasks (`task_st`), run once per frame by
`task_loop` (`gclib.cpp`); each task has a mode, a work area and a callback.
Systems are reached through their tasks: logos and title (`game.cpp`),
`gamemain.cpp`, the field (`field.cpp`), event scripts (`script*.cpp`),
battles (`battle/`), effects (`efc/`) and menus (`menu/`).

Large parts of `battle/`, `efc/`, `menu/` and `snd/` are generated: local
tooling (not part of the repository) translates decompiler output of the
original functions into C++ that uses the memory accessors above. Corrections
go into the translator so that regenerated code stays correct; hand-written
code lives in `*_manual.cpp`. Where the decompiler output is ambiguous, the
translator checks the original PowerPC code of the function: it tells merged
narrow stores (one wide store in the pseudocode, two `sth` on the console)
from real word stores, truncated word loads from real narrow loads, and the
width of untyped data items. Functions that are not reconstructed yet are
placeholders in `stubs_auto.cpp` that log their first use.

Floating-point code follows the Gekko's rounding: the PowerPC's fused
multiply-add forms go through `ppc_fmadd` and its relatives
(`game/msl_math.h`), which round once like the console. Their
`fused_madd` uses the FMA3 instruction when the CPU has it (`g_cpuFma3`:
CPUID and the OS's AVX state, checked at start-up) and `std::fma` otherwise:
the C runtime's `std::fma` is a software routine on 32-bit x86, about five
times slower, and took a third of the sound phase (the reverb) and about a
third of the game logic's time in the field. IEEE 754 defines the operation
exactly, so both give the same bits; NaN results are rebuilt from the
operands either way (`ppc_nan_result`, now only called for a NaN). Checked
on 60 million random and special operand triples (no difference) and by the
screenshots, frame interpolation counts and sound dumps of the regression
runs.

## Timing

`VIWaitForRetrace` paces the game at 59.94 fields per second (or not at all
with `--turbo`) and advances an emulated clock by one field. OS alarms
(`OSSetAlarm`, `OSSetPeriodicAlarm`) and the audio interface's 5 ms interrupt
fire from that clock, so the sound driver, MusyX and the game run in lockstep
and a run with the same input script is reproducible frame by frame. DVD
reads and memory card operations complete at the next retrace and then run
their callbacks, as asynchronous hardware calls did. With `dvd_timing` a read
completes when the console's drive would have finished it instead: the files'
disc positions come from `sys/fst.bin`, and the drive model is Dolphin's (seek
time from the head travel, rotational latency, CAV read speed and the 1 MiB
read-ahead buffer), so loads take as long as on the console. Drive
completions run in time order with the alarms, a synchronous read waits in
the queue like the others, and the same option times the other transfers the
game waits for: memory card operations (the CARD library's EXI transfers at
Dolphin's card rates, e.g. 40 KiB of system area per mount) and the sample
uploads to ARAM (246 CPU cycles per 32 bytes), where the CPU busy-waits:
`os_cpu_wait` lets the clock, alarms and drive go on, and the next
`VIWaitForRetrace` makes up the retraces that passed. `--console-boot`
(comparison runs) boots in PAL 50 Hz like the console: fields follow the
TV mode of the game's `VIConfigure` calls until the EuRGB60 question.

A frame takes a few ms and the wait for the next one is the rest of the 16.7 ms,
so the controller is read at the end of that wait (`let_go` in `host.cpp`), not
only before it: `pump_events` runs a second time, with everything that belongs to
it (the device in use, the hotkeys, the inputs masked for the menu), and
`game_paused` stops the game there as it does before the wait. It is still the
boundary between two frames, nothing of the emulated machine runs meanwhile. On
the development PC the input a frame uses was 16.7 ms old when the frame was done
and is 2.4 ms old now; with frame interpolation at 144 Hz it was 32 ms old on the
display and is 20 ms old. The first reading stays: the autosave, photo mode and
the pause act on it before the wait, and without a wait (`--turbo`, a slow PC)
there is no second one. `--test-early-input` leaves it out for comparisons.

## Graphics

`src/platform/gx` implements the subset of GX the game uses on OpenGL:
vertex formats and immediate vertex submission, transforms and lighting, TEV
stages (generated shaders), texture formats and TLUTs, EFB copies and
render-to-texture, fog and the final presentation (`gx_present`, scaled to
the window, 4:3 (the widescreen shape with native widescreen) unless `stretch` is set).
Internal resolution is a multiple
of the original (`scale`). Hardware details the game relies on follow the
console: the EFB has no alpha channel (GX_PF_RGB8_Z24), point sizes and line
widths are sixths of a pixel with texture offsets across point sprites,
CMPR uses the console's colour blends, mipmaps come from the stored levels
(with a LOD bias so the higher internal resolution picks the same levels),
`GXPeekZ` reads the depth buffer, fog is evaluated from the screen depth with
the SDK's parameters, lighting is computed in 8-bit integer steps, points and
lines are clipped against a guard band instead of the viewport, and texture
copies go through the copy filter (vertical 16:32:16) and their format
(RGB5A3). The display copy's deflicker filter is optional (`deflicker`).

The game sends its vertices one attribute call at a time (`draw_poly` alone
makes 60000 to 90000 vertices a frame in the field and in cut scenes), so the
vertex path is built for that. `GXBegin` picks a loader for each attribute of
the vertex format (specialised for the component type and byte order of its
array; the same arithmetic as a generic reader) and the vertices are
assembled in place in slots reused from one primitive to the next: each
attribute call writes its attribute's fields in full, and only the field
groups an earlier primitive wrote and this one does not are put back to their
defaults. `draw_poly`'s indexed triangles (types 0, 1, 2 and 7) hand the whole
primitive to `gx_index_vertices` (a port extension: tuples of 16-bit indices
and which element of a tuple each attribute takes), which runs each
attribute's loader in turn for each vertex as the `GX*1x16` calls would (the
same loaders, order and end of the primitive; any other state, such as a
vertex already begun, takes the calls one by one): one call a primitive
instead of one per attribute and vertex, about 0.4 ms a frame less in the
field. The six formats nearly all of those vertices have (three or four
attributes: F32 positions in either byte order, F32 normals, RGBA8 colours,
big-endian F32 texture coordinates; counted in the field, the intro and a
battle) get loops with their loaders called directly
(`index_vertices_fixed`), another 0.4 ms. Draws write their GL vertices
straight into persistent mapped buffers when the driver has them (OpenGL 4.4
/ `ARB_buffer_storage`): a ring of 2^18 vertices in 8 segments, each with a
fence waited for when the writing
comes back to it and set once every draw that reads it is queued (when the
writing has left it; a draw that runs over segment boundaries, up to 98298
vertices for one of quads, fences the segments it starts in and runs through
after its `glDrawArrays`), and frame interpolation's three frame buffers, each
fenced when the frame two after it begins (all its replays queued). Draws
pick their vertices with `glDrawArrays`' first vertex instead of a vertex
layout per draw. Without the extension `glBufferData` /
`glBufferSubData` as before; the GPU gets the same vertices either way
(large uploads through those calls made the NVIDIA driver copy every vertex
and wait for its own thread). A texture is checked for changed data once a
frame (at its first use) with a hash of four interleaved 32-bit FNV-1a lanes
over the same words as before (32-bit multiplies only: a 64-bit hash called a
helper for every word in this 32-bit build).

The settings menu's options only change how the display copy reaches the
window, how textures are sampled or how polygon edges are rasterised (MSAA),
never the game: the screen filter,
integer scaling, brightness and gamma are a separate present pass that runs
only when one of them is not at its default (otherwise the single bilinear
blit stays), forced anisotropic filtering is a texture parameter that is
never written unless switched on, and a live internal resolution change
(`gx_set_scale`) happens between frames: the EFB, its depth buffer, the
display copy and every EFB copy texture are reallocated and the old contents
resampled, so frames after the change match a run started at that scale.

MSAA (`msaa` 2, 4 or 8) adds a multisampled EFB of the same size (colour
RGBA8 and 24-bit depth, both multisample textures). `efb_bind` then binds it,
so every draw and every copy clear (`GXCopyDisp` / `GXCopyTex` with clear)
goes there, and the single-sample EFB becomes its resolve target. Every read
of the EFB resolves first: the display copy resolves straight into the XFB
(one blit; with `deflicker` through `efb_copy_pass`), texture copies
(`texture_copy_efb`, `efb_copy_pass`) resolve the colour into the
single-sample EFB when it changed since the last resolve (`g_msDirty`, set by
draws, clears and movie frames), movie frames (`gx_draw_rgba`) are scaled into
the single-sample EFB and copied from there into every sample, and `GXPeekZ`
(`efb_depth`) reads the pixel's depth samples in a shader and takes the
nearest. A depth blit resolve is implementation-defined (any value between
the samples, possibly a blend of two surfaces); the minimum is always a real
surface's depth, and a pixel that geometry covers even partly never reads as
the far plane, so the lens flare's sky test does not see through an
anti-aliased edge. The game copies only colour (640x448 RGB5A3 frame copies
for its screen effects and shadow passes, `fmb2texture`), never Z, so no
other depth resolve exists. The generated shaders
interpolate colours and texture coordinates at the centroid with MSAA (a pixel
centre outside a partly covered primitive would read neighbouring atlas
texels), so MSAA on and off need programs of their own. Lines are drawn with `GL_MULTISAMPLE`
off (single-sample rasterisation, full coverage of each pixel they touch):
multisampled wide lines are rectangles with the width across the line, so
diagonal ones would be up to 41 % wider than GX draws them (GX, like
single-sample GL, puts the width along the minor axis) and the Action Trigger
frame's bars would get half-covered rows; this way lines match MSAA off pixel
for pixel and keep their stair steps. Points stay multisampled (a square of
the same size either way, only its edges smoothed). A change of the level or of the internal
resolution reallocates the targets in one step (`gx_set_targets`: the old
multisampled EFB resolved, resampled if the scale changes, then copied into
every sample of the new one), so frames after a live change match a run
started with that level, and switching MSAA off removes the multisampled
targets: with `msaa=1` every path is the single-sample one, bit for bit. The
level is limited to what `GL_MAX_SAMPLES`, `GL_MAX_COLOR_TEXTURE_SAMPLES`,
`GL_MAX_DEPTH_TEXTURE_SAMPLES` and (OpenGL 4.2 or ARB_internalformat_query) the
sample counts listed for both formats allow, and to the render target budget
next to the internal resolution (`gx_target_bytes`: 8 bytes per sample and
pixel on top of the 16 of the single-sample targets, 512 MB in all); the
start (`msaa`, `--msaa`) and `--test-msaa` pick from the same levels as the
menu (`allowed_msaa` in host.cpp). With MSAA on, OpenGL errors are logged (8
at most) from the display copies of the first 600 frames after a change of the
render targets and after each MSAA Z peek's readback, not every frame:
`glGetError` waits for the driver's thread (NVIDIA's threaded optimisation).

Native widescreen (`widescreen`, `--widescreen`) is Hor+ inside the GX layer
only: the game keeps drawing and reading back a 640x448 screen
(`GXGetViewportv`, `GXGetProjectionv` and `GXProject` return its own values),
while the EFB, the display copy and full-screen EFB copies are W wide and
the game's 640 columns sit at x (W - 640) / 2 in them. W is 2 x round(240 x
a) for a picture shape a (640x448 fills a 4:3 display; `gx_width_for_aspect`,
gx_present.h): `kGxWideWidth` = 854 for 16:9 (offset 107), `kGxUltraWidth` =
1138 for 21:9 (64:27, the shape of 2560x1080; offset 249),
`kGxSuperUltraWidth` = 1706 for 32:9 (offset 533), and with
`widescreen=auto` the window's shape clamped to 640..1706 (`host_wide_width`,
host.cpp: narrower if the internal resolution does not allow render targets
that wide; `track_auto_wide` asks for a new width once the window kept a new
shape for 10 frames). The numbers below are those of 16:9; every placement
works from `g_efbW` and `g_off`, so the other widths only change the
numbers. The 3D view keeps its vertical field of view and focal
length in pixels, so a point the game projects to x lands at x + 107 and 2D
placed there with `GXProject` stays aligned. `render_draw` gives every draw a
placement (`place_draw`) from the projection, the viewport and, for 2D, its
textures, and draws it with that viewport, scissor and projection instead of
the game's (`apply_pixel_state`, `upload_uniforms`; the shaders do not
change):

- wide: 3D in the full viewport (and the field shadow pass's centred ortho):
  the viewport spans the wide EFB and row 0 of the projection is scaled by
  640/854; scissor edges near the screen's move to the wide EFB's (the battle
  shadow pass's 2..638 becomes 2..852).
- center: 2D with an ordinary texture (menus, HUD, text, logos, title and
  chapter cards) and 3D in a sub viewport (the minimap window): moved by 107,
  scissored to the centre columns like a 4:3 screen, so UI parked off screen
  stays hidden. Over a 3D view the clip is dropped (unclipped), so 2D that
  slides past the 4:3 edge (the Action Trigger's "Ready" lettering, windows
  zooming open) goes on over the side columns instead of ending at an
  invisible line. "Over a 3D view": a perspective 3D draw in the full viewport
  since the last EFB colour clear (a copy's clear), and no opaque cover of the
  whole screen since (a textured full-screen quad without blending, a menu's
  background; a snap panel over the whole screen at full alpha, a fade at its
  end), so menus, loading and title screens keep the clip even when 3D is
  drawn into their frame. A `gx_ws_hint(GX_WS_HINT_UNCLIPPED)` drops it too
  (the lens flare, which follows the sun into the side columns). A menu's
  background (the textured cover) also blanks the side columns, back to the
  copy clear's black, when anything was drawn into them before it since the
  clear (`blank_sides`): in the 4:3 picture it hides all of that (the field
  that keeps being drawn under a save point's save menu), so such a menu gets
  the black sides of a 2D screen.
- snap: untextured 2D and 2D whose textures are all tagged as full-screen
  layers by their TPL chunk name in `gx_tag_texture`, always ("white", the
  panel texture of every fade, flash, letterbox bar and shade; "fwin_00", the
  stage name band; "gnoise"/"gnoise2", the transmission noise) or over a 3D
  view only ("obi_00"/"obi_01"/"obi_02", the battle's help, tutorial, defeat
  and attack name bands, which on the menus' 2D screens stay with the 4:3
  background; "black1", the cover of the ending's epilogue): each vertex
  within a pixel of a screen edge moves to the wide EFB's edge, every other
  one by 107 (on a copy of the vertices, before quads are split, so shared
  vertices stay watertight; the position matrix must keep x separate, else
  center). Only upright rectangles reach out that way (each corner of a quad
  or triangle on its box's sides, horizontal and vertical lines: bars,
  frames); the corners of other shapes (diagonal lines and streaks, chevrons,
  the chapter card's shutters) move by 107 like the rest, so they keep the
  4:3 picture's shape. A panel that reaches past an edge (sliding in or out,
  the chapter card's opening shutters and light streak) is center: the 4:3
  picture's composition, clipped to it (unclipped over a 3D view).
- copy: 2D sampling an EFB copy (blur, glare, focus, heat haze): as snap, and
  the texture coordinates of the copy's stages move with the vertices so the
  copy stays screen-locked; full-width layers drawn a few pixels off (glare 8,
  focus 2) keep that offset from the wide edge (a 16 pixel edge zone); a
  corner past a screen edge stays where it is in the wide EFB, so the heat
  haze's diamonds at the 4:3 edges (`moyamoya`, `efc_manual.cpp`) stretch over
  the side columns with their sampling still screen-locked. A
  single quad showing the whole copy turned (texture coordinates 0 and 1 at
  its corners; the encounter swirl, `btl_enc.cpp`) is drawn as the whole wide
  copy turned: each corner moves away from its partner on the other side by
  107/640 of the side between them, then by 107. Its centre 640 columns then
  match the 4:3 picture pixel for pixel; stretching it would shear it.
- stretch: a single upright quad from edge to edge (fades, flashes, letterbox
  bars, the encounter zoom before it turns) is left as it is and stretched by
  the wide viewport.

HUD at the screen edges (`widescreen_hud=edges` or `16:9`; `center`, the
default, never reaches this): HUD parts that belong to a screen edge are tagged by game code
with `hud_edge(kHudLeft / kHudRight / kHudNone)` (engine.h) around the calls
that queue their draw commands. `alloc_cmd` keeps the tag of each pool
command in a port side table (not game memory; tags are only set with the
option on and `edges`), and `exec_cmd` draws a tagged command with
`gx_ws_hint(GX_WS_HINT_LEFT / RIGHT)` (commands it queues while running
inherit the tag). `place_draw` then gives a 2D draw in the full viewport that
does not reach both screen edges the unclipped placement moved by -107 (left:
the game's x 0 is the wide EFB's x 0) or +107 (right) on top of the centring,
and a draw in a sub viewport (the minimap's 3D window) the center placement
moved the same way, its scissor clipped to the moved 640 columns. 2D that
spans the screen (the stage name band, fades) and 3D in the full viewport keep
their placements, so a tag never stretches or shifts a full-width layer.
With `16:9` the move is at most 107 (the side of a centred 16:9 area:
`Placement::shift`), the same as `edges` up to 16:9 and nearer the centre in
21:9 and 32:9. The
tagged parts: `battle_cockpit` (btl_cockpit_manual.cpp: the party status panel
and the back-up members left, the turn order bar right), `disp_navi` (the
command navigator right, the "change" label over the status panel left),
`xorder_cursor_disp` (the turn order cursors, also drawn by the battle menus
and the analyzer: right, restoring the caller's tag), `disp_fs_navi` (the
Final Strike navigator right, its title, timer and counters left, the marks
over the characters untagged), the field minimap task (`minimap`,
minimap_manual.cpp: frame, 3D map and marks right) and the area name of
`stage_name` (cockpit.cpp: the name right, the band untagged). These generated
functions moved into `*_manual.cpp` files with the translator's bodies and the
tags added, so `gen_module.py` skips them. Whole tasks are tagged without
touching their code: `task_loop` (gclib.cpp) asks `hud_task_edge(func)`
(btl_cockpit_manual.cpp) for each task while tags are on and runs a task it
names with that edge in effect. The battle menus are such tasks, left with
the status panel they sit over: `b_menu_task` (the command list of
`b_menu_main`, the item, Sub Tank and armour lists it dispatches to, the Sub
Tank box and the help line in the help band) and the menus the battle core
starts for a chosen entry (`b_menu_z_sub_tank_task`, `b_menu_z_item_task`,
`b_menu_z_hyper_task`); their target marks over the characters are effect
tasks of their own (efc 44, untagged) and the turn order cursors keep the
right edge (`xorder_cursor_disp`). The help band spans the screen and stays.
Menus, messages, shops, results, the analyzer and the Action Trigger screens
are not tagged and stay centred.

Limits: the snap rules decide per draw and frame, so an upright panel that
slides out over an edge stays with the 4:3 picture while it reaches past the
edge, but reaches out to the wide edge in a frame where its side lands
exactly on the screen edge (within the pixel). The test for a 3D view is a
heuristic (an opaque cover is only seen when it is a single quad over the
whole screen), and 2D anchored to the 3D view that the game itself culls at
the 4:3 edge (damage numbers, markers) still stops there.

`GXCopyTex` of the whole screen copies the whole wide EFB (every copy this
game makes), another rectangle the matching centre columns; `GXPeekZ` reads at
x + 107 (the lens flare's range check in `efc_manual.cpp` admits the side
columns); movie frames (`gx_draw_rgba`) go into the centre, the display copy's
clear leaves black beside them. Game code that maps the screen into the frame
copy asks `gx_ws_on()` / `gx_ws_width()` / `gx_ws_off()` (gx.h): the sea
refraction (`mdl2mdl`, stage 3 areas 5 and 19), the see-through models
(`draw_eob_light`: Axl's Stealth Mode, enemy E19 fading in, `em19_appear_task`;
`draw_eob_light_cube`, which no game code selects), the fish-eye
lens of effects 165/166 (`draw_mdl_gyogan`: its model's texture coordinates
into the frame copy go through a texture matrix, s' = (640 s + 107) / 854;
never drawn in the game: its lens models "ou"/"totu" are only in
`data/effect/ef165.arc`, which nothing loads)
and both shadow lookups (`setup_shadow_projection`: the battle light
frustum's x range times 854/640; the field shadow's texture matrix x scale
times 640/854), each behind `if (gx_ws_on())` with the original code in the
other branch. `--trace-gx` prints each texture's TPL name (chunk/image).
`gx_set_targets_w(scale, samples, width)` switches the width live between frames
like a scale change (the centre columns both widths have are kept, black
beside them; the frame copy is laid out again the same way). The game patches
(sea refraction, see-through models, fish-eye lens, shadow lookups, lens
flare range, `GXPeekZ`, `GXCopyTex`) read `gx_ws_width()` / `gx_ws_off()`
and need nothing per shape; no horizontal culling against the 4:3 view was
found (NPCs are hidden only in a cone behind the camera, rooms by section),
and 32:9 views of rooms, corridors, cut scenes and battles show no missing
objects at the sides. Render target memory grows with W
(`gx_target_bytes_w`, budget 512 MB) and the GL limits per width
(`gx_max_scale`): in 32:9 no internal resolution above 6x fits, a larger
`scale` is lowered at start (`host.cpp`, not written). A live switch to a
fixed shape (or a new internal resolution with one) that does not fit is
refused in `apply_pending_actions` as targets that cannot be created are (the
menu does not offer it; `--test-widescreen` can ask); `auto` narrows itself
instead (at most 1170 wide at 8x, 1528 at 7x), and the Graphics tab counts
each internal resolution, the memory line and the closed Aspect ratio field
with the width `auto` draws at it (`host_wide_width(mode, scale)`). With the option
off `place_draw` is never reached and every path is the original one, bit for
bit.

### Texture packs and dumping

`platform/texture_pack.cpp` reads HD texture packs in Dolphin's custom texture
format and dumps textures under Dolphin's names (`texture_pack`,
`texture_folder`, `texture_dump`). The name is computed in `texture_get`'s
rebuild branch from the texture object as the game set it up, as
`TextureInfo::CalculateTextureName` defines it:
`tex1_{w}x{h}[_m]_{texhash}[_{tluthash}]_{fmt}`. texhash is XXH64 (seed 0;
the xxHash copy compiled into Zstandard, `common/xxhash.h`) over the base
level's bytes in memory, the image padded to whole tiles
(`texture_size`, which is Dolphin's size of the expanded width and height):
game data stays big-endian in this port, so those bytes are the console's.
For CI4 / CI8 / CI14X2 the texels' smallest and largest palette index (both
nibbles of every CI4 byte, CI14X2 as 14-bit big-endian halfwords) give the
palette range whose bytes `tluthash` hashes (the TLUT object's memory; on the
console the same bytes as loaded into TMEM). `_m` marks a mipmap min filter
(GX min filter 2..5, Dolphin's `mipmap_filter != None`), fmt is the GXTexFmt
number, mip levels dump as `_mip<n>`. Verified against Dolphin's own dump of
the same scenes (`work/tools/dolphin_ref.sh` with a private user folder whose
GFX.ini sets `DumpTextures`): the opening (in_intro, 3000 frames: all 54 port
names among Dolphin's 166; the other 112 are THP movie frames, which the port
decodes natively, and 3 textures of a scene the two runs did not reach at the
same time) and the debug battle (in_battle2: 68 shared names including the
`_m` textures with all `_mip` levels and CI4 / CI8 palette hashes; the 7
names only one side has are textures the other run did not reach).

A pack is read when `texture_pack` is on (`init` after the DOL, `rescan` from
the menu): `<folder>/GXRP08`, `GXRE08` and `GXR` (the disc's ID from
`sys/boot.bin`, the other release's, the region-free one), recursively,
`tex1_*.png` by lower-case name, the first file of a name wins, `_arb`
stripped (and remembered). `find` tries the full name, then the `$` wildcard
for the TLUT hash; the PNG (`png_read_rgba`, zlib inflate) is decoded on
first use (in the background in played games, see below) and must have the original's shape (else it is
logged once and skipped); `_mip<n>` files are the pack's levels as long as
each halves the one before. `png_read_rgba` decodes at most 64 megapixels
(16384 a side) and catches allocation failures, so a damaged or huge file is
logged and skipped (`g_failed`) instead of ending the game. Decoded images
stay in a cache keyed by name (256 MB, least recently used out first; an image
larger than the budget is not kept and evicts nothing), so a texture that
comes back after an area change is not decoded again. Images a texture was
drawn with have three quarters of it to themselves: a pack for the whole game
has several times as many images in an area as get drawn, and those that were
only offered (see below) push out each other, not the drawn ones.
`texture_get` uploads the image instead of the decoded levels (level 0; with a
mipmapped original the pack's levels, or `glGenerateMipmap` when it has none)
and samples it in the same UV space; the LOD bias is the texture's own without the internal resolution term
(the natural level for the larger image), with `_arb` the console's level
positions (`log2(efb_scale / pack scale)`, as Dolphin's arbitrary mipmaps;
forced anisotropic filtering stays off for those, since it would move the
levels farther away again).
EFB copies never reach that branch. Button prompt pages (`gx_glyphs`): with
the GameCube prompts (`glyphs::key()` 0) the pack's page is used as it is.
With another controller's prompts the pack's image gets the glyphs first: a
`texture_pack::Edit` (`prompts_edit`), a function with copies of all it needs
(texels, palette, the glyphs' names and shapes), so any thread can run it. It
calls what `glyphs::pack_patch` returns: `patch_pack_page` clears the old
buttons with the same areas and rules as `patch_page`, but on the pack's art
(brought down to the page's size to find the fill, whose colours are blended
in over half a texel at the area's edge), puts kept lines, rings and arrows
back with the pack's own pixels by their coverage, and draws the glyphs at
the pack's scale (at the internal resolution's, 2x or 4x, where that is
finer: the pack's pixels are then repeated). An image that is no whole
multiple of its page is refused (logged): the page falls back to
`glyphs::patch` on the game's own image. So do the two controller diagrams,
which are drawn anew and keep nothing of the page. Without a pack image
`glyphs::patch` runs as before. Dumping decodes and
writes the original levels (before any glyph patch; `png_write_rgba_z`,
zlib's compressor) once per name, skipping files already there. Switching
either option bumps `generation()`, which every cache entry compares, so all
textures are built again on their next use.

Off (the defaults) `init` returns at once, `generation()` stays 0 and
`active()` false: no name is computed, no file read or written, and the
uploads and the LOD bias are the original ones (the bit-identity runs keep
their checksums; with `--texture-dump` too, which writes files but uploads
the same pixels).

**In the background.** A 4x image takes 10 to 70 ms to read, and a new area
needs dozens at its first frame, so played games (`texture_pack_async`, on by
default; automated runs only with `--texture-pack-async`) never wait for one:

- `texture_pack.cpp` owns the worker threads (1 to 3, below normal priority,
  started with the first job and joined in `texture_pack::shutdown`). They
  touch neither the game's memory nor GL: a job carries copied names, paths and
  texel bytes, results are collected by the main thread. Images being decoded
  at one time are limited to 96 MB (from the size in the PNG's header), and
  the decoded cache shrinks from 256 to 64 MB while less than 1 GB of the
  address space is free. A rescan or a switch of the option raises
  `generation()`; queued jobs are dropped and a result of an older generation
  is thrown away.
- `gx/gx_texstream.cpp` (main thread) keeps one stream per game image that has
  a file in the pack: waiting, being read, being uploaded, done. The game's
  `set_texture` (an archive's textures are set up) offers every image
  (`gx_prefetch_texture`): a worker finds its Dolphin name from a copy of the
  bytes, and a match is read before anything draws it. `texture_get` asks
  `want` at a texture's first draw and `poll` at the later ones; until the
  texture is handed over the entry holds the original pixels, with the
  original's LOD bias. A stream belongs to the image's name: when the pixels
  or the palette change while its image is on its way, the next draw asks with
  the new name and the old result is dropped; `texture_invalidate` forgets the
  images in the memory it covers. A button prompt page with another
  controller's prompts has one step more between reading and uploading: a
  worker runs its `Edit`. The edit's key (`glyphs::key()`) belongs to the
  stream, so a change of controller makes a new image; until it is there (a
  frame or two) the page with the old prompts stays, instead of the game's
  page flashing up. Images an edit refused are remembered until the pack is
  read again and count as not there. An edit that runs out of memory
  (`noMemory`) is not a refusal: it is made once more with the cached images
  dropped, as a file's decoding is, and when that fails too the game's page is
  used until the texture is built again (its archive is loaded again, the
  prompts change).
- Images a draw waits for are started while less than 128 MB of them are on
  their way decoded, offers while less than 64 MB of both kinds are, from the
  cache as well as from files. The two are counted apart: a decoded offer waits
  while 128 MB of textures nobody drew yet are prepared, for seconds if nothing
  draws them, and must not hold up the images on the screen. Those go first,
  then the offers whose file was drawn before in the run, then the others.
- Uploads run in `gx_stream_textures` once a frame (`host_frame`, after the
  picture was presented, and the pause loop), for at most a fifth of a frame
  (3.3 ms at 60 Hz) and 32 MB. A level goes up in one `glTexImage2D` when the
  measured upload rate says it fits, else 1 MB of rows at a time. An image that is
  decoded already when it is drawn first (an area visited again) is uploaded by
  the draw, up to twice that time a frame. What large images cost to get rid
  of is spread, too: textures dropped before anything drew them are deleted
  one a frame, decoded images are freed by a worker.

The log says at exit how many images were decoded again although a texture had
been drawn with them before and how many textures were drawn with the original
pixels first; `--perf-log` counts the uploads (`c_tex_stream_kib`).

A render thread would keep the dump's encoding and the pack's names on the main
thread: both happen in `texture_get`, which needs the game's memory as the
frame's commands are built; only the GL uploads would move.

### Shader cache file

Compiling and linking a GX program takes a driver without its own cache about
12 ms (measured: up to six in one frame, 50 to 80 ms). `gx/gx_shadercache.cpp`
keeps the linked programs (`glGetProgramBinary`, OpenGL 4.1 or
`ARB_get_program_binary`; without it nothing happens) in `shader_cache.bin`
beside the exe (`shader_cache`, on by default; automated runs only with
`--shader-cache`). The file's head holds a hash of the driver's vendor,
renderer and version strings, each program is named by the XXH64 of its vertex
and fragment source and carries a checksum. A file of another driver is
ignored and written anew, a damaged one is used up to the damage, and a
program the driver refuses is compiled again; the sources themselves are the
key, so a changed shader generator needs no version number. New programs are
written by the thread of the next section, without it at exit
(`gx_finish_shaders`, before the GL context goes).

### Shaders prepared ahead

The generated sources depend on the lighting channels, texture coordinate
generators, TEV stages, swap tables, alpha test, fog type and point sprite
offsets (`ShaderConfig`, `gx/gx_shader.h`), on MSAA being on (centroid) and, for
skinned meshes in in-between pictures, on frame interpolation. The internal
resolution, the MSAA level, widescreen, the HD font and texture packs change
uniforms, targets and textures, never a source. The game sets all of this up in
a handful of places (`set_render_state`, the draw functions of `mdlware_model.cpp`
and `mdlware_fx.cpp`, `particle.cpp`), so it needs few set-ups:
`gx/gx_shader_states.inc` lists them, one row of digits (`config_text`) each. The
rows hold combiner inputs and operations as numbers, nothing of the disc. The
list is made by `scripts/shader_states.py` from recorded runs
(docs/DEVELOPING.md): the 32 set-ups they drew with, then the same ones with and
without fog (the game has one type, `fog_on`), alpha test (one comparison) and
texture scrolling, which areas and materials switch on their own (`apply_material`),
124 in all. Recorded runs cannot prove that none is missing. A texture coordinate
no combiner stage takes keeps what an earlier draw left there; `current_config`
gives it one fixed value, so that leftovers make no set-ups of their own.

`shader_warmup` (on by default; automated runs only with `--shader-warmup`)
starts a thread at the start of the game (`gx/gx_shaderwarm.cpp`) that has a hidden
window and an OpenGL context sharing the game's, and a priority below it. It
goes through the list and the set-ups learned by this player's own sessions,
loads each program from `shader_cache.bin` or compiles it, and writes the file
right afterwards, so a crash or a killed process loses nothing. When MSAA or
frame interpolation is switched on it does the same for their variants. The main
thread takes finished programs (`shaderwarm::take`, about 0.03 ms); it waits for
one that is being made at that moment, and makes one whose turn has not come
itself, as without the thread. A program made on the main thread is saved by the
thread 10 seconds later, and a file that could not be written (another program had
it open) is tried again with the next save, at the latest at exit. When the driver
refuses the second context or the thread cannot make a program, the main thread
makes them when they are needed (`--test-shader-fail`). A thread with a context of
its own is used instead of `KHR_parallel_shader_compile` because it needs nothing
beyond OpenGL 3.3 (not every driver has the extension) and also reads and writes
the binaries off the main thread.

A set-up the list does not have is drawn as before and learned: it goes to
`shader_cache.bin` as an entry with format 0 (no driver uses it) holding its row.
Such entries outlive a change of the driver, unlike the programs. Version 0.5.0
reads and keeps them as programs nothing asks for. From 16 MB on, programs the
session did not use are left out of the file (those of older versions pile up).

Measured on a Ryzen 7 7800X3D with a GeForce RTX 5070 Ti, both caches empty (the
driver's own cache is kept out by `--test-shader-salt`): the programs compiled on
the main thread after the boot logos, and its longest time for them in one frame:

| Run | Without the thread | With it |
| --- | --- | --- |
| Field and a random battle | 9, 60 ms (six in one frame) | none, 0.7 ms |
| Battle with Hyper Mode | 12, 38 ms (three in one frame) | none, 0.5 ms |
| Boss battle | 14, 26 ms | none, 0.3 ms |

The list's programs take the thread 1.2 to 2 seconds there (10 to 16 ms each, with
other programs running; a PC ten times slower would need about 20 seconds, the
set-ups of the recorded runs first) and about 0.2 seconds from `shader_cache.bin`.
With frame interpolation there are twice as many (2.7 to 3.5 seconds, 3.4 MB in the
file instead of 1.7). The second context needs about 20 MB of memory.

### HD font

`hd_font` (Graphics, off by default; automated runs only with `--hd-font`)
makes text sharp at the internal resolution without new art
(`platform/gx/gx_hdfont.cpp`). Every text of the game is drawn glyph by glyph
by `draw_moji2` (`mdlware_text.cpp`: `print_mes`, `disp_mes2`, `disp_dic2`,
`print_number_font*`, the port's `disp_codes2`) as one quad per glyph from the
font pages `mj01e` (512x512, 24 px cells, 21 a row) or `mj02e` (344x344, 16 px
cells, for 16x16 glyphs) of `common{E,F,G}.arc` (`mj03`..`mj05` are not on
the PAL disc), sampled with nearest filtering. The pages are CI4 with four
colours, the same in all three archives: transparent, a dark outline grey
(51) at alpha 36 (`mj02e`: 109) one pixel around each glyph, a mid grey (123,
opaque: the anti-aliasing steps of the outline font they were drawn from)
and the fill (247); the text colour is the vertex colour times the texel.
The hook is at the texture: `texture_get`'s rebuild branch knows a font page
by its tagged chunk name (`gx_tag_texture`, `texture_name`) and, while
`hdfont::scale()` (the internal resolution factor, 0 when off or at 1x) is
set, hands its decoded level 0 to `hdfont::build` instead of uploading it.
Per glyph cell (edges replicated, so nothing bleeds in from the next cell)
two coverage fields are made: the fill (fill 1, mid grey its share 123/247,
else 0) and everything drawn (alpha above 0). Each is convolved with a box
(the pixel's square) times a Gaussian of sigma 0.4 pixels, separably at the
new size, so a straight edge stays exactly on its pixel border, pixel steps
of diagonals and curves become lines and single-pixel details (the dots of
umlauts) stay above the half level; the half-way contour is drawn again with
one anti-aliased texel (the field's distance from 0.5 over its slope). The
page's colours are put back over it: fill grey at full alpha inside the
fill contour, the outline grey and alpha between the two contours. The page
is uploaded `scale` times larger as RG8 (intensity, alpha; swizzled to
I, I, I, A: half the memory of RGBA8, 32 MiB for `mj01e` at 8x) and sampled
linearly (at the internal resolution each pixel meets one texel's centre as
with the game's nearest sampling; glyphs drawn larger or smaller stay
smooth). The draws are unchanged (same quads, texture coordinates, colours,
blending, the same number of draws: `--perf-log` counts are identical), so
positions, sizes and spacing are the game's. The button prompt pages
(`icon24` and the help pages, `gx_glyphs`) are no font pages and keep their
path. A texture pack image for a font page wins (`hd_font=on`), and the page
is then neither prepared nor built: `gx_prefetch_texture` looks up the name
of a font page at the archive's load, also when the pack's files are read
where they are drawn. With `hd_font=over_pack` (`hdfont::over_pack`, only
while `scale()` is set) the pack is not asked for font pages. The log says
once per page which of the two is shown (`note_pack_page`), and the settings
menu's combo says so while the pack's font wins (`pack_has_font`). Dumping
writes the original
pixels. A page is rebuilt when the setting or the internal resolution
changes: `Entry::hdFontKey` keeps the state asked for at the last upload
(`hdfont::key`: the factor and `over_pack`)
whether the page was rebuilt or not (a pack image, a page `build` refuses),
so those are not uploaded again every draw; `Entry::hdFont` the factor it was
rebuilt at (filter, swizzle). The build itself (`mj01e` about 15 ms at 2x,
50 ms at 4x, 100..150 ms at 6x; `mj02e` 40..80 ms at 6x) runs in the
background from the archive's load: `set_texture` offers every image
without mip levels to `gx_prepare_texture` with its format and palette,
which decodes a font page and starts `hdfont::prepare` (`std::async`);
`texture_get` takes the result at the page's first draw (`hdfont::take`:
same pixels, cell size and factor, else it builds there as before) and
uploads it, so `mj02e` no longer stalls the first command input of a
battle. `mmxcm.log` names each rebuild with its build time and the wait at
its first draw ("... in 82 ms while loading, 0 ms at its first draw"; the
first `mj01e` at boot is drawn about 70 ms before its build ends with
`--turbo`). A prepared page that is not used is dropped when its archive
is freed (`texture_untag_names`) or a pack image replaces it. Off, `scale()`
is 0, nothing is prepared and the font pages take the original upload, so
the bit-identity runs keep their checksums.

### Frame interpolation

`frame_interpolation` shows in-between pictures between two game frames on
displays faster than 60 Hz (`gx_interp.cpp`, host side in `host.cpp`). Facts
it builds on: the game's main loop (`game_main`) runs one `task_loop` and
draws one frame (`disp_section`, `exec_cmd`, `vsync`) per `VIWaitForRetrace`
at 59.94 Hz in the field, in battles, cut scenes, menus and on the title
(the PAL 50 Hz path, which computes every sixth frame without drawing it,
only runs with `--console-boot`: until the 60 Hz question, or throughout
when it is answered with 50 Hz); a frame takes more than one field only while
the CPU waits for a load (`os_cpu_wait`), and the only drawing at half rate is
one model kind of `disp_scl_mdl` (kind 8, drawn every second frame) and the
THP movies (at the rate in their header, about 30 frames a second). A frame
is drawn by the deferred draw commands of `exec_cmd` (64-byte `cmd_st`,
priorities 34 down to 0), presented by `vsync` → `GXCopyDisp` and
`VIWaitForRetrace` → `host_frame`.

Recording (only while the option is on, not while fast-forwarding): every
`render_draw` keeps its GX `State` (deduplicated), its assembled vertices and
an identity; every `GXCopyTex` its parameters; `vsync` hands over the camera
(`g_view`, `0x804A40D0`); at the display copy the EFB the next frame starts
from is kept (the clear colour and depth when `GXCopyDisp` cleared the whole
EFB, as `vsync` does; otherwise a copy of colour and depth, with MSAA
multisampled) and the frame is matched against the one before. A model of
the 3D view (perspective, positions from arrays) is found again by its
identity: its draw command (the command function and the words of its
parameter block that point into the game's memory, such as the object's
matrix, plus the how-many-th command of that identity), its kind and size,
the texture coordinate array it reads (model data), and the how-many-th draw
of that signature in its command. Every other draw (2D, and 3D the CPU
builds: particles, billboards, trails) is found by its look and its place,
because the parameter blocks of those commands point to work areas the game
fills anew each frame (one more draw before them, a damage number or a new
explosion, hands their identities on to the next draws: the LE bar of one
HUD row to the next row, an explosion to the next enemy). Its look is its
kind and size, the textures its TEV stages read and the texture coordinates
of its vertices (a glyph, an image of an atlas, an animation step); its place
is the centre of its vertices in view space (2D: EFB pixels). It is the draw
of its look in the frame before nearest to its place, while that is at the
same place or at most half as far as any other place of the look, both ways;
2D whose look is there more than once (a letter or digit) and that does not
move with the 2D around it (within 48 pixels; two thirds of it moved by the
same step within a pixel: a panel sliding with its text, each glyph often a
command of its own) is taken at that step, or not at all. While recording,
each draw's GL vertices go into a vertex buffer of its frame (three in turn),
so the replays draw them without uploading.

The matching (`match`) runs on a thread of its own (`match_start`, an SDL
thread made on first use and two semaphores): `interp_frame_end` hands it the
frame and goes on (the EFB snapshot, the rest of `GXCopyDisp`, then
`VIWaitForRetrace`'s alarms and sound), and every entry point of
`gx_interp.cpp` that reads or records frames calls `match_join` first, as a
rule `host_frame` asking `gx_interp_blendable`. The job is plain CPU work on
the two frames' records and `match`'s own buffers (no GL, no GX state), run
with the main thread's MXCSR and x87 control word, so it gives the same result
as on the main thread; a job the thread has not taken yet when it is needed
(a busy PC) is done by the main thread itself (an atomic hand-over: queued,
running, done), and an `atexit` handler waits for a job still running at the
exit. `--perf-log` shows the wait as the zone `match_wait`. Two of its
loops are cheaper with the same bits: `vertices_blend` takes four vertices a
step with SSE (their x, y and z transposed into a register each: per vertex
the same single-precision operations; `minps`/`maxps` with the operands in
the order of `std::min`/`std::max`, so a NaN is skipped the same way; the
lanes can differ from one vertex at a time only in the sign of a zero in the
bounding box, which its size does not see), and `move_2d` calls the C
runtime's slow `std::hypot` only for the vertices whose squared move (in
double: the squares exact, the sum rounded once) is within 2^-30 of the
largest (the others' moves are shorter by more than 2^-31 of it, far beyond
`hypot`'s error, so they cannot give the maximum; all moves 0 give +0; a NaN
or infinite difference takes every vertex). A temporary self-check that ran
the old code beside the new on every call (intro, new game, debug battle,
field, menus: 28486 `move_2d` and 64696 `vertices_blend` calls) found no
difference in a bit. In the field (turbo, recording on) the main thread
waited 0.40 ms a frame for the matching with the old loops and 0.11 ms with
the new ones (the sound phase hides about 0.2 ms of it).

A replay (`gx_interp_render(alpha)`, between two frames only) starts from the
EFB the last frame started from, sets the render counters of native
widescreen back to the frame's start and runs the last frame's draws and
copies again: draws found in the frame before (same identity, kind, size,
viewport and projection type, a matrix that did not jump: more than a quarter
of its distance or 40 degrees in perspective, 64 pixels in 2D) get their
position, normal and texture matrices, projection and lights blended (each
axis scaled to the blended length, so turning models keep their size; a
texture matrix of texture coordinates only while it moves them by at most a
quarter of the draw's extent in texture space and 0.25: a step through an
atlas, such as the charge shot's streaks moving 1/8 of their texture a frame,
keeps the last frame's image instead of showing parts of two); meshes
whose vertices changed (skinned on the CPU, in world space) blend their
positions and normals in the vertex shader from both frames' buffers (a
shader variant only replays use, also prepared ahead); 2D whose vertices moved up to 32 pixels is
blended on the CPU; 2D (matrices and vertices) only from its second frame of
motion on and while it moves at most twice as far (plus 2 pixels) as in the
frame before (a menu cursor stepping to the next entry, a pulsing one too,
keeps the step); other perspective draws
of the full view get the camera's blend (`blended view × inverse(last
view)`: new particles, objects that just appeared); everything else is drawn
as recorded. EFB copies of a replay go to textures of its own; a copy texture
the frame overwrote is sampled as it was before the frame's first copy into
it (kept at that copy) until the replay makes its own. The replay ends in its
own display copy, the EFB is put back as the frame left it, and `g` and the
counters are restored. Textures are not hash-checked in a replay (a replay
must not mark a texture checked for the next frame). So the game, its display
copy and screenshots stay as they are: with the option on (`--frame-interp`,
`--interp-shots`) the game's frames are bit-identical without MSAA. With MSAA
single pixels of some frames differ by 1 of 255 (the GPU's multisample
results; two runs without the option already differ that way, so MSAA
pictures are not compared bit for bit). Keeping only the clear values at the
display copy spares a copy of the (multisampled) EFB each frame.

No blend (the plain display copy) for a frame after a camera cut (the view
turned by more than 30 degrees or moved more than 1500 units, the field of
view changed by a fifth, the camera moved more than 300 units or turned more
than 10 degrees and six times as far as in the frame before, more than half
of the models jumped or three quarters are not in the frame before, the
models found whose centre is on the screen in both frames moved a screen half
across or grew or shrank by half on the screen: models beside the camera, such
as the walls of a corridor, project far off the screen and move far there with
a small turn), a movie frame (`gx_draw_rgba`), more than 250000 vertices, other
render targets (`gx_set_targets` resets the record). Such a frame is shown at
once and held until the next one.

Host side: the picture at time t blends the last two frames at (t − the
newest frame's release) / its frame time (`frame_period`, with battle_speed),
where the release is the scheduled time the game was let go to compute it, so
the newest frame is reached when the game is let go for the next one: one
game frame of added latency (16.7 ms at the most, the motion towards a frame
starts with the next picture). Pictures come from a present clock at
`frame_interpolation_rate` (auto: the display's refresh rate, with VSync never
above it) while `host_frame` waits for the next frame; a picture that would
still be drawn or shown when the next frame is due waits (it would hold the
game back): the smoothed time of a whole picture (drawing, overlay, swap),
with VSync one refresh period more (the swap may wait for the next refresh).
No picture can be shown while the game computes a frame (one thread does
both), so a picture due then would come late by up to that frame's time.
When a game frame (the third longest of the last 32, from being let go to
`host_frame`) and a picture fit into a picture period, the game is let go
early instead, right after the picture before the next one would fall into
its frame: up to a picture period before its time, so it can be done before
that picture. Its clock, the next frame's time and the blend's time base stay
as scheduled; that picture, due less than a picture's time before the frame's
time, shows the frame before it (blend position below 0). With longer frames
(a slow or busy PC, VSync) the game is let go at its time as before. It only
helps while frames stay well under a picture period (at 144 pictures a
second, 6.9 ms with the picture): on a busy PC it rarely applies (in one run
under load 18 of 1801 pictures showed a frame let go early), and its gain on
a quiet PC is not measured on its own.

With pictures that wait for the display (VSync, set here or forced in the
driver) the clock is the wrong guide: a refresh had to be kept free before each
game frame, so at 144 Hz about 64 pictures a second were shown and 56 % of the
refreshes repeated one. There `RefreshPacing` (`refresh_pacing.cpp`) shows one
picture for each refresh, still from the one thread. The ends of the waits tell
when the refreshes are (`RefreshClock`). `finish_swap` waits for a fence after
each swap: some drivers return from the swap at once and wait in the drawing
after it, others take two or three pictures in advance, each a refresh of
latency. So the refresh the next swap waits for is known, its picture shows the
game's time half a refresh before it, and the game is let go right after the
last picture that does not need the next frame, within about a refresh of its
time (its clock stays as scheduled). A game frame then falls between two
refreshes and must fit there with the first picture after it. A wait's end that
comes late (Windows wakes the thread up to some ms after the refresh) must not
move the clock: the next picture's refresh is always the first one after the
last return, the phase and the step follow only ends near a refresh (three in a
row that agree on another phase move it there), and no picture shows an earlier
time than the one before it.

It gives up, and the clock paces the pictures as above, when a game frame and a
picture (the medians of the last ones) do not fit into a refresh, when more than
about 30 % of the pictures miss theirs or when the game stays behind its
schedule; it tries again after 5 seconds, then 10, then every 15. Pictures that
turn out not to wait (VSync off here or in the driver, a covered window) end it
after a dozen. That try is made once with VSync off, unless swaps are seen to
wait, and otherwise repeated after 5 seconds, then 10, up to a minute; the
window coming to the front, another display or VSync setting start it at once.
It is not used with a `frame_interpolation_rate` below the display's rate, and
starts anew after the menu, fast-forward and loading. `--interp-clock` switches
it off for comparisons.

A present thread with a GL context of its own was built and measured as well: as
even on this PC, but with about 46 % more CPU time, no newer input, and a
picture rate that ran away without VSync; its one advantage is a slow PC (8 ms a
frame: still every refresh), so it was not taken.

A frame that cannot be blended is shown at once and held; retraces without a
new frame after it (the game loading or waiting for the disc) show the
display copy again at the present clock, so the overlay's messages, the
frame rate and the GBA corner keep running. The game's own clock and input
are unchanged.

Timed presses (`frame_interpolation_timed_inputs=off`, the default): while an
Action Trigger or a Final Strike reads the controller
(`game_state::input_phase`, read-only: a task of the table whose step, task
+0x18, is in its input range; the steps were read off the task functions'
controller reads: `pl00_act_trg` 2..3 (wait for A, charge while held),
`pl01_act_trg` 4, `pl02`..`pl04` 3, `pl05`/`pl06` 4, `pl07` 2..3, `pl08`/`pl09`
3, `b_final_strike` 1, the target choice and the attack presses while its
timer at battle work +0x1D91A4 runs; the intro steps before and the attack
or the results after are not part of it), `interp_update` turns the pictures
off for now: `host_frame` presents the newest frame at once
(`present_due`, as without the option) and keeps recording, so the frame
before is always the neighbouring one. Checked at `host_frame`, after the
frame's tasks ran: the frame whose task entered the input step is the first
one shown at once, the frame that left it the first one blended again
(`--interp-log` writes the pictures shown at once too; with `--trace-tasks 1`
the task's steps line up with the `off for now ... at frame N` / `on ...
(timed presses over) at frame N` lines). Going off drops the latency at once
(the newest frame replaces a picture about 0.9 of the way to the frame
before). Coming back, the picture would have to stand still for a frame to
get its frame of latency back; instead `g_interpEase` starts at 1 and falls
by 1/8 with each new frame, and each picture's blend position a becomes
ease + (1 - ease) × a: the first frame is shown at once and held as before.
For about 8 frames after that the pictures still step mostly at the game's
frame rate: at each new frame the picture jumps ease (7/8, 6/8, ...) of a
frame ahead, and within the frame it moves at only 1 - ease of the speed, so
the in-between motion grows back from 1/8 to the full speed. Over a whole
frame the picture moves at 7/8 of the speed on average, which wins back 1/8
of a frame of latency each frame. Measured with `--interp-log` at 144 Hz (the
picture's time on the frames' time line from one picture to the next): X's
Action Trigger 14.6, then 0.9 ms; an Action Trigger of the party battle with
Marino and Cinnamon (`marino_cinnamon_at`) 15.3, 0.9, 13.8, 1.7, 12.2, 2.6,
2.6, 11.5 ms, even 6.9 ms steps after about 8 frames. Never backwards, and
after that first frame never held for a whole frame, so no worse than without
frame interpolation. The pacing is untouched: no early release while off, the
clock and the frames' times stay as scheduled. Off while fast-forwarding (the record is dropped and
starts again after it), with `--turbo`, and when the game's rate reaches the picture rate (battle_speed
300 at 144 Hz); switching the option off drops the record, its buffers and
the in-between display copy.

### Photo mode

Photo mode (`platform/photo_mode.cpp`, `gx_photo_*` in `gx_interp.cpp`) draws
the last game frame again from a free camera while the game waits. It reuses
frame interpolation's record instead of keeping a frame of its own: the
record already holds everything a frame needs to be drawn again (every draw's
GX state and assembled vertices, its GL vertices in a buffer of the frame,
the EFB copies, the EFB the frame started from) and the replay machinery that
leaves the game's state alone (its own copy textures and display copy, the
EFB and the widescreen counters given back). A second recorder would
duplicate all of that.

Entering: the photo mode hotkey (`hotkey_photo_mode`, `pad_hotkey_photo_mode`, or
both stick clicks of a controller while neither is bound to anything in its
profile, a hotkey included, `photo_mode::pad_button`) switches recording on
(`gx_interp_enable`; `interp_update` keeps it on while
`photo_mode::recording()`, fast-forward or not). Photo mode starts at the
frame boundary (`photo_mode::frame_end` in `host_frame`) once the last frame
and the one before it are complete (`gx_photo_info().ready`: the replay
starts from the EFB the frame before left), at once while frame
interpolation records, else after two game frames (eight at most, then it
shows the display copy). The pause key's pause lets those frames run
(`game_paused` ignores it while photo mode waits) and holds the game again
afterwards. While photo mode is on, `game_paused()` is true and `pause_loop`
draws `photo_mode::update()`'s picture instead of the display copy: nothing
of the emulated machine runs, as with the pause key. Leaving masks the held
inputs (Esc is the game's Start) and the next `interp_update` drops the record
again when frame interpolation is off. The controller's screenshot, back, HUD
and reset buttons are the game's A, B, X and Y in the binding profile's own
layout (`face_button`: positions on standard controllers through
`input::physical_source`, so `nintendo_buttons=label` swaps them on Nintendo
controllers; the labels on GameCube controllers), and the help panel names
every control with `input::glyph_label` for player 1's controller's family.
A `--test-photo` script that ends without leaving photo mode ends it in an
automated run (a warning in the log), since nothing else would leave the
pause loop.

Drawing (`gx_photo_render`): the last frame's ops replayed like
`gx_interp_render` without a blend, each draw by its part, from the priority
of the draw command that made it (`exec_cmd` passes it with
`gx_interp_cmd(func, data, prio)`; priorities run from 34 down to 0 with
`disp_section`'s sections between them):

- 32 and above, the shadow pass (section 0's light view, the casters at 33,
  section 1's copy into the frame copy at 32): drawn as recorded, so the
  shadow texture is the game's (the battle's light frustum is a perspective
  in the full viewport; without the priority it would look like the scene).
- 10 to 31, the scene: a perspective draw in the full viewport gets the
  photo camera; 2D whose TEV reads an EFB copy (the frame copy: glare, focus,
  blur, heat haze) is drawn as recorded, so it works on the copy of the new
  view the replay made; any other 2D counts as HUD.
- 9 and below (section 11 sets the window projection at 9): menus, windows,
  the HUD and their 3D (the minimap), and draws in a sub viewport.

HUD draws are skipped unless the HUD is shown (H), then drawn as recorded.
The photo camera is an eye-space transform D = [Rᵀ | −Rᵀc] (R the camera's
axes and c its position in the game's eye space; the original view is the
identity): every position matrix becomes D·M, every normal matrix and light
direction is turned by Rᵀ, every light position goes through D (GX lights
are in eye space), and the zoom scales the projection's rows 0 and 1 (the
focal length around the projection centre). Texture coordinates generated
from positions or normals read the object-space ones through texture
matrices the game built, so projected shadows stay on the ground and sphere
maps keep the original camera's reflection. The world's up axis in eye space
is the view matrix's (`g_view`, handed over by `vsync`) second column, with
the sign that points up on the screen (this game's world has y down): yaw
turns about it, pitch and roll about the camera's own axes. Native
widescreen's placement, MSAA and the guard band apply to the replayed draws
as to the game's.

The picture goes into frame interpolation's in-between display copy
(`interp_xfb_framebuffer`), which `gx_present_interp` shows and
`gx_interp_read` reads (the screenshot key's `MMXCM_PC_photo_*.png`, at the
internal resolution and the widescreen width). The overlay draws the help
panel (window only, never in a picture) and, only with the HUD shown, the
frame rate, notifications, popups and the GBA radar's corner picture. A
movie frame (`gx_draw_rgba` is not recorded) or a frame with more than
250000 vertices cannot be drawn again: the display copy is shown and the
panel says so. A high-resolution capture is not offered: the record's EFB
snapshot and copy textures are at the internal resolution, and new render
targets reset the record.

Verification (`--test-photo F:FILE`, [DEVELOPING.md](DEVELOPING.md#picture)):
the battle of `--boot 4` (in_battle2), the field from the user's quick save and two scenes of the
opening cut scene (`--boot 6`, demo 0) seen from moved, turned, rolled and
zoomed cameras with the HUD hidden and shown, in 4:3, 16:9 with MSAA 4 and
frame interpolation at 144 pictures a second, and 32:9 with MSAA 4; the
classification (`dump`) matches the sections (battle: 3 shadow-pass draws
at 33, the scene at 27/23/19, the HUD at 5..2). After a session the game
continues with the same frames: in_battle2's picture at frame 1500 and the
field's at frame 1400 keep their checksums, and of the RAM window at frames
1450 and 1499 the only words that differ from a run without photo mode (apart
from the ~5500 bytes that differ between any two runs) are 38 / 39 host heap
addresses stored in game memory (native or big-endian), whose values move
with the record's allocations.
Without the key nothing of it runs: `photo_mode::recording()` is false, the
priority is only kept while recording, and the bit-identity runs keep their
checksums.

## Host, settings and the overlay

`host_frame` is the frame boundary: it presents, pumps events and paces.
While the settings menu (F1 / a controller's Back button) is open, or the
game is paused with the pause key or in the background, the game
waits inside `host_frame`, so nothing of the emulated machine runs (its
clock, sound interrupts and drive callbacks all run on the main thread); the
audio device is paused and pacing restarts afterwards. Changes that need GL
or window work (display mode, window size, internal resolution, MSAA, widescreen) are requested
by the menu and carried out there between frames. Inputs held when the menu
closes stay ignored by `host_read_pad` until released, so the key that
closed it does not reach the game. `settings.cpp` holds one table of keys:
the loader (BOM, trimmed keys and values, last occurrence wins, invalid
values fall back with a warning) and a writer that re-reads the file and
replaces only the changed keys' lines (comments, unknown keys and line
endings stay, missing keys are appended with their comment, written through
a temporary file). Automated runs (`--frames`, `--hidden`, `--input`,
`--turbo`, `--shot-every`, `--screenshot`) create no overlay, never write
`settings.ini` and reset every key added with the menu (`Def::menuKey`) to
its default, so none of those options reach their screenshots. The older
keys (`scale`, `width`, `height`, `fullscreen`, `stretch`, `deflicker`,
`language`, `dvd_timing`, `path`) apply as before the menu, because the
comparison folders set `deflicker=1` in their `settings.ini`; the menu can
write them too (Apply saves `scale`), so comparison runs need a folder nobody
plays from, and the log lists each of them that differs from its default.
`--test-settings`, `--open-settings N` and `--window-shot FILE` exercise the
menu and the window output in such runs.

Anti-aliasing comes in two kinds that combine: MSAA (`msaa`, see Graphics;
it waits for Apply like the internal resolution and both are carried out in
one reallocation between frames) and supersampling, an internal resolution
above the window size with the Area screen filter. `--msaa N` sets the level
in automated runs, `--test-msaa F:N` switches it live after frame F.

Keys the game reads while it runs (`language` through `OSGetLanguage`,
`dvd_timing` in the DVD and card code) are `Apply::Restart`: the menu saves
the new value for the next start (`settings::next`) and the running game
keeps the old one. The comfort options never touch the emulated machine:
fast-forward only shortens or skips the pacing in `host_frame` (at 2x to 4x
the audio stream's frequency ratio follows, so the sound plays faster
instead of overflowing), the master volume and the mutes are the output
stream's gain (nothing is called at the defaults; `--dump-audio` records
before it), and the screenshot key reads the display copy like
`--screenshot` does. `battle_speed` is the same pacing gated on the battle
state (`game_state.cpp`: the battle core task, or `g_gameMode` 8 under
`gamemain`), so the game computes the very same frames, only faster: the
period shrinks by the factor, except while an Action Trigger
(`pl00_act_trg` … `pl09_act_trg`, started by `b_act_trg` from the table at
`0x8032B8FC`) or a Final Strike (`b_final_strike`) reads the presses it counts
in frames, and shortly before. `kInputPhases` names the steps (task +0x18) of
each of these tasks that read the controller, checked against every `g_pad`
access in them, and how the step before ends, for the lead-in: from the "Go"
of `disp_at_ready_go` (32 frames), 30 frames before the camera sequence's event
that ends the step (`b_seq`: X and his Ultimate Armor, Spider, Marino). The
Final Strike's question (`b_fs_check`, step 1: the target and A within 180
frames, battle work +1937840) is timed as well, and so is the time from its
answer until the strike's task starts (`strike_coming`). The Final Strike and
X's Fire armour play their last blows out after their time is up, in the same
step: there the timer (battle work +1937828, task +32) ends the phase. The speed
needs a PC that computes that many frames: 2x is 120 battle frames a second, 3x
180; the test PC computes 440 to 670 in the debug battle.

`present_due` chooses the frames shown above 1x. Where the swap returns at once
it is the frame nearest to each field by the clock (59.94 a second, whatever
rate the PC reaches). Where a picture waits for the display (`pictures_wait`:
VSync on, or one of the last pictures waited more than 2 ms, as with VSync
forced in the driver) the clock cannot choose: after a wait of a refresh every
frame is a field late, so every frame was shown, waited in its turn, and 2x and
3x fell to 1x for as long as a display near 60 Hz kept that phase to the field.
There one frame is shown for each field of the game's own time
(`g_owedFields`), the frames between two pictures make up for the wait, and the
schedule (`g_nextFrame`) forgives up to 4 fields of lateness at every speed
instead of 4 frames.

`PictureTimes` (`picture_times.cpp`) measures what the pictures and the game's
frames cost. Some drivers do not wait in the swap but in the first drawing
after it. That wait is the time the frame after a picture takes longer than a
frame that follows none, two pictures in a row (one alone built a texture or a
shader) and on average over the last pictures (`m_steady`: with VSync off, frame
times that go up and down by 2 or 3 ms looked like waits, and a slow PC showed
50 pictures a second instead of 60); while every frame is shown, a picture is
left out now and then to know that time (`leaveOut`: at first, half a second
after the frames get slower, else every 4 seconds, or 8 while nothing changes:
when a heavy scene ends, a hidden wait takes the place of its work, and only
this shows it). A game that is
late all the same (`leave_out`: the wait for one more picture could take it
past the 4 fields) weighs each picture (`another_frame_pays`): a picture waits
for whole refreshes of the display, so another frame before it pays only when
more frames a refresh come out of it. At 60 Hz a PC with 8 ms a frame shows
every third frame (1.5x, 30 pictures a second), one with 12 ms every frame (1x
either way). To begin with several frames a picture takes more time to spare
than to go on with it (1 ms and 0.3 ms at 60 Hz), so that a PC between the two
(about 11 ms) does not switch many times a second. A picture is left out only
while the next one is expected within
about two fields of the last (30 a second at 60 Hz); a frame that takes longer
than expected can still make it a refresh later, which happens near 16 ms a
frame. The waits themselves tell the exceptions: drivers that take several
pictures at once and displays with a variable refresh rate (a picture then
waits only when it comes too soon), a display that runs slower than its mode
says, and a graphics card that falls behind and makes a picture wait for all
the frames before it. In-between pictures of frame interpolation follow the
same rules while the game's clock paces them (`RefreshPacing` does not need them), and fast-forward does under a driver that forces VSync.
`--test-swap-block` simulates all of these (59.94 to 60.02 Hz at 2x: 1.0x to
1.2x before, 2.0x now; 3x likewise). `log_slow_stretch` names 120 battle frames
below 85 % of the speed in the log with the waits, the computing time and the
textures and shaders built in them (`perf::kept`, the two zones that are always
counted).

The game makes its sound in step with its frames (the AI timer counts emulated
time), so the output's frequency ratio is the speed reached, not the one
asked for (fixed fast-forward speeds as well): `reached_speed` is the mean of
about the last 0.35 s from picture to picture (`PictureTimes::rate`: with VSync
a slow PC shows pictures 1, 2 or 3 refreshes apart, and the pitch must not
follow that), and `audio::set_speed` takes it (up to the speed asked for) and
nudges it by up to 5 % toward 80 ms of waiting sound, never below 1 (the drop
limit of `output_push` is 200 ms of playing time then, 100 ms at 1x). Back at
1x the waiting sound first plays out at the speed it was made for, down to
20 ms and what the output takes in one frame; fast-forward without a speed
limit goes back to 1x at once, because its sound never runs out.
`text_speed` is an option inside the game code: `print_mes`
(`mdlware_text.cpp`) reveals 3 glyphs a frame or the whole page on pages that wait for A, which changes
when a page is complete. The difficulty options are the others (below). The volumes of music, sound effects and voices act
per AX voice (see Sound), the movie volume on the movie queue.

`input.cpp` turns the keyboard, the controllers and the input script into
`PADStatus` through binding tables (`key_*`, `pad_*`, `hotkey_*`, `pad_hotkey_*`
in `settings.ini`, `input::Bindings` in `HostConfig`). The defaults are the
original fixed mapping and `compose()` keeps its arithmetic (keys tilt the
stick by 100, controller sticks by 110 and win when tilted further, triggers
are analog with the digital bit above 200), so the game reads the same
controller state as before. When the Controls tab waits for a binding, every
key, controller button and stick motion goes to it first
(`overlay::capture_event`) and the menu's controller navigation stays off
until no button is held, so the captured press does not also act in the
menu. The other way round the press that chose the slot must not be captured:
an input that any controller holds when the wait begins binds only after a
release, and with more than one controller nothing binds for the first 150 ms
(`input::kEchoMs`), because a controller that SDL sees twice (DS4Windows without
hiding the original) can report that press again a frame later. For the same
reason a second Back within that time from another controller is dropped
(`back_echo` in `host.cpp`): it would close the menu that the first one opened.

Hotkeys on a controller (`PadBindings::hotkeys`, one input each, empty by
default; `pad_hotkey_*` and, for GameCube controllers, `pad_gc_hotkey_*`) are
pressed by events and released by state. `pump_events` gives every button press
and axis motion to `input::pad_hotkeys`, which knows the stick directions and
triggers that are pushed and names the hotkeys a new press belongs to: only for
slot 0, once for a controller that SDL sees twice, not for the GBA layer's
inputs while its button is held and not for Z and Start together. `pad_input` in
`host.cpp` then does what the key does (`hotkey_pressed`), unless the settings
menu or a dialog is open. In photo mode only the photo mode and the screenshot
hotkey act, and only on a button that photo mode does not read itself
(`photo_mode::pad_hotkey`). Fast-forward by holding keeps the press
(`input::hold_pad_hotkey`) with the controller's id and its input, and every
pump asks the controller whether it is still down there: a release, an unplugged
controller or a changed binding ends it, also while the game waits. Until then
`ff_held` is the one place that decides, from the keys, these presses and the
focus. Nothing is masked for the game: a button that is only a hotkey is bound
to no GameCube input, and one bound to both does both.

Each controller gets a family when it connects (`input::Family`: Xbox,
DualShock 4, DualSense, Switch Pro, Switch 2 Pro, Wii U Pro, GameCube,
generic; from SDL's type, the USB IDs, the GUID's driver byte and the name).
The family picks the binding profile: GameCube controllers use `pad_gc_*`
(1:1 as labelled, the trigger with its click on L / R: the analog value from
the trigger, the digital bit from the click), every other one `pad_*`, where
`nintendo_buttons=label` swaps the face buttons of Nintendo controllers.
`input::note_event` sees every event first: a key bound to a GameCube input,
a controller button, a stick or trigger past half or a touchpad touch makes
that device the one used last, and a controller that is used moves to slot 0
(player 1) unless `pad_device` keeps another there or player 1's controller is
in use too (used within 400 ms, or holding the same input: tools such as
DS4Windows or BetterJoy make SDL see one controller twice, and both report
each input at once); a move is undone when the controller it replaced
reports within 150 ms, and only then do the prompts follow. `input::frame_update`
(once per frame, also while paused) watches the GameCube menu chord (Z +
Start for a second; both are masked from the game while held together) and
rebuilds `input::glyphs()`: the prompt set (`button_prompts`, always the
GameCube set in automated runs unless `--glyphs`), the device used last and
the binding of every GameCube input resolved to the physical input on that
device. `input::glyph_generation()` changes when the images change (not for
another device with the same images), for the code that redraws the game's
button images (below). SDL reaches the Switch 2 Pro Controller and the
GameCube adapters through libusb (`work/deps/libusb`, loaded at runtime;
automated runs leave libusb and SDL's Wii driver off, so they never hold an
adapter that Dolphin or the game played meanwhile needs); `--test-pad F` attaches a virtual SDL controller with a
family's USB IDs so the detection and the binding profiles can be tested
without hardware.

`pad_feedback.cpp` drives what player 1's controller has beyond the
motor: the DualSense / DualShock 4 light bar (`SDL_SetGamepadLED`), the
DualSense's adaptive triggers (`SDL_SendGamepadEffect` with the 47 bytes
that follow the report id of the controller's output report: byte 0 the
valid flags, 0x04 right and 0x08 left trigger effect, bytes 10..20 the
right and 21..31 the left effect; the modes are the documented ones, 0x05
off, 0x21 feedback, 0x25 weapon, 0x26 vibration, over ten zones of the
trigger's travel) and the trigger motors of Xbox One / Series controllers
(`SDL_RumbleGamepadTriggers`). Only those families get anything, and only
when SDL reports the capability. Once per game frame (`host_frame`, after
the frame ran) it reads the scene from game memory, read-only, as the
achievements do: the battle core task (`battle_core` / `battle_pause`, the
turn phase byte +25 of `b_player_turn`: 1 the command input, 0x41
`b_hyper_mode`), the acting unit (battle work +614712) and its unit (+2 the
character, +336 / +344 the life energy and its maximum, +584 Hyper Mode: 1
or 2 while on, set by `b_hyper_mode`, cleared by `b_cool_down`, +42824
Weapon Energy), the party list and the status blocks (+12 / +20 life
energy) for the field leader, the Action Trigger tasks with
`game_state::input_phase`, and the field's walking state (`g_gameMode` 7,
no `g_pauseCount`, `g_dispMode` below 2, `g_plMode` 0 / 1, no event camera).
What L, R and Z do decides the effects: in the command input
(`b_player_turn` phase 1) R starts the Action Trigger and is refused below
50 Weapon Energy, L calls `b_player_chg` (more than three members), Z the
shortcut of the options; while walking L / R turn the camera behind the
player; Spider's card game (`pl02_act_trg`) draws new cards with R; menus
turn pages with them, so the triggers relax there. The effect of a trigger
follows the GameCube control its axis is bound to (`pad_*` / `pad_gc_*`).
The game counts L / R as pressed from the analog value 0x40 of 255 on
(`get_control`: a quarter of the travel; the digital bit `input.cpp` sets
above 200 is not what it reads), so the weapon effects start at zone 2, the
first one the mode allows, and the effect changes in the frame the press is
taken (a `--test-pad-input` pull to 20000 of 32767 turns the field camera).
The light bar's low life energy flash follows real time (333 ms a colour),
not game frames, so fast-forward and `battle_speed` do not speed it up.
The moments (an Action Trigger fired or refused, a party change, Hyper Mode
starting, the field camera, new cards) come from `g_pad[0].trig` of the
frame that ran, taken in the scene before it, and only for the trigger
that is pulled (a key press pulses nothing); a DualSense trigger then
vibrates for a few frames, an Xbox trigger motor runs for 40..350 ms at
`rumble_strength`. Reports go out only when something changes; the pause
loop, a window without the focus, the title screen and shutdown relax the
triggers and stop the motors, shutdown also gives the light bar SDL's
colour for the controller's player index back and waits 60 ms, since SDL
drops queued reports when it quits. Automated runs send nothing unless
`--test-pad-feedback`, and then only to virtual controllers: the
`--test-pad` controllers get SDL's `SetLED`, `SendEffect` and
`RumbleTriggers` callbacks, which log what they receive.

The button images (`platform/gx/gx_glyphs.cpp`) are replaced on the texture
upload: `set_texture` tags every TPL image with its chunk name, size and the
archive language (`gx_tag_texture`), and `texture_get` hands the decoded
level 0 of a tagged glyph table page (`icon24` for the text icons,
`bwin_w01`, `at_p00`..`at_p09`, `swin_c01`, `swin_w03`, `room00`, `help_2a`,
`title_p0`, the help pages `help_00`, `help_00a`, `help_03`..`help_1d`) to
`glyphs::patch` before `glTexImage2D`. Each button image of the page is
cleared (made transparent, or where it lies on other art, its own colours are
filled in from the art around it; in the lossy help screenshots every pixel
of the area is filled in from its surroundings and smoothed, or each row from
the art left and right of it for bars and striped headers, or from given
donor columns of the row where the art beside the button is a frame, a ring
or text) and redrawn procedurally (signed-distance shapes and a stroke font,
antialiased) as the control bound to that GameCube input on the device used
last; the page is uploaded at the internal resolution's scale (1x, 2x or 4x;
all pages use nearest sampling, so the rest of the art samples as before). An
entry's cleared area can be limited to a tilted ellipse around the old
button (the round A buttons, the slanted kidney-shaped X / Y buttons, the
C stick), so the art around it stays untouched. Pixels of arrows, number
rings or frame lines over the button (by colour) are put back over the new
glyph, and these colours and their anti-aliased edges are no source of the
fill (no green haze from a frame line); with `kKeepOutside` only those outside
the ellipse, so the old button's own pixels of that colour stay cleared. A
glyph that does not fill its box where the old button was large (key caps,
the D-pad in Cinnamon's C stick place) sits on a plate of the button's size.
A page is found by its chunk name and size: the French and German copies of
some help screenshots are smaller (`scaled` derives their entries), and
entries can be limited to languages where a screenshot differs. The field
and battle controls pages (`help_00` / `help_00a`, nothing but the GameCube
photo and the green callout lines; the labels are game text) are drawn anew
(`draw_diagram`): a schematic body for the device's layout (Xbox and Switch
Pro: left stick high; PlayStation: both sticks low, a touchpad; Wii U Pro:
both sticks high above the D-pad and the face buttons; spots for both sticks,
the D-pad, the face button diamond, shoulders, triggers, start / back; a key
cap per GameCube input on a plate for the keyboard, four caps for a stick or
the D-pad), each label's GameCube inputs resolved to the spot of the physical
input bound to them (a label whose first input has no binding points at its
second), and the lines routed on a 2-texel grid by an A* search (from the end
of each label's underline, past the measured right end of the longest of the
three languages, around the label texts and the other controls, never along
another line, crossings, bends and running along the body's outline
penalised; a line reaches a control straight along one of its centre lines,
at a keyboard cluster the middle of a cap side that faces out; a second
input branches off the first line; a few routing orders, the cheapest kept
and cached per page, layout and targets, fewer when lines find no way) and
drawn in the original's two greens and corner style. A label whose control
no line can reach (more labels than ways into one control) gets that
control's glyph after it, one without a binding a "none" sign. The last
drawing of each diagram is kept (the help archive is loaded anew whenever a
help page opens): opening the page again only copies it. `glyphs::key()` (0
for the GameCube set) follows `input::glyph_generation()`, the scale and
whether the diagrams use the Wii U layout (a Wii U Pro and a Switch Pro
controller show the same glyphs); a cached page built for another key is
rebuilt when it is next bound, so a change of device shows in the same frame
(a page of a texture pack read in the background: a frame or two later, see
"Texture packs and dumping"). A key cap shows the letter of the keyboard
layout in use (`key_label`). SDL asks `ToUnicode` for it when it starts, and
Windows then adds a dead key (^, ´) that any program left pending to the first
letters, for which SDL stores U+FFFD: such a key's letter comes from
`MapVirtualKey` (`host_key_character`). A letter the stroke font does not
have (Cyrillic, Greek) is replaced by the key's US name. With the GameCube set nothing is patched and
the uploads are the original ones, which keeps automated runs bit-identical.
The only text that spells a button, common mes[18] "Hold START for 2 seconds
to skip", gets the START icon code instead of the word while another set is
shown (`gx_tag_messages` from the archive loader; checked against the
original codes before every write, restored for the GameCube set). File
loads drop the tags of the memory they overwrite (`gx_invalidate_memory`).

### Accessibility

`platform/accessibility.cpp` holds the three options of the Graphics tab's
Accessibility section. The colour vision filter is one 3x3 matrix in the
window's present pass (`gx_render.cpp` `present_pass`, the uniform rows
`uColor`, before gamma and brightness; `PresentOptions::colorFilter` sends
the output through the pass instead of the plain blit): daltonize, `I + E (I
- S)`, with S the dichromat simulation of Machado, Oliveira and Fernandes
(2009, full severity) and E the shift of the 2005 daltonize (the red error
into green and blue), blended with the identity by the strength. Grey stays
grey (each row of S sums to 1). The menu size scales the overlay: the
style's sizes and `FontScaleDpi` take the display scale times `menu_scale`
(`overlay::menu_scale_changed` applies it before the next ImGui frame).

With a controller the settings menu scrolls by `menu_scroll.cpp`, not by
ImGui, whose left stick moves the focused window by a hundred lines a second
(and nothing while the tab bar, the footer or a text box has the focus) and
whose D-pad jumps to the next item however much text lies between.
`before_new_frame` takes the stick events out of ImGui's queue; both sticks
then scroll by 40 lines of text a second when fully tilted (720 pixels at
100 %), in proportion to the tilt and to the frame's time; their dead zone is
40 % (`kRestTilt`) or the player's `pad_deadzone`, the larger one. On opening the
menu and after a click, wheel event or button press, each stick must return to
its dead zone before it can scroll. A stuck stick cannot move a row out from
under the mouse or prevent the other stick from scrolling. With the
backend's 24 % a stick that rested about 30 % off its middle or more crept the page
up all the time: rows moved away under the D-pad and the mouse, and the focus was
let go. The log says how every controller's sticks stand when the menu opens and
when a stick first scrolls it (`log_sticks`), for reports of a page that moves by
itself. The area that scrolls is the focused one: a popup, the lexicon's list,
the spoiler log; at its end the page goes on. ImGui looks for the D-pad's next item while it
builds a frame and moves the focus at the start of the next one, so in
between `check_move` can take the move back: when the item is more than a
third of the page outside the view, or when the focus would leave a page
that has more to show, the page scrolls by a third instead. A held D-pad
moves the page no faster than a stick. An item that scrolled out of view
loses the focus, and the next press starts with one in view; an item a press
has just reached outside the view keeps it, as ImGui scrolls to it only in the
frame that follows (`let_go_of_hidden_focus`). The spoiler log
(`menu_scroll::text_box`) is ImGui's read-only text field with wrapped
lines, so marking and copying with the mouse stay ImGui's; while it has the
controller's focus it owns the D-pad and B (`SetKeyOwner`), but only while the
page draws it (after a change of tab B closes the menu again): up and down
scroll, left and right jump to the chapters and sections, whose rows are
counted with ImGui's own word wrap when the focus enters. Mouse, wheel and
keyboard are untouched.

A row must not move while the player works on it. So a text that comes and goes
with an option stands in the option's row, not on a line of its own above others
(the HD font's combo says when a pack's font is shown, its tooltip in full), a
status is short enough for one line (the path stands in the row "Folder"), a line
that names the device used last is as high as the longest name makes it
(`device_line` in `controls_menu.cpp`), and the text to the right of a row's
buttons goes below them in a narrow window (`menu_ui::text_beside`): wrapped to
a few letters a line a path made its row higher than the page.

The difficulty's and photo mode's sliders move in steps of 5 % and the gamma's in
steps of 0.05 (`menu_ui::step_slider`): ImGui moves a slider with the D-pad or
the arrow keys by a hundredth of its range, 4 % between 25 and 400 %, which passes
100 %. The text of `step_slider` is the stored value's, so that it does not show
the pointer's place between two steps; a typed value counts as it is.

Reduced flashing works in the game's own panel drawer: fades (`fade_proc`),
flashes (`flash_proc`) and every `disp_panel` (the full-screen panels of
cut-scene scripts, chapter titles, `eparts073`, `eparts289`, `effect466`,
the field's game over...) end in `mdlware_draw.cpp` `draw_panel`, which
draws one quad with the white texture under `set_render_state(blend)`. The
cut scenes' colour gradients (`demo.cpp` `do_cel`, cel types 1..3: four
quads with eight edge colours and a clear centre, `disp_free_sprite` of
"white" under blend 18/20/22 from the table at `0x802C3BB8`) are limited as
one overlay with `accessibility::limit_flash_colors`. The strength of an
overlay that covers the whole 640x448 screen and brightens it is its alpha
for alpha blend (18, 19, a colour whose brightest channel is at least 0x40)
and its brightest channel for additive (20, 21). With `reduce_flashing=1`
that strength may rise by `kFlashStep` (6) a frame over the strongest one
the frame before drew (`host_frame_count`; a frame without one starts over
at 0); falling is free. The colour is scaled down to the allowed strength
(alpha, or the RGB of additive). A jump to white (`flash_proc` +64 a frame)
so stays dim and ends before it gets bright, while slow ones (the field's
game over: +4 a frame) and screens that stay (the game over choice, an
opaque white `disp_panel` under blend 18) reach their full strength. The
panels of `fade_proc` have a ramp of their own with `kFadeStep` (16):
`queue_panel` gives them `draw_fade_panel` (only with the option on), which
marks them for `draw_panel`. The game's fades to white (`set_fade_out` +8,
`set_fade_out2` +16 a frame) so keep their pace and the scene changes behind
full white as in the game, while `set_fade_out_fast` (full white at once,
cut scenes' `do_fad` 2) becomes a fade of 16 frames. Darkening panels
(fades to black, the battle's 0xC0 dimming, blend 22/23), opaque ones and
smaller panels keep their colour; the only fades of half the screen
(`set_fade_shape` 1/2) are the staff roll's, to black. Off, `queue_panel`,
`draw_panel` and `do_cel` read the flag and nothing else, so the game's
pictures are bit-identical. Effects made of particles or EFB
copies (shots, sparks, the encounter swirl, glare) are not panels and stay.
The opening's lightning (frames 1149..1157 of `work/in_intro.txt`: additive
grey 0x96 falling to 0x46, drawn at 6, 12 ... 54) is the reference scene.

Not offered: an automatic page turn for message windows (the game waits for A in
conversations that lead into choices, battles and events; turning pages by time
would skip what the player has to answer, and `text_speed` already writes pages
faster), and larger in-game text (the game's text is drawn from fixed-size font
textures into windows, menus and bands laid out for 640x448; larger letters would
run out of them).

### More time for Action Triggers

`action_trigger_time` (`HostConfig::actionTriggerTime`, percent: 100, 150,
200) slows the clocks of the timed presses. The code is
`battle/btl_trigger_time_manual.cpp`; `work/tools/fixups.py` puts its calls
into the translated functions. The game's timers keep their start values,
and every bar is drawn as time left / start value, so bars, their colours
and all that depends on them stay right: a hook adds 0 or 1 to a timer
before the game takes a frame off, 1 for a frame that does not count (one of
two at 200, one of three at 150; see `side_by_side` below for more in a row).
Off, every hook returns the original value before anything else.

The help must not raise the best result, so the clock is only slower while
the game waits for a press. Per function (task +0x20 is the timer, WE the
Weapon Energy):

| Function | Original time | With the help |
| --- | --- | --- |
| `pl01_act_trg` (Zero) | 6 WE | in full for 6 frames after a press of the D-pad or A and for the 30 frames after a command in which the game takes no press (task +376) |
| `pl03_act_trg` (Massimo) | 6 WE | always slower (107 presses fill all meters and end it) |
| `pl04_act_trg` (Marino) | none | the three reel speeds (task +454..458) divided once when they are set |
| `pl05_act_trg` (Cinnamon) | 6 WE | in full for 8 frames after a turn of the C stick (its 8 directions) |
| `pl06_act_trg` (Axl) | 5 WE | always slower (the way of 8 presses ends it) |
| `pl08_act_trg` (X, Ultimate Armor) | 5 WE | `side_by_side`: the three attacks (at work while the unit's flag +43236, +43240, +43244 is set: 42, 17 and 17 frames) |
| `pl09_act_trg` (Zero, Absolute Zero) | 12 WE, 90 a command | in full for 15 frames of a command; the window (+180) and the whole time (+32) skip the same frames; both buttons within 10 frames x the factor |
| `b_final_strike` | 240 / 360 / 450 / 540 | `side_by_side`: the three `plNN_final_strike` tasks (at work in every step but 0, 1 and 4) |
| `b_fs_check` (its question) | 180 | starts at 270 / 360; the seconds and the tick every 60 frames follow |

In the Ultimate Armor and the Final Strike three things run side by side, and
each of them limits the best result by itself. `side_by_side` gives each a
clock that counts the frames in which it is at work and the first one after
that, where a perfect press starts it again; a fourth clock counts every
frame at 1/1.5 or half the speed. The game's timer goes with the clock that
is furthest: a frame counts when a clock that is not behind the timer moves
on. So none of the three is at work for longer than the original time (the
best result stays), no press is ever refused while the bar runs, and with
long pauses the bar lasts the full 1.5 or 2 times. After an attack that was
longer than the slow clock allows, the timer stands still until that clock
has caught up.

A fighter of the Final Strike waits for A at step 0 or 1 (at his own place)
or at step 4: Zero, Massimo, Marino, X Fire (`b_pl07_final_strike`) and
Absolute Zero (`b_pl09_final_strike`) stay beside the enemy after a blow and
wait there. Steps 2, 3 and 10 are the way there, the attack and the way back.
A sub weapon that reloads (unit +42896, +42900) counts as work for all three:
the fighters who stand beside the enemy cannot shoot, so its time must not
run beside theirs.

`pl00`, `pl07` (X's charge) and `pl02` (Spider's cards) have no time limit.
`disp_at_ready_go` starts each count anew, `side_by_side` also when the timer
is not where it left it (a new Final Strike, or the option was off
meanwhile). The option may change at any time: the clocks only take the new
pace, Marino's reels and the question keep theirs until the next time.
Action Triggers need 50 % Weapon Energy, so the shortest times are half the
full ones. `game_state.cpp` still sees the
presses through the same timers, so `battle_speed` runs them at 1x and frame
interpolation treats them as before. A boss rush with the option on at any
moment keeps no best times (`Run::triggerTime`) but counts for the
achievements.

### Random encounters and difficulty

`encounter_rate`, `difficulty` and its custom values live in `HostConfig`;
`platform/difficulty.h` gives the game code the percents (the presets
easy 75/50/150/150 and hard 150/150/100/100, custom from the keys) and
`fights_original()` for the boss rush. At 100 each hook returns before it
touches game memory, so the default runs are bit-identical.

- Random encounters (`field.cpp` `check_encount`, hand-written): the area's
  encounter table (36-byte entries at the area info's +16: battle at +0, a
  box in x/z, the least distance since the last battle at +20, the distance
  between two rolls at +24 through `b_get_range`, which the encounter Force
  Metals double or halve, the rate added per roll at +28, the first chapter
  at +32) is rolled when `g_encWalk` and `g_encWalk2` (the distances walked,
  added per step by the walk and the dash) reach both distances. A rate
  other than 100 divides both distances by rate / 100, which scales the
  encounters per distance walked linearly and leaves the roll itself and
  the random numbers it draws as they were; 0 skips the roll (no random
  battles). A walk of 12000 frames in stage 1 area 4 met 26 random battles at
  100 %, 13 at 50 % and 48 at 200 %. The forced encounter
  (`check_encount(t, 1)`, the debug R of pad 2) and every scripted battle do
  not go through it. In the DOL's tables both distances are always above 0
  (4000..40000 and 2..8000).
- Difficulty (`battle/btl_difficulty_manual.cpp`): `work/tools/fixups.py`
  inserts one call each into translated functions (its `HOOKS` list, which
  applies only where `btl_difficulty_manual.cpp` exists):
  `difficulty_enemy_setup` at the end of `b_enemy_add` (every enemy of
  every battle, also those called in later and the game's retry) and after
  `em24_skill185`'s form change to enemy 36 scales the unit's life energy
  (+336) and its maximum (+344), so every ratio the game draws or checks
  (the Final Strike bars, the AI's "below a quarter" tests) stays right;
  the per-phase damage budgets (+43704 from the enemy data's +88) stay,
  they measure the party's damage, not the enemy's life. `difficulty_damage`
  at the top of `btl_damage` (the sink of every hit: main and sub damage,
  percentage and direct damage, items, specials; it applies the damage and
  shows its number) scales positive damage to a party unit (0..2), at least
  1 and at most 9999. `difficulty_results` at the top of `make_result`
  (once per won battle, before the results task reads anything) scales the
  battle's EXP (`0x804A3838`) and zenny (`0x804A3834`), which
  `b_enemy_bonus` summed per defeated enemy; the results screen shows and
  `battle_result` credits those values (with the game's caps: 999,999 a
  battle, 9,999,999 zenny and EXP, the level limit), and the total EXP counter
  (`0x804A380C`) counts them too. Life energy is set once per enemy, so a
  change during a battle never rescales enemies that are on the field.
- The boss rush follows `fights_original()` every frame of a run; a run
  that was not at the original life energy and damage at some point keeps
  no best times (its results window and the Extras tab say so). The same
  goes for `action_trigger_time`.

## Discord Rich Presence

`discord_rpc.cpp` is a small client of the Discord desktop app's local IPC
(no Discord library): frames of a little-endian u32 opcode and u32 length
followed by UTF-8 JSON, each written in one `WriteFile` to the first of
`\\.\pipe\discord-ipc-0` … `9` that opens. One worker thread owns the
pipe: handshake `{"v":1,"client_id":…}`, READY, then `SET_ACTIVITY` with the
process ID; PING is answered with PONG. Every failure (no pipe, a CLOSE, a
broken pipe or failed write, no READY within 10 s) drops the connection and
the thread tries again after a backoff that doubles with each failure, 2 s
up to 60 s (60 s at once after CLOSE 4000 "invalid client ID"). READY alone
does not reset it, only a connection that stayed ready for 30 s does (so a
Discord that closes right after READY is not reconnected every 2 s), and so
does switching Rich Presence on again. The log tells each kind of failure
once until then; one that comes again after a "connected" or activity line
is told once more as "again", and the loop stays quiet from there, its
connected lines and unchanged activities included, until a connection holds.
A new connection gets the current activity again. The handle is synchronous and only that thread uses
it; it peeks before every read, so a read never blocks a write, and the
game thread only hands over a copy under a mutex (`discord::set`). An
activity is sent only when its JSON changed, at most once per 5 seconds
(Discord allows 5 updates in 20 s; the newest wins), texts are clamped to
128 UTF-8 bytes and padded below 2 characters, as Discord refuses the whole
update otherwise. `discord::stop` (host `shutdown`, before `std::exit`)
clears the activity, closes the pipe and joins the thread.

`discord_presence.cpp` samples the game state every 30 frames from
`host_frame` and hands a new text over once three samples in a row agree
(about a second), so loads and short transitions keep the previous one. It
only reads: the task list (gamemain, title, logos, opening movie, the shop
and save screen tasks by their function), `g_gameMode` / `g_gameMode2`
(chapter title, chapter clear, cutscene with its own stage from the demo
table, world map, field, battle, ending, credits, game over), `g_pauseCount`
(field menu, map), the area banner's stage/area table (`0x802EF474`, as
`disp_stage_name`), `g_scenario`, the party list (`0x804A3294`) with the
leader's level from the status block, and an event battle's boss (the battle
table at `0x803242E8`, as `btl_boss_out`); a challenge run with rules on
(`challenge::rules()`) ends the state line with "Challenge (N rules)", the
count only. Area, stage and boss names come
from the `namstage`, `nammap` and `namenemy` dictionaries of
`files/data/common{E,F,G}.arc`, read from the disc files once by
`platform/game_text.cpp` (every dictionary chunk of an archive, decoded to
UTF-8; shared with the enemy lexicon and the randomizer's spoiler log) in
English, or the game's language with `discord_names=game`; the chapter titles exist only as
textures and are written out in the source. Labels such as "In battle" are
always English. Automated runs never start the client (a run would change
the player's public Discord profile); `--discord-test` enables it only
together with `--discord-pipe NAME` (a test server's pipe, never
`discord-ipc-*`; without one the client stays off in any run, interactive
ones included), and `--discord-interval MS` shortens the send interval for
such a server. `work/discord/fake_discord.py` (local, not in the repository)
is that server: it answers the handshake with READY, a CLOSE or nothing,
logs every frame, sends PING, ERROR replies, and drops and reopens the pipe
like a Discord restart. A `--discord-test` run of the intro script gives the same
screenshot as without it.

The Discord application (ID `1575242104056184992`, named "Mega Man X Command
Mission" in the Developer Portal) has one art asset, `logo`, the large image, whose
hover text is the chapter. Rich Presence over the local pipe needs no OAuth,
redirect URL or approval. The texts:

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

A randomized game adds "Randomizer" after the chapter.

## Game Boy Advance radar

The game's link code (`gbaradar.o`: `gbaradar`, `DoProbe`, `DoCommunicate`
and the JoyBoot callback, reconstructed by hand in
`game/menu/menu_manual.cpp`) runs once per logic frame from `game_main`. The
field menu's Treasure Radar sets `g_gbaRequest`; it then probes sockets 2 to 4
for 100 frames each (`SIProbe`), resets the GBA and expects the radar program
to offer the game code (JOY status PSF1 | SEND, `GBARead`), else sends the
program with `GBAJoyBootAsync` and checks again; once the code went back
(`GBAWrite`, status PSF0 | PSF1) it is linked and sends every frame four
packets `{0, slot, x/1000, z/1000}` with the positions of the hidden item
boxes the field registered (`entry_gba_item`), relative to the player and
turned by the camera's yaw, or one "no items" packet outside the field. 25
frames without a working link switch the radar off. `gba_itembox` and its
sparkle only exist while `g_gbaPort >= 0 && g_gbaStatus >= 2`.

Below the SDK calls the port has a virtual GBA (`platform/gba_link.cpp`),
which only exists with `gba_radar` on, so with it off every probe finds
nothing, as on a console without a GBA, and the link code only writes its
own variables. The GBA runs its own 59.73 Hz frames on the emulated clock
(`gba::process`, called from the video interrupt before `host_frame`): it
waits in its boot ROM (JOY status 0), receives a program for a fixed time
(`GBAGetProcessStatus` busy, then the SDK callback from the interrupt) and
then runs the radar program. That program is rebuilt natively, not emulated
(`platform/gba_radar.cpp`, comments name its routines by their GBA
addresses): its interrupt handler's handshake and packet decoding (each word
taken at once, slot positions times 10 in units of 100 game units), the
watchdog and reset counter that hard-reset the GBA into the boot ROM after
26 frames without a transfer or 30 resets, and its main loop: L/R zoom
(levels 0, 2, 4), A/B brightness (palette factor (256 - 32 n) / 256), the
blips around the player's arrow (per zoom level `x / 10`, `95 x / 600` and
`y / 6`, `7 x / 30`), the display frame's animation, and the beep every
`d / 10 + 16` frames with an m4a volume of `(500 (1200 - d) / 1200 + 4) / 4`
for the nearest item `d` (beyond 1200 the original's value wraps around and a
beep still playing turns loud; the port keeps it at 0). Its pictures and sounds come from the program
image the game sent: the loader's LZ77 block (the boot ROM format) unpacks to
0x1C998 bytes with 4bpp tiles, the maps of the two backgrounds, four
palettes and two 8-bit samples at 15768 Hz; `render` draws mode 0 (BG1
rings, sprites, BG0 frame on top, scrolled by 8 pixels) into 240×160 RGBA.
An image whose unpacked block has another CRC-32 gets a procedural radar and
synthesized beeps with the same logic. The beeps go through `audio::gba_*`,
two voices mixed into the output.

`platform/gba_view.cpp` shows it: `draw_overlay` after `gx_present`, in the
corner of the picture rectangle `gx_present` used (`gx_present_rect`) or of
the window (`place`: a whole multiple with nearest sampling, or in the bar
beside a 4:3 picture scaled down to it with linear sampling; a corner
picture over the field minimap moves above it, or beside it when that does
not fit into its area: `avoid_minimap`, with the minimap's real panel, which
the minimap task notes each frame it draws it (`minimap_panel`, engine.h:
the 640x448 rectangle of its `disp_panel`, port state, valid for two frames)
and `minimap_rect` places like the GX layer does, centred in the wide EFB
and moved to the right edge by the side's width, or by at most 107 with
`widescreen_hud=16:9`, then scaled into `gx_present_rect`), as a blended
textured quad (`gx_draw_image`), before the Dear
ImGui overlay, so the settings menu stays on top and `--window-shot`
includes it; or a second SDL window with an SDL renderer of its own
(Direct3D, else software, never OpenGL, so the game's context stays
current), presented after the game's swap and from the pause loop. `host.cpp`
routes that window's events to it, treats a focus on either window as the
game's focus (pause and mute in the background; the hidden cursor follows the
game's window only; a held fast-forward key survives the focus event, but SDL
releases every held key when a window loses the focus, so it resumes with the
key's repeat; a controller's button resumes at once), quits on the game
window's close request (SDL sends no quit while another window is open), and
makes Back the GBA layer: with the radar
on it opens the settings menu on release unless another button, a trigger or
a stick was pushed meanwhile or an input of the layer was held
(`input::gba_layer_used`). `input::gba_buttons` reads the GBA keys,
the `--input` script's `GBA_*` presses and the layer, whose inputs it masks
for the game until released. `host_read_pad` reports no controller in the
GBA's socket.

## Sound

The game talks to Capcom's sound driver (`snd/slib.cpp`, `CpCall_SndDriver`),
which uses the MusyX library (`snd/musyx.cpp`) for sequences, sound effect
macros and streams. Both are reconstructed in full. Below MusyX the hardware
is native (`snd/snd_manual.cpp`):

- `salInitAi`/`salStartAi`: four 5 ms DMA buffers (160 stereo samples at
  32 kHz); the emulated audio interrupt calls MusyX's frame handler, which
  advances the synthesizer and builds the next DSP frame.
- `salCtrlDsp`: MusyX writes an AX command list (voice parameter blocks,
  aux sends, mixing and output commands); `platform/dsp_ax.cpp` executes it
  like the AX microcode: ADPCM/PCM8/PCM16 decoding through the accelerator
  model with loops, sample rate conversion, volume envelopes and ramps, aux
  A/B effect sends, and the final mix into the DMA buffer.
- The sound heap is a big-endian arena because the CPU and the DSP access
  the same parameter blocks with different word sizes. Audio RAM is host
  memory (`aram_base()`); ARQ transfers are copies.

The mixed output goes to SDL (`platform/audio.cpp`); `--dump-audio` records
it. THP movies (`platform/movie.cpp`) decode their JPEG frames and queue
their sound directly.

The game's music is streamed: slib's `Stream_*_Stereo` play an entry of the
BGM table at `0x803D48F0` (32 bytes per song id; the stereo entries are
music, the mono ones spoken lines) through its stream slots (`smgr*`) as
MusyX streams. Before each command list `salCtrlDsp` sorts the voices into
music (the stream voices of a stereo slot pair: `streamInfo` at `0x80588F90`
gives each stream's voice at +76 and its slot at +80, whose +8 / +12 link
the left and right slot), voices (mono streams) and sound effects (the
rest), and hands `dsp_ax.cpp` a Q15 gain per parameter block
(`ax_set_voice_options`; none at the defaults, so the mix is bit-identical).
A music pack (`music_pack.cpp`) mutes the BGM stream's voices and taps their
envelope times main-bus volume at the start and end of the 5 ms block; the
replacement file (decoded at 32028 Hz by miniaudio) is mixed into the output
block with those volumes, so it starts, fades, pauses and stops with the
game's stream, and a new stream (its id at `streamInfo` +4) starts the file
again. A file is read in one block and its decoder opened on a loader thread
(`start_load`; automated runs open it at once, so their sound is the same
every run), and MP3s get a seek table (`seekPointCount`), so a loop jump does
not decode the file from its start; only the 5 ms blocks and the loop jumps
run on the game thread. Rescan keeps a player whose song keeps its file. The
game keeps playing and reading its own stream; nothing it sees changes.

Music shuffle (`music_shuffle.cpp`, hooks in `game/snd/music_shuffle_manual.cpp`)
only changes which files a song's stream opens: `Stream_Load_Task_Stereo` takes
the two file names from the drawn song's entry of the BGM table, while the song
number the game keeps (`0x805AC4FA`), the volume and all starts, stops and
fades stay the game's own. The drawing maps 31 songs across four pools. The
areas (from the area table), normal battles and boss battles (from the event
battle table) come first. The dispatch desk and save screens draw last from
their own short loops and the five demo loops. All four use a fixed generator
(`music_shuffle_seed`), so a place that shares a song in the game shares the
drawn one and "the same song goes on" holds. Every start is a place's, unless
the caller marks it before `Stream_Start` (scenes, the title, the escape
countdown, the Sky Room's list: the original; the return from the save screen:
as before). When the song that plays comes from another file than it should, the
game's test for "plays already" fails and the song loads again. After a change
of the settings `music_shuffle::change_song`, called after the game's tasks
(`game_main`), fades the song out, opens its new file and starts it, step by step
as the game's start task (`streamstart`) does. The steps are kept outside the
game's task list, since the game ends all tasks of the field with an encounter or
an area change, and the song number stays set all the time, so for the game the
song never stopped. Any start, stop or fade of the game itself
(`Stream_Start`, `Stream_Stop_*`, `Stream_FadeOut_Stereo`) ends the change.
`--list-music-shuffle` lists every place.

Replacement sound effects (`sound_pack.cpp`, the game side in
`game/snd/sound_pack_manual.cpp`): the sound library plays an effect in the slot
its data names (32 slots of 36 bytes at `*0x805A2A60`: +4 the MusyX voice id, +8
bit 0 in use, +26 the bank), and MusyX starts one sample on one DSP voice for it (`*0x805AC3D0`, 248 bytes each: +112 the sample id, +132 its
length, +140 the loop's length, +240 1 while it is about to start). `salCtrlDsp`
looks for such voices before the command list is built and asks
`sound_pack::start` for the sample's file. The number of a sound is the sample id
plus 1000 times the bank: the bank that is always loaded (a_core, bank 0, the
same in `commonE/F/G.arc`) has the ids 2 to 516 without a gap; the small second
one (`battle/b_s_s01.arc`, ids 51 to 55), which the game's code never loads,
would start at 1051. `dsp_ax.cpp` puts the file's samples (`AxSound`, mono PCM16
at the DSP's rate) in the place of the converted ones, before the envelope, the
volumes, the low pass and the sends, while the voice's own samples go on unheard;
so nothing the game sees changes, and without files the mix is bit-identical.
Where the game's sample plays once and ends before the file, the voice's block is
kept as a "tail" and mixed on after it, until the file ends or
`CpSetSWVoiceKeyOff` stops or reuses its slot (`ax_end_tails`, a 5 ms fade). The
files are decoded into memory on a thread of their own (at once in automated
runs), at most 30 s each and 64 MB in all; the format chunk of a WAV file is
checked first (`plausible`). The decoders' faults with damaged files are
corrected in the vendored sources (`third_party/README.md`), which music packs
use too. "Last sounds" keeps the parameter block each sound started with, so Play
can decode the game's own sample again (`ax_decode`) and play it over the paused
game (`audio::preview`).

## Saves

The CARD library (`sdk/card.cpp`) stores the files of memory card slot A in
`save/cardA/` next to the executable; slot B is empty.

What the game saves is its master work area: the 0x1898 bytes from
`g_frameCount` (`0x804A2060`), with the location (`g_stage`, `g_area`,
`g_startPos`, `g_scenario`), `g_gameMode` / `g_gameMode2`, the event flags,
the options, the records (`check_target_data`), X's room and dispatch
state, the status block and the party list. `set_save_data` (`memcard.cpp`)
copies it into the card buffer's slot (`+0x4000`), clears the frame, error
and pause counters and the display mode, sets `g_prevStage` to -1, appends
the CRC-32 of the table at `0x8031255C` and XORs the 6300 bytes with 0x5A; it
also counts the save (`g_word21B8`), resets a battle counter
(`0x804A38CC`) and checks the "50 saves" record. A save point sets
`g_gameMode2` to its own entrance (stage << 16 | area << 8 | start
position) first, so a loaded save enters the field there: `mc_load` undoes
the XOR, checks the CRC and calls `set_load_data`, which copies the area
back and applies the sound mode, the effect volume and the rumble option;
the title then goes on into `gamemain`, which builds the field from
`g_gameMode2` (field mode 0 places X at that start position).

The quick save and the autosave (`platform/quicksave.cpp`) use the same
data in slots of their own (`save/quick/quick.sav`, `auto.sav`: a small
header with the chapter, area, play time and the exact position, the slot
image exactly as `set_save_data` prepares it, a CRC-32 of the file; written
to a temporary file and renamed). Saving happens between two frames, reads
memory only (the save count, the battle counter and the records stay as
they are) and is allowed only while X walks freely in the field: the field
task in its running mode 4 and not ending, no `g_pauseCount` (menus), a
display mode below 2, `g_plMode` free or dashing, no event camera, no fade,
no script task (`is_script_task`), message window (`is_message_task`:
`kaiwawin`, `framewin`), shop or memory card task, no area loading
(`g_word2090`), not during the stage 2 escape countdown, and the entrance
`g_startPos` must be in the area's start list. The slot's `g_gameMode` is 7
and its `g_gameMode2` the entrance the area was entered by. Loading takes
the game's own path: on the title screen (`title_task` modes 1 and 3 or the
question of Exit game, mode 13, faded in; its `child_done` stays set after the
options or the memory card screen returned to mode 3 and means nothing there)
the hook in `title_task` calls
`heya_status_init` and `set_load_data` as the title's Load and `mc_load` do
and continues as after the memory card screen (mode 5); in the field (`gamemain` under `game_task`), after the overlay's
confirmation, `field` mode 4 ends the field with `g_gameMode` 11 and
`g_gameMode2` -2 as a game over's Continue does (`field` mode 5 keeps them
against a door or an encounter of the same frame), `gamemain` returns to
`game_task`, which opens the title at its load step (mode 0xFF), where the
same hook loads the slot instead of opening the memory card screen. With
`quick_load_position=exact`, `field` mode 3 then puts X at the saved
position, yaw, camera yaw and height and scl sections (the way the field is
rebuilt after every battle keeps them), unless the static collision has no
floor there. The autosave watches the free field frames: a different stage
and area than at the last one (none after the title or a load) saves into
the autosave slot, at most every `autosave_interval` minutes of frames.

The ten save slots of the field menu's Extras page Save slots
(`menu/pause_ext_slots_manual.cpp`) are more slots of the same kind
(`slot1.sav` .. `slot10.sav`, `quicksave::Slot` `kSlot1` on), written and
read by the same code, so F5, F9 and the old `quick.sav` / `auto.sav` are
unchanged. Each save writes a 192x144 picture beside its slot
(`slotN.png`, `quick.png`, `auto.png`; PNG through a temporary file; a
missing or unusable one only means "No picture"). `gx_capture_xfb` takes it
from the last copied display picture (the XFB at the internal scale; with
widescreen the game's 640 columns in its middle), box-filtered down in a
framebuffer of its own: F5 and the autosave take the frame they save in,
the page the frame before the field menu opened (`pause_ext_latch` calls
`quicksave::menu_opened` before `make_cockpit` builds the menu, so the XFB
still holds the field without it). `menu_opened` also decides there what
the menu may do: `field_refusal` with the field menu's own pause
(`g_pauseCount`, the display mode) left out, as the field was the frame
before (the page saves while the menu is open; `build_slot` clears both
anyway; checked: a page save and F5 after the menu closed differ only in
the play time at `0x804A2068`). A page load sets the slot and closes the
menu as its Y does (cockpit `w[1]` = 100); `quicksave::frame` then asks
`request_load(slot, true)` at the first frame the field is free again (the
same path as F9's confirmed load; given up after 600 frames or a reset).
`slot_info` reads a slot's header once per change (`slot_generation`), and
the chapter and place for the list come from the header and event flag 747
in the decoded master work area. The randomizer, equipment set and cheat
records know the places `slot1` .. `slot10`; `quicksave::remove` deletes
both files and calls their `save_deleted`.

## Extras: achievements, statistics, enemy lexicon, boss rush

`platform/achievements.cpp` runs once per game frame from `host_frame` and
only reads memory. A battle is the battle core task (prio `0x24200001`);
its function tells how it goes: `battle_event_die` is a loss (followed by
`battle_core_init`: the game's retry, a new attempt), `battle_event_boss_out`,
`_result_fin`, `_fin`, `_s08_01` and `_s10_09` end it: a loss if no party
member (units 0..2 of the battle work at `G<s32>(0x805ABDF8)`, 43896 bytes
each: +0 flags, bit 0 present; +336 life energy) is alive, fled if one has
state 11 at +6 (what condition 4/6 of `b_choice_event_check` looks for), a
win otherwise. Enemies (units 3..6) going from alive to present with no life
energy are defeated; a party member's life energy going down marks damage.
`+614544` names the battle of the table in use (event battle 20 becomes 21
when the boss transforms), `+614712` the acting unit. Action Triggers are
the `pl00_act_trg`..`pl09_act_trg` tasks starting (pl06 is Axl's DNA
change, pl07..pl09 X's armours), Final Strikes `b_final_strike`, a Hyper
Mode `b_player_turn` entering phase 0x41 (`b_hyper_mode`, the core task's
byte +25) for a party member. Outside battles it samples `g_scenario`, the
games-cleared count `g_word21BC` (chapter K is cleared once `g_scenario` is
above K; the last one once the count is above 0), the party list, the
levels, the Force Metals (below), zenny (each change between two samples of one game: a new
`gamemain` starts the baseline over), the event flags of the game's 353
chests and 72 hidden items (`game/pickups.cpp`, the list of the Checklist
page) and X's position while he walks
in the field. Only the story counts: no `--boot` debug menus, not during a
boss rush; play time is the frames `gamemain` runs (not the logos, the movie
or the title), shown at 59.94 Hz like every other time. The item box lists
are read once at start (`main.dol` is loaded by then), so the statistics
show their totals before any game ran. A locked boss achievement shows a
text without the boss's name (`Def::locked`); the name from the dictionary
shows once it unlocks. The file `save/achievements.json` holds the unlock
dates and the counters; it is written on an unlock, at most once a minute
otherwise and at exit, never in automated runs (`--test-achievements`
aside).

Force Metals (all read only, the save's own state, so a loaded save counts at
once). The definitions are the table at `0x80324510` in `main.dol`, 84 bytes
per Force Metal, ids 1..92 (entry 0 is empty; `b_get_fm_caption` +0 name,
`b_get_fm_recipe_caption` +4 recipe text (0: no recipe), `b_get_fm_sin` +8
the load, +16 the price (`b_get_fm_nedan`, flag 4 of the u16 at +20: not
for sale), +26 kind bits, +28 the characters who may equip it
(`b_fm_equip_check`, -1 all), +30..+46 the stat changes, and the recipe
`b_get_fm_recipe` reads: +46 Cinnamon's level, +48 the Force Metal Energy
cost, +52 up to four {code, count} ingredients, code 0x0xxxx an item,
0x2xxxx a Force Metal, 0x3xxxx a sub weapon, -1 none). The player's Force
Metals are the list at `0x804A3328` (MASTER_WORK +4808; 100 entries of
{u16 id, u8 in stock, u8 equipped}; `b_search_fm`, `shop_search_num` kind
3; `item_add(id | 0x20000)` takes a free entry). Each character's status
block (`0x804A2CA8 + 212 * id`) has the slots open at +190 (s16, the Force
Metal menu's cursor limit in `subwin_fm_menu`; 4 for X at level 5) and
four equipped ids at +192 (-1 empty; `pl_fm_equip_check`,
`sw_equip_remove` kind 2 puts it back in stock). The sub weapons sit before
them (+184, list `0x804A3698`). The Data library's bit array at `0x804A2BEC`
(native 32-bit words, bit n in word n / 32 at 1 << n % 32:
`dv_check_flag`) records a Force Metal obtained at 500 + id (`item_add`)
and one made at the Force Metal Generator at 999 + id
(`subwin_fmg_menu`, step 11: the flag, the ingredients taken with
`sw_item_operation`, the cost off the Force Metal Energy at `0x804A2C98`
and onto the spent total at `0x804A2AA8`, then `item_add`). The game itself
uses the count of made ones (`recipe_open`: 30 or more set flag 1339).
`force_metal_sample` counts the kinds obtained (the flag, or in the list
now), the kinds made and the energy spent every half second, and whether
every member of a party of three or more has each open slot filled; the
statistics keep the best save's numbers.

New Game+: `challenge::game_cleared` (the clear after the ending, before
`s_result` counts it) hands `achievements::story_cleared` the playthrough's
number (`ngplus::current_cycle()`: 2 for the first New Game+, 0 in a first
game); the highest one is kept as `playthrough_best` (`ngplus_2`,
`ngplus_5`). `new_game_plus_stronger_enemies` is set when event battle 105,
the last enemy of the story, is won, `ngplus_enemies::mode()` was on when its
enemies were set up (`Battle::stronger`; a change during the battle counts
from the next one) and the fights are not easier than Normal
(`ngplus_strong`). `level_150` uses the
highest level seen, `solo_seven` counts the characters' badges
(`challenge::fighter_badges_earned`). v0.4.0 and older read and write only
the ids and counters they know: they show their 58, and the first write
there drops the five new ones and the two counters; back in this version the
badges and a level 150 in a loaded save count again at once, the clears do
not.

`platform/bossrush.cpp` starts from the title like a quick load: the
Extras tab's button asks for it, the `title_task` hook (modes 1 and 3, the
question of Exit game and the open Challenges window: `quicksave::title_ready`)
copies the master work area (to restore later), applies the master work
area of the chosen quick save slot with `heya_status_init` and
`set_load_data`, sets `g_gameMode` 8 and `g_gameMode2`
`0x10000000 | event battle` and goes on as after the memory card screen.
`gamemain` then runs `make_battle` as for a story boss, with the game's
result screen and its retry after a loss. The story bosses and their order
come from the event battle table (`0x803242E8`, a boss slot at +17, the
end events at +64) and the cutscenes starting them (demo table
`0x802C3958`, next mode at +48/+52). When `battle_in_fin` handed its next
mode to `gamemain` (`gamemain` back in mode 1 with `child_done` set, the
battle core gone), the frame boundary replaces it: the next boss (after
`b_pl_recover_bed` when healing is on), or `g_gameMode` 11 /
`g_gameMode2` -2 after the last boss or a loss. `game_task` then opens the
title at its load step, where the second hook restores the copied master
work area with `set_load_data` and shows the title menu instead of the
memory card screen; the results window (overlay dialog) opens once the
title waits. A reset during the rush (the title without `gamemain`) or on
its way back (`game_task` sets `g_gameMode2` 0 and goes through the logo
and the movie, so the load step never sees -2) restores the copy as well,
as soon as the title task is up without `gamemain`; nothing is restored
while `gamemain` runs. A run holds the bosses of the chapters the slot's
save has cleared (`g_scenario` is the chapter being played; a cleared game,
`g_word21BC` at +0x15C of the master work area, has all of them). The
Extras tab's list of best times names a boss only once the player met it:
a best time, a step of the chosen slot's run, or the statistics
(`achievements::story_boss_seen`: defeated in the story, or a game got past
its chapter); otherwise "Boss of chapter N". The live timer shows only
while `gamemain` runs, below the frame rate display (overlay
`osd_bottom_left`; the unlock popup uses `osd_bottom_right`, the
fast-forward mark). Best times go to `save/bossrush.json`.

### Enemy lexicon

`platform/lexicon.cpp` reads the enemy table once from the disc files: the
chunk of type 0x14 ("enemydat") in `files/data/battle/b_enc.arc`, which
`set_arc` (mdlware_arc.cpp) loads into `g_enemyDat` (0x805ABCAC; count at
0x805ABCB0): {be s32 count, be u32 entries, be u32 actions, ...} relative to
the chunk, then `count` (137) entries of 880 bytes, one per enemy id.
`get_enemy_dat(id)` hands `b_enemy_add` the entry, which copies it into the
battle unit: its first 192 bytes are the unit's B_STATUS at +324 (the same
layout as a party member's status block), the whole entry the copy at
+42824. The fields (be s32), with what reads them:

| Offset | Field |
| --- | --- |
| +0 | level (unit +324; the status and DOA checks compare the levels) |
| +4 | enemy id (= the entry's index; the `namenemy` dictionary entry) |
| +8 | EXP (`b_enemy_bonus`: unit +332 times the bonus percent at +43858) |
| +12, +20 | life energy and its maximum (unit +336 / +344; difficulty scales both) |
| +32, +36, +40, +44 | power (`b_get_power`), armor and shield (`b_get_em_def`: armor against attack kind 0x10, shield against 0x20, their mean otherwise), speed (`b_get_speed`) |
| +92..+104 | damage taken per attack kind 0x10, 0x20, 0x40, other (0..7, the factor table at 0x8031B278) |
| +108, +112, +116 | damage taken from fire, water, thunder (`b_get_atr_d_atr`, the element ids 1, 2, 4 of 0x805AB850): 0..7 into the factor table at 0x8031B288: 200, 150, 100, 75, 50, 25, 0, -100 % (absorbed); the analyzer prints the same |
| +120..+140 | virus, bind, freeze, berserk, blind, DOA (`b_virus_check` ... `b_crush_check`): 0..10, 10 immune; the chance is `10 * (10 - n)` % plus half the level difference (at most +-25); DOA's is the chance of the level difference (1..24) times `(10 - n) / 10` |
| +144..+164 | LE drain, WE drain, power down, armor down, shield down, speed down (`b_le_drain_check` ... `b_speed_down_check`), as above |
| +176, +180 | zenny and Force Metal Energy (`b_enemy_bonus`, 0x804A3834 / 0x804A383C) |
| +188 | a weapon of the table at 0x80345508 (22 s16 each; +13 power, +14 armor, +15 shield, +16 speed are added) |
| +192 | the kind: `namcap` entry 23 + kind (Mechaniloid, Preon, Mettaur, Beast, Human, Insect, Energy, Boss); the analyzer names it, kind-slaying Force Metals test it |
| +200, +204 | the chances of the two drops: `b_enemy_bonus` rolls `rand % 101 <= chance` after a won battle; each "Good Luck" Force Metal (id 91) worn in the party adds 3 (0x803262F8; the lexicon's text reads it there, because the randomizer's Force Metal values change it), not to a chance of 1; `get_item_add` keeps 8 kinds and only while fewer than 9 are carried |
| +208, +212 | the chances of the two items that can be stolen: Marino's "I'll Take That!" (`pl_waza147_calc`) takes the first one left, "Item Capture" (`pl_swep029_calc`) rolls them; a stolen one is set to -1 in the unit |
| +216..+228 | the four item codes: 0x0xxxx item, 0x1xxxx weapon, 0x2xxxx Force Metal, 0x3xxxx sub weapon, 0x4xxxx special item (dictionaries 3, 4, 5, 11, 12: `namitem`, `nambuki`, `namforce`, `namsubw`, `namspitm`) |
| +232..+292 | flags and behaviour words (+284 the unit's flags at +552), then from +396 the 3 x 5 action records the loader resolves into pointers |

A boss is the kind 7, or the enemy in the boss slot of an event battle (the
table at 0x803242E8: +17 the slot, +20 the enemy ids). Only entries with an
English `namenemy` name are listed (115 of 137; the others are unused). The
names (enemies, items, areas, kinds) come from the dictionaries of
`common{E,F,G}.arc` (`discord_presence::game_name`, which takes them from
`platform/game_text.cpp`: every dictionary chunk of the archive decoded once
per language), in the language `lexicon_names` asks for. `lexicon::loot`
hands the randomizer the drops and steals of an entry and whether it is a
boss; `listed_enemies`, `met_count` and `entry` feed the field menu's
Extras page Enemy lexicon (Field menu extras below), which shows less.

Meeting and defeating are read like the achievements' battles (memory only,
once per frame from `host_frame`): while the battle core task (prio
0x24200001) runs and once its function was `battle_core` (the enemies are set
up), an enemy unit (3..6; +0 bit 0 present, +2 enemy id, +336 life energy)
that is alive with an enemy its slot was not yet counted for in this battle
is met (so the game's retry, which sets up the same enemies again, is no new
meeting, and a boss changing into another enemy is); a unit going from alive
to present with no life energy left is defeated. Only the story counts
(`gamemain` runs, no `--boot` debug menu) and the boss rush; the first
meeting keeps the date and `g_stage` / `g_area` (stage -2: a boss rush).
`save/lexicon.json` holds `{"enemies": {"<id>": {"met", "defeated", "first",
"stage", "area"}}}`; it is written after a battle that changed it, at most
once a minute during one and at exit, never in automated runs
(`--test-lexicon` aside), and counting stops with `achievements=0`. The
lexicon deliberately has no switch of its own: like the achievements, which
are on by default and write `save/achievements.json`, it watches the game
from the default settings on (`lexicon::frame` scans the task list each
frame, reads only) and writes its file after the first battle of an
interactive run; with `achievements=0` its frame returns before the scan.
`load_file` takes only whole enemy numbers as keys (no sign, nothing after
the digits), counts rounded within 0..10^9, `first` cut to 32 bytes (at a
UTF-8 letter) and stage / area within their ranges, so a hand-edited file
cannot show nonsense.

### New Game+

The original game has no carry-over. `s_result` (gamemain.cpp), at the
clear of chapter 10, counts the game in `g_word21BC` (games cleared,
+0x15C of the master work area), records it (`check_target_data(19)`),
sets flag 1926 with message 185 the first time, sets the next mode from the
chapter table at `0x8028BBE8` (chapter 10: `g_gameMode` 7, entrance
`0x21750`), offers the save (`make_memcard(1)`) and returns to the title.
Loading that save goes on in the final chapter; `g_word21BC` above 0 only
adds two vending machine lines (gimmick type 2, `vender_flag_check`).
`start_new_game` (game.cpp) clears the count with the rest.

`platform/new_game_plus.cpp` reads the slots of `save/cardA/RockmanX_CM.dat`
itself (read only: `0x4000 + slot * 0x2000`, 6300 bytes XOR 0x5A, the CRC
of `mc_load`), and offers those whose count is above 0 and whose flag 1926
is set. `s_result` sets the flag at every clear, also at the end of a New
Game+ cycle (which starts with it off), so a save made in a cycle before its
ending (count above 0, flag off) is listed greyed out ("not cleared in this
cycle"); in the original game the two always go together. The Extras tab's
Start button asks for one; a hook in `title_task` (the title waiting, or the
Challenges window open: `quicksave::title_ready`) runs `start_new_game` as the
title's New Game does, then `apply`, and goes on as from mode 5 (the same path New Game takes from mode 3). The
copy, from the source's master work area (all addresses in it):

| Address | Carried |
| --- | --- |
| `0x804A2C94..0x804A2CA7` | zenny, Force Metal Energy, the two vending machine tokens (`sp_item_add` 13/14, spent by `vender_sys_*`), Cinnamon's Action Trigger counter (`b_pl05_act_trg_lv_init`, character id 5) |
| `0x804A2CA8 + 212 * id` | the seven status blocks (level, id, EXP, stats, weapon +184, sub weapons +186/+188, open Force Metal slots +190, Force Metals +192..+198) |
| `0x804A3274..0x804A3293` | Action Trigger levels (s16 per character), the per-character word `pl_add` clears on a join, Zero's Action Trigger counter (`0x804A3290`) |
| `0x804A329C..0x804A329F` | sub tanks (u8 count, u8 pieces, s16 energy; `sp_item_add` 11/12) |
| `0x804A32A8..0x804A375F` | the {u16 id, u8 stock, u8 equipped} lists: items (32), Force Metals (100), weapons (120), sub weapons (50) |
| Data library bits 500..599, 800..1099 | Force Metals obtained (500 + id), weapons obtained (800 + id), Force Metals made (`subwin_fmg_menu`, base 1000) |
| `0x804A24E8 + 14 * id` | the 24 units of the Deployment Center, with the flags of the units, their parts and the places of these (below) |
| `g_word21BC` | the games-cleared count |

Not carried: the header (location, chapter, modes, event flags: the story
and also the abilities kind 0x70000 items set as flags 1914..1935, which
share the array with story flags; records, options, X's room, the Deployment
Center's destinations and what is on its way, the item box and vending machine
flags but for the parts of the units, the other Data library bits, which
scripts and X's room set as story marks, e.g. 300 + n), the party list
(`0x804A3294`), `0x804A32A0..0x804A32A7` (`battle_status_init`'s other
values; `0x804A32A4` opens the cockpit in the field) and the rest of the
status area from `0x804A3760` (battle results, the battle counter). A
member's equipment counts as equipped in the lists; `pl_del` puts it back in
stock, and `pl_add`'s end takes it from there. The new party is X alone, so
`apply` moves the equipment of every other member of the source's party
back to stock (and the other way for one that is in the new party only),
and refills X's life and weapon energy as `pl_add`'s end does.

The player can leave groups of this behind (`ngplus::CarryGroup`, the choice
in `HostConfig::ngplusCarry` / `ngplusCustom`; `apply` reads it after the
Challenges window stored it). With all six the copy is the table above; without
the Mechaniloids it is byte for byte what 0.1.0 copied (levels above 99 too: a
copy asks for no limit):

| Group | Bytes |
| --- | --- |
| levels | `0x804A2CA4` (Cinnamon's counter), the status blocks without +184..+199, `0x804A3274..0x804A3293` |
| equipment | the blocks' +184..+199, the lists `0x804A3328..0x804A375F` |
| items | the item list `0x804A32A8..0x804A3327`, the sub tanks `0x804A329C..0x804A329F` |
| money | `0x804A2C94..0x804A2CA3` |
| library | the Data library bits 500..599 and 800..1099 |
| mechaniloids | the unit records and flags (`mechaniloids::carry`) |

The units (table and flags: Cheats, Mechaniloids): the records of status 1 to 3
are copied and the unit's flag set, so it does not stand in the field; one that
is away (2) is at home, as `haken_result_add_metto` takes it back: Hall of Fame
from level 10 on. A unit the source does not own keeps the new game's record and
stands in the field as ever. The flags of the parts and of their places are
copied one by one, never as a range: 1936..1943 between them are the story's
(1943 the Booster Parts). The destinations (`0x804A2490`) and their run records
(`0x804A2638`) stay those of the new game, and so do the story's flags, so
chapter 4 opens the center with its introduction. With all 24 units `carry`
records X's Room's reward for them, which `set_metto` would never do again. An
`ngplus_custom` line of an older version (its packaged settings.ini has one too)
names five groups and stays at them: Custom leaves the units behind there until
the player switches the group on. Everything, the default choice, has all six.

The stats are no function of the level: `pl_status_set` and `pl_lvup` add
the level's row of `0x803282D8` to what is there, and items raise them for
good (`b_item_use_sub_gamen`: 15 life, 16..19 power, armor, shield, speed, 28
the Weapon Energy, 30 the Hyper gauge's maximum), so those boosts cannot be
told apart and belong to the levels. The count of open Force Metal slots
(+190) belongs to the equipment; the game never changes it after a join
(`pl_add` takes it from the starting table), so it is equal either way.

Levels without equipment (`levels_without_equipment`): X keeps the new
game's equipment; every other carried block gets the equipment fields of
its row of the starting table `0x80327C38` and the mark +204 = 1 (an s16 of
the block the game copies and never reads, so it is part of every save). At
the character's first join `keep_on_join` clears the mark and adds that
equipment to the stock with `item_add`, as `pl_add`'s own branch does; its
end then takes it from there. Equipment without levels
(`equipment_without_levels`): a block is the starting table's with the
carried equipment fields, `pl_status_set` and the Action Trigger level of a
first join; `stow_heavy_force_metals` then takes off the heaviest Force
Metals until `b_get_h_lv` (their erosion against +200, what the level bears)
is 0, since a level 1 X with endgame Force Metals would lose most of its life
to the Force Metal Hazard at the start of every battle. The maximum of the
life energy (+20, with the Force Metals' bonus) is worked out again in both
cases. Without the library group the bits of the carried weapons and Force
Metals are set all the same, as the field menu does for whatever is in the
lists. A joining character whose carried weapon was sold gets the original
starting weapon. The `randomizer_on_join` hook checks this before `pl_add`
takes a weapon from the stock, keeping the equipped count and status block in sync.

The level limit (`ngplus_level_limit`, 99 or 150; `platform/level_limit.cpp`):
the table `0x803282D8` has 99 steps of 20 bytes for each of the seven
characters (u32 EXP, then s16: +4 life, +8 power, +10 armor, +12 shield, +14
speed, +18 the erosion borne at +200), one character after the other, so a
step past the 99th belongs to the next one (Axl's to whatever follows). The
original loops stop at 99; every place that reads the table now takes the step
from `level_limit::row(id, level)`: the game's own row up to level 98, a
computed one up to 149, the nearest for anything else, so no level of a
damaged save reads outside. The game side is `battle/btl_level_manual.cpp`
with hooks of `work/tools/fixups.py` in `pl_status_set`, `pl_lvup`,
`b_check_lv_up` and `battle_result` (the limit, the EXP sums, the life gauge's
gain), the status page's "EXP to next", the EXP gauges of the results screen
and the field menu, and the debug battle menu. `level_limit::now()` is 150 with
the option while `ngplus::current_cycle()` is 2 or more, else 99: it only ends
the gaining. `pl_status_set` (joins, New Game+) follows a block's level
whatever the limit is.

A cleared New Game+ has `current_cycle()` 0, but the Special Sealed Area with
the strongest bosses opens only there (flag 1926, `script02_200`), so `now()`
stays 150 in it once a status block is above level 99. Nothing in the save says
"New Game+" after the ending: the count of 2 with flag 1926 is also that of a
first game whose last boss was beaten twice (`s_result` counts every clear). A
level above 99 is what no first game can give, so no mark had to go into the
save. A cleared New Game+ with nobody above 99 ends at 99.

The computed steps repeat twenty of the character's own: power, armor and
shield of the steps to levels 41..60 (level 100 gives what 50 gave, 110 what 60
gave, 111 what 41 gave), life of the steps to levels 51..70 (the middle ones
would take Massimo with one +1000 Force Metal to the cap of 9999; with two he
is there from level 126 on, Zero from 141, nobody else, and no twenty of
Massimo's own steps are small enough to avoid it), speed and erosion of the
steps to levels 80..99 (speed decides the turn order and is capped at 200).
From level 99 to 150 (without equipment) X goes from 5592 life energy, 253 power,
178 armor and 177 shield to 6883, 327, 237 and 235, Massimo from 7174, 276, 185
and 149 to 8758, 356, 250 and 196.
`--test-level-table FILE` writes all of it with the checks.

EXP: 65,535 a step, as every step of the original from level 50 (Axl: about 55)
on. Seven members of one level get 14 % each of a battle's EXP and an average
random battle of the final chapter holds 2328, so with the original's enemies a
step takes 197 battles; the limit is meant for the raised ones (Stronger
enemies, below), with which it takes about 20. The steps up to level 99 stay the
original's, and none gets cheaper above it. Level 150 takes 7.11 to 7.20 million
EXP of the 9,999,999 a character can hold.

EXP counts on at the limit, as at 99 in the original. So the first battle won
with a higher limit (or `pl_add`, for a character who joins, and the cheat's +1:
both run `pl_status_set`) gives every level the EXP is worth: at most 51, their
"Level up" marks run about 8.5 s. The original's EXP displays do not expect that
state: the gauge of a character whose EXP is worth more than the next level
would be drawn past its frame, and at level 99 the original divides by the next
character's first step, 0 EXP, which leaves the gauge empty; `exp_gauge` keeps
it at 0..160, empty at the limit, without the division.

Levels of three digits: `pl_level_digits` gives the number's width and
`pl_level_x` its place (results window, field menu's party panels, the
analyzer, the memory card list; the status page has the room), two digits stay
where they were. Everything else that compares levels takes any: the level
difference in damage, status and crush chances ends at the original's last step
(20 to 50 levels), the chance to run away counts it in full, Marino's Action Trigger stages come at 20 and
30, the Force Metal that ignores hits up to 5 times the level ignores 750 at
level 150. The memory card's directory entry and the quick save header hold the
level as 32 bits.

Version 0.3.0 and the original read a character above 99 past the end: the
menus show the level's first two digits, and the first battle won goes on through the
next characters' steps (X at 120 ended at 161, Massimo at 150 at 275, both with
the stats of all those steps, which stay in the save).

`pl_add` sets a joining character up from the table of starting values
(`0x80327C38`, 212 bytes per id), adds its default equipment with `item_add`
and resets its Action Trigger level; only `pl_add(17)` (Zero),
`pl_add(33)` (Zero's later return, its values from the table at
`0x80328200`) and `pl_add(19)` keep a block whose id field (+4) is already
set (the hook below covers plain ids under 16; `pl_add(33)` keeps a carried
Zero by itself). Three hooks
of `work/tools/fixups.py` (`btl_ngplus_manual.cpp`) add a fourth case: in a
New Game+ cycle (`g_word21BC` above 0 and flag 1926 off) a plain
`pl_add(id)` of a character whose block is set up (+0 level 1 or more, +4 the
id) keeps the block, adds no default equipment and keeps the Action Trigger
level; the end (equipment from the stock, `pl_status_set`, energy refilled)
runs as always. Outside a cycle the hook returns false before reading
anything else, so a first game and a cleared game's final chapter run the
original. The cycle is the count plus one while flag 1926 is off; quick
saves and memory card saves keep both. The achievements read a count above
0 as a cleared game (as for a loaded clear save) and the boss rush offers
every boss for such a save.

#### Stronger enemies

`ngplus_enemies` (`HostConfig::ngplusEnemies`: off, cycle, level;
`platform/ngplus_enemies.cpp`, the battle side
`battle/btl_ngplus_enemies_manual.cpp`) raises the enemies of a running New
Game+ (`ngplus::current_cycle()` 2 or more) outside a boss rush. It is a
setting, not part of the save; automated runs keep it off
(`--ngplus-enemies` sets it).

A percentage on the damage would do nothing. `b_main_damage_calc` works out
a hit as `10 * (power * skill% / 100 - armor or shield)` plus the attack
base damage (the enemy record's +68, unit +392) times 2..4 divided by 4..12
by the level difference, then 90..110 % and the kind and element factors: a
threshold, ten points of damage per point of power, and below it only the
base damage counts. Two Bat Bones of level 3 (100 life energy) hit a level
50 party for 5. So `ngplus_enemy_setup` raises the unit's own values, once
`b_enemy_add` has copied the record and before the difficulty scales the
life energy (hooks of `fixups.py`, also in `em24_skill185`, the form change
into enemy 36): level (+324), EXP (+332), life energy (+336, +344), power,
armor, shield (+356, +360, +364), the attack base damage (+392), the damage
of one turn that interrupts it (+412, what is left of it +43704) and zenny
(+500). Everything the game works out from the unit follows by itself: the
status effects' and the escape's level difference, the analyzer, the battle
info, the bars and "below a quarter" tests, `b_enemy_bonus`. The speed
(+368) stays, so do the turn order and the times the setup made from it.

The curves are least squares fits of value = c * level^e over the enemy
table, regular enemies (63, levels 2..40) and story bosses (16, levels
8..63) apart:

| | life energy | base damage | interrupts | power | armor | shield |
| --- | --- | --- | --- | --- | --- | --- |
| regular | e 1.42 | e 0.96 | e 1.26 | 11.9 L^0.63 | 3.7 L^0.86 | 4.9 L^0.74 |
| boss | e 1.56 | e 1.24 | e 1.49 | 6.8 L^0.73 | 6.2 L^0.59 | 2.2 L^0.87 |

`grow(id, own, boss, from, to, game)` multiplies the first three by
`(to / from)^e` and adds the difference of the curve to the other three, so
an enemy keeps what sets it apart from its level. The table has no regular
enemy above level 40 and a character gains about a fifth as much per level
there, so for them the levels above 40 count half (`pace`). A regular
enemy's life energy is raised to at most 1.5 times the curve (`kMostLife`,
35.6 * 1.5 = 53.4), what the toughest of level 40 has (Cannon Driver,
10,000): the Wild Patrol Dog of chapter 1 (level 3, 400, 2.3 times the curve) comes
to 10,057 at level 40, not to 15,830. The game's own
EXP and zenny grow by e 2.10 and 1.76; the option uses the life energy's
factor for both, so a raised enemy pays per point of life energy what the
original did, on average less than the game's own enemies of its new level.
Limits: the characters' own level limit (`level_limit::now()`: 99 or 150),
stats 999 (`b_get_power` and its kind cap there), life energy 999,999, zenny
65,535 an enemy.

`target_level`: by the party's level, a regular enemy goes to the average
of the first three of the party list less 5, a boss to a third above it, 15
levels at most (the distances of the original chapters: Spider 8 for X at
about 5, later bosses about 15 above the party). By cycle, to the root of
the own level squared plus the step squared (40, 55, 70, 85, 99 for cycles
2..6, with the limit at 150 also 115, 130, 150 for 7..9), a boss to at least
the step + 15. A weak party limits that: up to
level 20 to what the party's level gives, then to half a level more for each
of its levels (at 50: regular enemies 60, bosses 80, which cycle 2 does not
reach). Damage is a threshold, so at low levels one level too many decides a
fight: the life bars X alone loses with plain attacks until Spider falls are
3.3 in the original at level 5 (1.4 at level 8), and 3.5, 3.2 and 3.6 by the
party's level at 8, 20 and 50. Never below the own level, and the order of
the levels stays in each class.

A party far above the step (levels brought along) meets the floor of "by cycle"
(`floor_level`): no regular enemy aims lower than 25 levels below the party, no
boss lower than 10 below it, at both level limits. For the weakest enemies it
reaches from 26 levels above the step on (66 in cycle 2, 81 in cycle 3, 96 in
cycle 4), so a party up to level 65 never meets it. It stays below "by party level"
(20 levels, bosses 25 less where that is not capped), rises by at most one level
with each level of the party, and the relief for one or two fighters at the limit of
150 (below) is taken from it as well. At the limit of 99 the floor alone has that
relief, 3/6 or 4/6 of the way from the enemy's own level to it, but nobody is lower
than without the floor: in cycle 2 one fighter meets it from level 84 on (early
bosses) and 96 (the weakest enemies), two from 75 and 83. Without it a character who came back at 85
met chapter 1 at levels 21 (alone) to 40 however long the cycle took.

Special cases: an enemy that another one calls (told by
`ngplus_enemy_called`: `b_enemy_add2`, and `em15_skill143`, which calls
`b_enemy_add` itself for each of Hippopressor's missiles after the first) is
raised by as many levels as its caller, along the curve from the caller's
own level (missiles, Bits, Great Redips' arms); the lexicon shows those
that only come this way so, too (`raised_now`).
Life energy, interrupting damage, EXP and zenny stay for enemies of at most
10 life energy (Botos' decoys, where every hit takes 1), of 500,000 and
more (Great Redips' first form, whose battle ends by itself) and for enemy
119, which has to be beaten before it explodes.

| Average EXP of a random battle | original | cycle 2 | 3 | 4 | 5 | 6 |
| --- | --- | --- | --- | --- | --- | --- |
| chapter 1 | 14 | 353 | 451 | 555 | 666 | 774 |
| chapter 5 | 616 | 1872 | 2322 | 2817 | 3346 | 3795 |
| chapter 10 | 2328 | 3358 | 3963 | 4672 | 5465 | 5844 |
| all ten, factor | 1 | 2.3 | 2.8 | 3.4 | 4.0 | 4.5 |

(Zenny: 2.7, 3.3, 4.0, 4.8 and 5.4 times. This is the limit of 99, for a party the
floor does not reach.)

With the level limit at 150 the steps above level 99 are 115, 130 and 150: the
levels the calculation below has a party at when cycles 7, 8 and 9 start.
Regular enemies go on at half the pace there: at three quarters of it two of
chapter 5 take a party about half as many actions more, and it does not lose
more life energy. Bosses go on along their curve. The life energy of both (with
the damage that interrupts them) has a quarter of the pace above level 99
(`tough_pace`): along the full curve Redips at level 150 stood 138 plain attacks
of a level 150 party, now 87 (94 in the original, for a party of level 44). Three
rules apply at this limit only, so that at 99 every value the floor does not touch
is that of the first version (`kLimit99Sum` of the self-test):

- By cycle, a regular enemy is raised at most to the party's level
  (`kCycleAboveNear`: 5 above what "level" gives). Three fighters of level 95 in
  cycle 6 (plain attacks, no items) lost two of three random battles of chapter 10
  against level 106 and its allies, and win all three against level 95, with 24 to
  94 % of the party's life energy left (76 to 98 % in the original at level 42).
  Six more battles at 112 in cycle 7: five won in about 1.6 times the original's
  frames; the one lost (two Cannon Drivers) is lost at level 42 in the original, too.
- EXP (`exp_factor`) grows by level^2.10, the curve of the game's own enemies,
  above level 75 by a quarter of that exponent, times 1 + 0.75 n/20 for n levels
  raised, 1.75 at most. By the life energy's factor a party would gain 3 to 5
  levels in a cycle (a step costs 65,535 from level 50 on) and never see level
  99. The bend keeps a level at 15 to 20 random battles from cycle 5 on. Two
  fighters get two thirds and one gets half of it (`kExpFew`): their enemies are
  raised by less (next rule) and fewer characters share it, and the first
  corridors of a late cycle would be the best place of all to gain levels.
- `target_level` raises by 4/6 of the levels with two fighters and by 3/6 with
  one (`Game::fighters`: the party list, which `party_options` cuts for Fighters
  in battle and Solo battles when a battle is built, or a chosen fighter's own list; before that, for the
  lexicon, the options themselves). In cycle 6 X alone lost 2.3 of his life bars
  for a fifth of Spider's life energy, and X and Zero at 99 1.7 bars for two and
  a half of three wild dogs; with the rule X (87) takes Spider for about one bar
  and X and Zero (90) the dogs for 0.4.

| Average EXP of a random battle, limit 150 | original | cycle 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| chapter 1 (two fighters) | 14 | 718 | 1509 | 2183 | 3279 | 4993 | 7551 | 9810 | 10564 |
| chapter 5 | 616 | 2753 | 6886 | 10022 | 14696 | 20015 | 22239 | 24386 | 26273 |
| chapter 10 | 2328 | 2328 | 5235 | 9444 | 14301 | 19477 | 21641 | 23730 | 25566 |

(By cycle, for a party at the level it has when that cycle starts: 32, 46, 55, 66,
81, 99, 118, 136, from the first row below.)

The party's average level at the end of each cycle, calculated with these tables
for 30 to 40 random battles per chapter and the story bosses, the members as the
story has them (the members of chapter 10 at the end):

| | cycle 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| by cycle | 31-32 | 44-47 | 52-57 | 61-71 | 73-89 | 88-110 | 104-132 | 123-149 | 142-150 | 150 |
| by party level | 31-32 | 39-42 | 47-51 | 53-60 | 61-73 | 71-91 | 85-112 | 100-135 | 117-150 | 136-150 |
| by cycle, from 50 | 50 | 55-57 | 64-68 | 77-85 | 92-104 | 108-125 | 126-145 | 144-150 | 150 | 150 |
| by party level, from 50 | 50 | 56-58 | 64-70 | 76-87 | 90-107 | 106-130 | 124-149 | 143-150 | 150 | 150 |
| by cycle, from 85 | 85 | 96-100 | 110-118 | 126-140 | 143-150 | 150 | | | | |
| ... without the floor | 85 | 90-92 | 100-103 | 113-120 | 128-139 | 144-150 | | | | |
| by party level, from 85 | 85 | 100-105 | 117-127 | 135-148 | 149-150 | 150 | | | | |

(The floor changes only the row from 85.)

What the floor does in cycle 2, limit 150: the average level of a random battle's
enemies and its EXP, without it and with it.

| | without | party level 75 | 85 | 99 | by party level, 99 |
| --- | --- | --- | --- | --- | --- |
| chapter 1, one fighter | 21, 484 | 26, 791 | 31, 1140 | 38, 1742 | 48, 2836 |
| chapter 5, one fighter | 32, 1289 | 35, 1655 | 40, 2423 | 47, 3464 | 57, 5229 |
| chapter 10, one fighter | 45, 2450 | 45, 2450 | 48, 2950 | 55, 4656 | 65, 6857 |
| chapter 1, three | 40, 3819 | 50, 6101 | 60, 8947 | 74, 13899 | 94, 16096 |
| chapter 5, three | 45, 6363 | 50, 8206 | 60, 12033 | 74, 18692 | 94, 21647 |
| chapter 10, three | 54, 8950 | 54, 8950 | 60, 11712 | 74, 18194 | 94, 21070 |

Battles in cycle 2 with plain attacks, shop weapons, no items and no Force Metals:
the life bars the party loses in all (enemy level in brackets).

| | without | with the floor | by party level |
| --- | --- | --- | --- |
| two wild dogs, one fighter at 85, limit 150 | 0.03 (21) | 0.07 (31) | |
| the same at 99 | 0.02 (21) | 0.15 (38) | 0.20 (48) |
| three wild dogs, two fighters at 99, limit 150 | | 0.29 (50) | 0.40 (63) |
| the same, one / two / three at 150 | | 0.37 / 0.28 / 0.40 | 0.49 / 0.41 / 1.20 |
| two Preon Soldiers, three fighters at 99 | 0.04 (46) | 0.20 (74) | |
| two Red Stingers, three at 99 | | 0.43 (74) | 1.38 (94) |
| Hippopressor, X and Zero at 99, limit 150 | 0.17 (42) | 0.49 (64) | |
| the same, limit 99 | 0.48 (55) | 0.49 (64) | 1.66 (99) |
| Spider, X alone at 99, limit 150 | 0.09 (31) | 0.34 (48) | 0.69 (61) |
| the same, limit 99 | 0.52 (55) | 0.52 (55) | 7.2 (99) |
| the same at 85 | 0.80 (55) | 0.80 (55) | |
| Shadow (battle 73), Zero as Solo fighter at 99, limit 150 | 1.9 (51) | 2.9 (66) | |
| the same, limit 99 | 2.4 (59) | 2.9 (66) | 12.7 (99) |
| the same at 85 | 3.1 (59) | 3.1 (59) | |
| the same, Zero, X and Axl at 99 (as in the story) | 1.1 (59) | 4.7 (89), lost | 7.7 (99), lost |
| three wild dogs, X alone at 99, limit 99 | 0.43 (40) | 0.38 (40) | 4.5 (94) |
| two wild dogs, X alone at 99, limit 99 | 0.19 (40) | 0.19 (40) | |
| two Preon Soldiers, X alone at 99, limit 99 | 0.41 (46) | 0.41 (48) | |
| the same at 85 | 0.49 (46) | 0.49 (46) | |

(Above 1 for one fighter: he was defeated, worked out from the damage he had dealt
by then; "lost" is worked out the same way.) The relief at the limit of 99 is there
because the floor in full beat one fighter where he had won with ease: at 99 Spider
(level 89) took 4.5 bars, and two Preon Soldiers (74) 0.99. In the original Shadow
takes 4.5 bars of Zero alone at level 29, and 2.9 of the story's three. Groups of
chapter 10 whose Redips Guards call others in are long at every setting: three
fighters at 99 won five of five without the floor, three of five with it.

`lexicon::entry` and the F1 details read `raised()` as well, so the lexicon
shows the running game's values. `difficulty::fights_original` and
`fights_not_easier` and the challenge runs' `easier` do not look at
the option: harder enemies are no help, and their EXP comes with them.
`--test-ngplus-enemies FILE` writes every enemy's values for both level
limits, party levels up to the limit and cycles 2..10, and checks that no value
is below the original, that all grow with the party's level and the cycle, that
none is higher against fewer fighters, the limits, the order of the levels, and
by a checksum that the values at the limit of 99 are those of the first version
(`0 faults`). The checksum is taken without the floor of "by cycle"; further
checks hold every level at both limits against the one without it: the same where
the floor does not reach, always up to party level 60 and by the party's level;
elsewhere exactly the floor for three fighters, relieved for fewer, never below the
level without it, not above "by party level", and at most one level more for each
level of the party.

### Randomizer

`platform/randomizer.cpp` changes tables the game reads, in memory only, for
a playthrough that was started with `randomizer=1`. At start (`init`, after
`main.dol` is loaded and before any game ran) it copies the originals:

| Table | Where | What changes |
| --- | --- | --- |
| Treasure boxes | the area table `0x802BDD08`, part type 2: 20-byte boxes {s32 kind, f32 x, f32 z, s32 item, s16 flag}; `make_itembox` copies +12 into the box task when the area is built | the item of 308 boxes: kinds 0, 1, 2, 4 with an item of category 0..6. The kind is the color of the box's crystal (`eparts299_move`: the texture 0..3 of model 194 / effects 849 and 909): 0 blue (218: items, Figure Tokens, zenny, Force Metal Energy), 1 green (37: weapons, sub weapons, Force Metals), 2 pink (12, all Tank Parts, and 7 boxes with key items, two of them Hyper Modes), 4 yellow (41: Tank Energy). Kind 3 (the GBA radar's hidden items), kind -1, category 7 (key items: `flag_on(1914 + n)` abilities, cards, armour parts, the radar) and 8 (figures and files, `stage_fig_add` / Data library) stay, and so do the boxes scripts place from their own tables (`script02` figures at `0x802DC214`.., `script04` `0x802FA540`) |
| Shops | `shop_buy_menu` / `shop_nandemo_list`: items `0x80317080`, weapons `0x80317300`, sub weapons `0x80317580`, Force Metals `0x80317800`; 10 rows of 16 s32 ids, ended by -1 | row `g_scenario - 2` (chapters 2..10) or row 9 when `make_shop`'s third argument is set (the special stock: `script01` opens it for kind 0 items, 1 weapons with the sub weapons tab, 2 Force Metals); each row keeps its length |
| Prices | `b_get_item_nedan` `0x803263E8` (36 bytes, +12), `b_get_wep_nedan` `0x80345508` (44, +12), `b_get_sub_wep_nedan` `0x80343868` (36, +12), `b_get_fm_nedan` `0x80324510` (84, +16); flag 4 of the u16 after the price: not for sale | 286 prices above 0 of things for sale (buying and selling use them) |
| Enemy drops | `b_enc.arc` chunk 0x14, loaded into `g_enemyDat` by `set_arc` at every `make_battle`; 880 bytes per enemy, the drop chances at +200 / +204, their item codes at +216 / +220 (`b_enemy_bonus`) | the two item codes of every enemy that is no boss (kind 7, or an event battle's boss slot: `lexicon::loot`), written right after `set_arc` resolved the chunk (`battle_data_loaded`); the chances, the steals (+208 / +212, +224 / +228) and the bosses stay |
| Random encounter groups | `b_enc.arc` chunk 0x12 ({be u32 table, be u32 data, be s32 count}: `g_encTable`, `g_encData`, `g_encCount`, set by `set_arc` at every `make_battle`). `check_encount` builds the battle id from the area's encounter entry (+0: the encounter, the id's low byte); `battle_in_init` reads the encounter's 16-byte table entry {u64 the battle background, s32 the first record}, rolls `rand % 256` and takes the first record whose byte 0 (the cumulative chance) is at or above it, at most 16, the last one 255; `battle_tbl_set` copies the record into the random battle's info (`0x80320A98`): byte 1 the layout's slots (+16), +2 the layout (+54), +4..+11 four s16 enemy ids, -1 none (+20..+26), +12 / +14 two u16 (+44 / +46) | bytes 1..15 (the group) of 975 records of the 177 encounters the areas of stages 1..10 name (encounter 0, the debug stages' and the fallback, and the encounters no area names stay; so does every record with a boss), written right after `set_arc` set the chunk (`encounters_loaded`); byte 0, the record's chance, stays |
| Weapon stats | `0x80345508`, 44 bytes per weapon id: s16 power +26, armor +28, shield +30, speed +32 (+22 kind and element, +24 the owners' mask, a bit per character, +34..+42 hits and bonuses); every reader (`b_get_status`, the weapon page, the shop's comparison, the descriptions) takes them from there when it needs them | the four values of the 118 weapons whose ids are listed at `0x802699F0` (the rest of the table belongs to others); only with `randomizer_weapon_stats` |
| Sub weapon values | `0x80343868`, 36 bytes per id: s32 power or amount +4, s32 percent of a lowered ability +8, s16 Weapon Energy cost +30, s16 hit ratio +32 (+22 kind and element, +24 status effects, +26 target, +34 hits); read when needed by the descriptions (`b_set_sub_wep_caption_string`), the battle's buttons (`b_set_navi_cockpit`), the cost and the damage | 79 numbers of the ids 1..43 (49..56 are the Hyper Modes' own): every cost, the power of 1..20, 24..27 and 30, the percent of 24..27, the hit ratio of 2, 4, 6 and 7, the amounts of 35 and 36, the divisor of 38 and 39; only with `randomizer_sub_weapons` |
| Force Metal values | `0x80324510`, 84 bytes per id: s32 Erosion +8, s32 value +12, s16 power +30, armor +32, shield +34, speed +36, hit ratio +38, critical +40, dodges +42 / +44 (+48.. the recipe, +16 the price); read when needed (`b_get_pl_fm_sin`, `b_get_status`, `get_pl_max_le`, `b_set_fm_caption_string`, the battle) | 122 numbers: the Erosion of every Force Metal that has one but the SFM fragments (39, 40), and the amounts of 1..33, 35..38, 70, 71, 74..76, 80, 84..87, 90 and 91; and the names of the 36 that carry their amount (below); only with `randomizer_force_metals` |
| Starting equipment | the starting status blocks `pl_add` copies at a join: `0x80327C38`, 212 bytes per character id (`battle_status_init` calls it for X), and Zero's return `0x80328204` (`pl_add(17)`, `pl_add(33)`): s16 weapon +184, s16 sub weapons +186 and +188, s16 Force Metals +192..+198, -1 none | these seven numbers of the 8 blocks; the count of Force Metal slots (+190), the level and everything else stay; only with `randomizer_start_equipment` |
| Enemy weaknesses | `b_enc.arc` chunk 0x14 (`g_enemyDat`, as the drops): three s32 at +108 / +112 / +116 of an enemy's 880 bytes, what it takes from fire, water and thunder (0..7: 200, 150, 100, 75, 50, 25, 0, -100 %). `b_enemy_add` copies them into the unit (+432..+440), where `b_get_atr_d_atr`, the damage formula's copies of it and the analyzer read them. The 15 reactions of an enemy (32 bytes each from +400: s32 condition +0, second condition +8, count of actions +24, first action +28, which `set_arc` turns into a pointer; an action is {s32 command, 8 parameters}) can give the unit new ones: command 7, parameters 1..3 | the three values, and those of every command 7 the enemy has, written right after `set_arc` resolved the chunk (`set_weaknesses`); only with `randomizer_weaknesses` |
| Story bosses | the event battles' records, 120 bytes each, behind the 117 pointers at `0x803242E8` | parts of 16 records (15 places and battle 21, Mad Nautilus): Shuffled story bosses below; only with `randomizer_bosses` |

Generation (`generate`): every feature has its own random stream
(splitmix64 seeded from the seed and the feature number), so a seed gives
the same tables on every build and switching one feature off leaves the
others as they were (1 boxes, 2 shops, 3 prices, 4 drops, 5 encounter
groups, 6 weapon stats, 7 sub weapon values, 8 Force Metal values, 9
starting equipment, 10 enemy weaknesses, 11 story bosses). Boxes: a Fisher-Yates shuffle, or with "chapter"
40 x N random swaps that are only taken when both items stay within one
chapter of the box they came from (the chapter of a box is its stage, 1..10:
the stages are numbered in story order). With `randomizer_chest_colors` the same
is done with the boxes of each kind one after the other, each with its own count
as N; without it one pass over all boxes, as before, so older codes keep their
tables. The disc's kinds already separate the categories, so there is no second
scheme. With 2 (`kColorsContents`) the boxes are drawn exactly as with 0, and
`write_tables` also writes the kind (+0): the one things of that category have in
the original game (`color_of`: weapons, Force Metals and sub weapons 1, Tank Parts
2, Tank Energy 4, the rest 0). `make_itembox` copies it into the box task (+40),
which the crystal (effect 43) and the minimap (its table entry, `chest_markers`)
take the color from. Nothing counts boxes by kind: the game's records and the
checklist go by the flags (`dv_get_item_data` by the item, for the GBA radar's
tokens), `pickups()` asks for -1 and 3 only. Shops (`draw_shop_rows`): per kind
the pool of every id its table sells, and per id its span, the first to the
last row that sold it (row 9, the special stock, counts as the chapter after
10); an id may stand in a row within one chapter of its span. First the
pool is laid out once over the rows (each id in its first row, which always
has room since that row sold it, then 40 x N random swaps of two places
that are only taken when both ids stay within their spans), so everything
that was for sale is sold again (the weapons' 80 ids fill 80 of their 82
places, the sub weapons' 27 of 41, the Force Metals' 45 of 97, the items'
20 of 97). An item row that held Cure One (6) or Cure All (7) keeps a place
for one, Cure One in chapters 2..4, either later, Cure All at least once
(the special stock had neither and gets none). The free places are then
drawn without repeats from the ids whose span fits the row (the whole pool
if none is left), and each row is sorted. (The first version drew every row
on its own from the whole game's pool: a quarter of the weapons were sold
nowhere, and chapter 2 sold late-game weapons.) `--test-randomizer-codes`
checks 200 seeds: lengths, no repeats, the union of the rows is the pool,
the span rule, the cures. Prices: `price * (100 +- n) / 100`, rounded to
10 from 100 on, at least 1. Drops: the item codes (categories 0..4) of every
drop slot with a chance above 0 of a non-boss enemy are shuffled among those
slots. Encounter groups (stream 5, read at start from the disc file
and `main.dol`'s area tables; `lexicon::loot` gives each enemy's level and
life energy): the chapter of a record is the lowest stage of the areas that
name its encounter, its level the level of the group's strongest enemy and
its life the life energy of its enemies together; 40 x N random swaps are
taken only when each group fits the other's record: the same chapter, the
level within 3 and the life within a factor of 1.5 both ways (`wide`: one
chapter either way, 6 levels, a factor of 2). The data justifies the band:
the random encounters of a stage sit close together (stage 1: levels 3..6,
median 3; stage 2: 3..9, median 5; stage 5: 15..25, median 22; stage 10:
33..40, median 35), so a group within 3 levels of the one the game put in
a place is a fight for the party the game expects there, and the life
factor keeps a single enemy's place from getting a group of four. With the
Standard options seed 12345 moves 789 of the 975 groups (about 20 % of the
records keep theirs: their group has no partner in the band, or the swaps
ended on it), Chaos (`wide`) 933 (96 %). A record keeps its chance, so a
rare group's place stays rare.

`level` (`about_as_strong`) takes groups of any chapter. The level alone does
not tell how hard a group is: the armor is subtracted from the power, so at
level 4 a hit takes X 18 to 24 LE from the enemies of level 3, 32 to 297 from
those of level 5 and 81 to 335 from those of level 9 (`btl_calc`'s formula with
a skill of 100 %). So six things have to be close, both ways: the strongest
enemies' levels within `max(2, lower level / 4)`, the life energy together
within a factor of 2, the power of the hardest hitter, the highest armor and
the highest shield within 1.5 and the EXP together within 1.4 (over groups of
one level band the EXP follow the cost of a fight best of the table's numbers:
correlation 0.93 to 0.96 up to level 13). Armor and shield, because the party's
hits lose them in the same way (sabers the armor, shots the shield): without
them an Einhammer (armor 36) came to chapter 1, where the 33 power Zero joins
with does nothing to it, and in the tables of 16 seeds a place needed up to 18
times the attacks of Zero that its original group needs. With them it is at
most 2.3 times in every chapter, for X and Zero (with a factor of 1.6 the
Einhammer would still cost Zero 3.5 times the attacks at a place of chapter 2).
The other two limits come from fights in chapter 1 (X and Zero at level 5 with
their original equipment, `--auto-battle attack`, `--test-encounter-group`; the
mean loss in percent of the party's life energy in the fights it won, 1 to 8
fights a group):

| groups in chapter 1 | loss |
| --- | --- |
| original: 2 Patrol Dogs + Rescue Dog, Preon Chaser + 2 Patrol Dogs, Preon Chaser + Rescue Dog, 2 Preon Chasers, 2 Preon Bitmasters | 6, 10, 13, 17, 22 |
| new: Patrol Dog + Rescue Dog, Sinedropper + Rescue Dog, Chaser + Bitmaster, Sinedropper + Chaser | 4, 7, 19, 24 |
| new, only in place of two Chasers or two Bitmasters: 2 Sinedroppers + Mettaur, Sinedropper + Zennydropper + Mettaur | 30, 40 (1 of 8 not won) |
| kept out: Einhammer + Rescue Dog, Preon Spark (level 9) | 54, 58 (1 of 4 not won) |

With a limit of 3 levels the Preon Spark would still come in place of two
Chasers, and with the EXP within 1.5 the two groups with a Mettaur also in place
of a Chaser with two dogs.

For all chapters there is only a model of the cost of a fight (the share of its
life energy a party of the chapter loses until the group is beaten, by the damage
formula; it only compares groups: the attacks of seven enemies measured in the
game took between about 0.4 and 1.6 of its), for the tables of 16 seeds: the mean
over a chapter's places by their chance, and the 99th percentile of a single
place, against the original group:

| | chapter 1 | chapter 2 | chapter 3 | chapter 5 |
| --- | --- | --- | --- | --- |
| `chapter` | x 1.32, 11.6 | x 1.08, 8.3 | x 0.99, 3.4 | x 0.99, 3.0 |
| `wide` | x 2.00, 11.6 | x 1.91, 25.0 | x 3.49, 69.4 | x 0.93, 4.7 |
| any chapter, 5 levels, nothing else | x 4.41, 71.7 | x 4.31, 61.3 | x 1.99, 26.4 | x 2.01, 26.4 |
| `level` | x 1.01, 2.9 | x 1.07, 2.4 | x 1.03, 2.9 | x 1.13, 4.6 |

A game with `level` has on average 19, 26, 36, 56, 51, 49, 62, 90, 61 and 34
different groups in chapters 1 to 10 (the original 18, 19, 26, 44, 30, 34, 39,
44, 47, 19) and 7, 10, 17, 23, 26, 30, 35, 41, 36 and 18 kinds of enemies (5, 9,
12, 12, 13, 13, 18, 17, 15, 6): the self-test logs them. It is a permutation as
the others (200 x N tries, since few pairs fit): a draw with repeats brought no
more variety and could lose an enemy kind, with its drops and its lexicon
entry, for a whole game. No battle is larger than those of `wide`: the enemy
models of a group and an arena together are at most 2.15 MB (`wide` 2.20) with
no more textures, models and animations. Boss and event battles (`0x10000000 |
battle`, their own table) never read these records, but a few scripted
fights start the area's first encounter like a random battle
(`g_gameMode2 = encounter | stage << 16 | area << 8`: `script03`,
`script04`, `script05`, `script07` case 5, `script09` command 0x232), so
`battle_in_init` rolls their group from the shuffled records too; the
player-facing texts say so instead of claiming every story fight stays.
Weapon stats (stream 6): shuffled, 40 x N random swaps of the four values
together between two weapons of one owner mask, taken when both get a power
between half and twice their own original one; the starting weapons (the
weapon of each row of `0x80327C38` and of Zero's return, `0x803282BC`),
weapon 145 (power 0) and weapon 67 (the Red Lotus Saber: armor, shield and
speed are 0, and its caption 201 has only the power's field, so nobody would
see what it got) are left out. The captions 202..206 of Spider's cards have
no field for the speed either, on the disc as here. +-n percent: each value
by itself, `value * (100 +- n) / 100` rounded, a power of at least 1, the
starting weapons with n at most 10. `--test-randomizer-codes` checks 200
seeds per option: the ranges, that a shuffle keeps each owner's set of values
and the weapons left out theirs, and that no other table changes with the
option.

Sub weapon and Force Metal values (streams 7 and 8, `read_sub_weapons`,
`read_force_metals`, `draw_numbers`): every number is a `Number` (the
addresses it stands at, s32 or s16, its original, its limits) and is rolled
by itself as `value * (100 +- n) / 100`, rounded, but never to a whole number
(for LE: a ten) outside the n percent, its sign kept: at n = 25 the numbers up
to 3 stay, at n = 10 those up to 9, and 1 always does. A cost is 100 at most
(the gauge), what a character starts with (rows of `0x80327C38`, Zero's return
`0x803282BC`) has n at most 10, and a starting Force Metal's Erosion never
rises (Massimo's two weigh 13 of the 13 he bears at level 1). The Stamina and Vitality Missiles divide by their number, so the
damage is what varies by n. A description's number that is also in two or
four fields (Protect, Full specs, the dodges) is one `Number`. The Force
Metals of a family (LE, WE, Gain WE, Power, Armor, Shield, Speed, Protect,
Full specs, Neutralizer) stay in strict order and never get more digits than
the disc's, so their names stay different and fit; LE rolls in tens. There is
no shuffle: sub weapons do not share a set of fields, and a Force Metal is
what its number says (a shuffle would swap names against prices and recipes).
Left alone, because a text would be wrong or the number is none: 21..23's
"by 10%" (plain text in every language), 40..42's 25 (the caption's number,
a level in code), 43's 100 (told nowhere), Force Metals 67 and 68 (the
German caption prints an empty string slot instead of the amount), 69's 25,
73's x 5 and 34's +25 % (plain text), 41..66 (levels and flags; only their
Erosion varies).

The names: dictionary 5 (`namforce`) holds the amount as digit codes
(`0x092..0x09B`) at the end of the name, in every language. `write_names`
writes them in place in the game's dictionary (`g_dic[5]`; never longer, so
the chunk keeps its layout; the entry's count shrinks with a digit) and
`game_text::set_amount` in the port's own copies, from which the pages, the
lexicon and Discord take them. `set_arc` calls `randomizer::names_loaded`
when it resolved a dictionary chunk (type 0x10), so a language or archive
loaded later gets this game's names too. A name that ends in neither the
disc's nor one of this run's numbers is left as it is, with a warning.

Force Metals already worn follow the table, and so does everything derived
from it but the maximum LE, which the status block holds (+20, set by
`get_pl_max_le` at every change of equipment). Two starts take a party from
one table to another without that: New Game+ (`ngplus::apply`, when
`randomizer::force_metals_differ` finds other values in the source's record
than in the new game) and the boss rush from a randomized slot
(`boss_rush_started`). Both call `ngplus::fit_force_metals`: the maximum LE
is set again, and what is now too heavy (`b_get_h_lv` above 0) goes to the
stock, the heaviest first. `--test-randomizer-codes` checks 200 seeds per
range: ranges, limits, order, digits, the names in three languages, that no
other byte of the two tables and no other option's table changes, and that
the originals come back byte for byte.

Starting equipment (stream 9, `draw_gears`, block by block in the order of the
ids, Zero's return last). A thing can be drawn when the equip pages offer it to
the character (`b_wep_equip_check`, `b_sub_wep_equip_check`, `b_fm_equip_check`),
it is nothing the character starts with originally and not drawn yet for this
block; never a weapon without power (145), nor the SFM fragments (39, 40). The
Erosion together stays within what the character bears at the level of the join
(block +200 and +18 of the levels' rows at `0x803282D8`, up to the level its EXP
give: 10, 4, 9, 13, 18, 20, 15 and 13; Minus Metals count as 0), so nobody starts
in a Hazard. The chosen fighter of a Solo battles run joins at a lower level (1 to
5): `fighter_joins` puts what is too heavy for it into the stock
(`ngplus::fit_force_metals`), and what Zero's return replaces comes there through
`rejoins` (`originals_to_stock`). `similar` measures strength by what the tables tell of a thing's
place in the game. Weapon: the four cheapest of the character's that shops trade
and whatever costs as much as the fourth, without Zero's Ichimonjis (their attack
does 40 percent, `attack_percent`), and for Zero's return not the one drawn for
chapter 1. By the damage formula, at the true level of the join against the
enemies of that chapter, these do 1.1 to 1.5 times the original's damage for X, 1.3
for Zero (his Rapier more), 1.0 to 1.3 for Spider, 1.1 to 2.0 for Massimo, 0.7 to 2.0
for Marino, 0.8 to 1.5 for Axl and 0.7 for Zero's return; Cinnamon's do 2 to 6
times (her own does next to nothing at level 1). Sub weapon: within 1000 zenny of
the one it replaces. Force Metal: an Erosion within 3 of the one it replaces, a
price of at most 2000 (three of the four originals have none, so the price alone
cannot tell). An empty place stays empty. `any`: every weapon, two sub weapons,
none to all of the slots filled.

What must not be lost: the starting weapons (25, 50, 51, 77, 100, 125, 150, 175)
and the Force Metals 34 (Massimo Plus), 37 (Fat Slicer) and 72 (Bluff) are in no
shop, box, drop, steal or recipe (`irreplaceable`: flag 4 of the price, not for
sale). `pl_add` calls `randomizer::joined` (`battle/btl_start_gear_manual.cpp`,
fixups hook) after it put the joining character's equipment into the stock and
before its end takes it from there: each of them that is nowhere in the stock is
added so the Data library can be completed. Switching Spider back on skips this
step to prevent a free spare with every switch. With any settings, if the
block's weapon was sold, `joined` equips the original starting weapon instead
(`start_weapon`), adding one only if the stock lacks it too. With randomized
starting equipment it also sets the maximum life energy again,
which `pl_status_set` works out before the Force Metals count. The challenge No
Force Metals follows in `pl_add` (`challenge_on_join`) and in `start_new_game`:
the drawn ones go to the stock. New Game+: `ngplus::apply` writes the carried
blocks over X's, and `keep_on_join` keeps the others'; without the equipment
the blocks get this table's (`levels_without_equipment`).

The "at most 10 percent" of the three value options goes for the new starting
equipment and for what is put into the stock with it (`starts_of`), and the
Erosion of the new ones never rises either; the weapon stats' shuffle leaves both
out. Without the option the lists are the same as before, so older codes keep
their tables. `--test-randomizer-codes` checks 200 seeds per value: the masks, the
limits, the Erosion, the values' 10 percent, that every other table is the one
without the option as far as it does not depend on the start, that only the seven
numbers change in memory and come back, and the stock at a join of every
character (each original thing once, a sold weapon replaced) and the spare and
reserved copies on the Sell page. No story script or help page needs a certain
weapon or sub weapon.

Enemy weaknesses (stream 10, `draw_weaknesses`). The disc's table: of the 115
enemies with a name 76 take 100 % from everything, 39 do not; the usual set is one
weakness (150 or 200 %) with one resistance (75 down to 25 %) or absorption
(-100 %) and one 100 %, 0 % does not occur. `read_weaknesses` puts the entries of
one enemy together (`Foe`: the same English name and the same values: Wild
Jango and his rematch, three of the four Botos (31 with 40,000 life energy and 100
and 101 with 3), and by hand Epsilon with Eject Epsilon, whom he turns into, and the
two Supra-Force Metals): 93 enemies. The fourth Botos (102, 12,000 life energy, event
battles 84 and 86) takes 100 % from everything on the disc, where the others take
50 / 150 / 100, so he is an enemy of his own: with `elements` he stays as he is, with
`similar` he takes part in the swaps by himself.
`elements`: an enemy's three values go to the elements in another order, drawn
among those that differ from the original one, so whoever had a value other than
100 % is worth analyzing again and nobody is stronger or weaker as a whole.
`similar`: first 40 x N random swaps of whole sets, taken when both enemies are
bosses or both are not and each is within 10 levels, or a third of the higher level,
of the enemy whose set it gets (`near_levels`; without the third the last bosses
would have nobody to swap with); then the same reordering. The sets are only moved,
so there are as many weaknesses, resistances and absorptions as on the disc, on about
16 enemies that had none (the self-test logs the numbers). Left out:
the seven that react to a named element (a condition 1, 2 or 3 of a reaction: hit by a
fire, water or thunder attack: Duckbill Mole, Super Tripuffer, Fire Glob, Plasma
Glob, Gulpfast, Mega Mantor, Liquid Glob; `g_foeKind` 1), because their tactics and
messages ("absorbed flame for Power Boost") are about it; they are also the only ones
that heal each other with an element (skills 20 and 21 on their own side: Duckbill
Mole and Gulpfast). Twotails and Incentas (28 and the rematch 99) change their elements
in the fight (`g_foeKind` 2: a reaction with command 7, message "Elemental Change"):
they swap with nobody, and the order drawn for them is applied to the values of
every state, so each form still has one weakness and one absorption. Their looks
and attacks stay: the flaming Incentas can be weak to fire. No other code depends on an
enemy's own element.

Fairness: a set only ever helps or hinders attacks with an element. Every
character's starting weapon has none, neither have most of their weapons, and with
`randomizer_start_equipment` the original starting weapon goes into the stock.
The manual recommends keeping an element-free weapon when selling spares.
The stronger enemies of a New Game+ (`ngplus_enemy_setup`)
and the difficulty change other fields of the unit. Who shows the values: the
analyzer and the battle info read the unit, the enemy lexicon (F1 and the field menu's
page, `lexicon::entry`) asks `active_weakness`, so what it tells of an enemy known
from another game is right for the game in play. `--test-randomizer-codes` checks
200 seeds per value (who stays, the entries of an enemy alike, no enemy with its old
set, the sets of the bosses and of the others complete, the levels, no other
option's table changed) and runs `set_weaknesses` on a copy of the disc's chunk: no
other byte changes, the states follow the table, a second call and a game without the
option change nothing.

#### Shuffled story bosses

`platform/story_bosses.cpp` (stream 11, `randomizer_bosses`, experimental). 15 of the
18 story boss fights take part: the event battles 2, 3, 10, 16, 20 (which changes
into 21), 68, 74, 73, 78, 81, 87, 88, 95, 96 and 97. Not 82 (Botos with 3
life energy; his 0 EXP divide by zero in the results elsewhere), 104 (cannot be
won), 105 (the last fight), the rematches 98 to 102 and the secret boss 103.
"Place" is the event battle the story starts, "boss" the one whose enemy fights
there.

The record of an event battle (`records_of`, `check_records`):

| Offset | What | From |
| --- | --- | --- |
| +0 s16, +6 s16 | song; the stream before the fight (a voice) | boss |
| +2 s16, +60 | background, arena | place |
| +16 s8, +17 s8 | number of enemies, the boss's slot | boss |
| +18 s16 | flags: 1 no escape, 2 no Final Strike (74, 104) | place |
| +20, +28, +36: 4 x s16 each | the enemies; held at 1 life energy until the last blow is shown; the enemies to load (helpers, the second form) | boss |
| +48 3 x s8 | lineup (Zero and X at 2, Spider and X at 10, Zero first at 73; the party fills the rest) | place |
| +52 s8 | how many events are looked at (Epsilon 1: his second form switches the victory on) | boss |
| +54 s16 | first camera | place |
| +64, +92: 28 bytes each | event 0, the party fell, and event 1, the victory: {who, what, value, 0, action, next `g_gameMode`, next `g_gameMode2`} | place, but the victory's action |

- The victory's action is how the boss leaves (`b_boss_out_task`: 4 his exits 0
  and 2, 5 exit 1, 1 at once and without results). Wild Jango, Silver Horn and
  Mad Nautilus have no exit 1 and the game crashes or hangs with another one's
  action, so it is the boss's own (1 becomes 5).
- Two places have action 1 in the original, 3 (Spider) and 74 (Shadow's first
  fight): no results screen, 0 EXP and zenny. Up to 0.5.0 another boss kept it and
  paid nothing either. Now he leaves by his own exit and the normal results follow:
  `battle_event_fin` writes the next mode and "with results" (its parent's +44 / +48
  and +52: 1 for the actions 2, 4, 5 and 6), `battle_in` then runs `make_result`,
  and `battle_in_fin` waits for its end before it takes the next mode, the same
  one either way (3 leads to scene 8, 74 to scene 0x33 with Zero's return). With the original
  boss at home the record is the disc's.
- Psyche changes into Mad Nautilus by an event with action 9, which goes on in
  battle 21 with that one's record. So the place's record keeps this event of
  his, and record 21 gets the place's flags, arena, defeat and victory. The
  battle's id stays the place's (`battle_tbl_init`). Epsilon changes within his
  battle (`em24_skill185`: enemy 34 into 36).
- Spider has no exit: his own fight ends at once, and `enemy_die` takes him from the
  battle in state 2 (a unit's +6), whose end `b_boss_out_task` waits for with
  every other boss. `frame` ends it (3) once he is gone.
- What a boss says in the fight is in his reactions (`b_enc.arc`) and moves with him;
  the defeat's message and the results name the boss who fought. The defeat at 88,
  which the story allows (event 0 leads to scene 76), belongs to the place. The
  scenes are demos (`0x802C3958`) with the original's model and text; nothing in them changes.
- The archives of a battle fill at most 11.6 of the 14.2 MB with any boss at any
  place (measured; the highest is Mach Jentra at home).

Strength (`enemy_setup`, first thing in `ngplus_enemy_setup`, so for every
enemy `b_enemy_add` sets up and for Eject Epsilon): the original values are no
use at another place (1,800 to 78,500 life energy), and the level curve
alone misses the place's boss by a factor of 0.4 to 2.4 in life energy and 0.02 to 3
in power. So the boss gets that boss's level, power, armor, shield, speed, base
damage and interrupts limit; his forms share the life energy as they share their own
(Epsilon's two get 40 % of it, below);
the last form pays EXP, zenny, Force Metal Energy and drops, every form can be
stolen from. At 3 and 74, where the original pays nothing, `kPays` says what: 500 EXP, 400
zenny and 120 Force Metal Energy, and 10,000, 10,000 and 700, between the fights
before and after them (2: 200, 250, 60; 10: 1,000, 500, 200; 68: 10,000, 12,000, 800; 73: 9,000,
8,000, 600), no drops. They go through the unit's values like every other boss's, so
the finishing blow's doubling, No EXP, the difficulty's percentages, the cheats and New
Game+ work on them. Every other place pays what its original boss does, whoever fights. Helpers go along the curves of `ngplus_enemies.cpp` from the boss's level to the
place's. A New Game+ with stronger enemies then raises these values (`level` gives
it the level of the unit that calls a helper) and the difficulty applies to the
result, as in any battle.

The original EXP bonus in the results (`get_bonus_exp`) uses one rule for every event battle: points for the
turns (work +1921640: up to 8, 16, 24, 32, 40, 48 and 64 give 100, 50, 40, 30, 20, 10 and 5), 10 each if
nobody fell (+1940952 is 0), if a fighter hit a weak point (+1940948) and if nobody used a Hyper Mode
(+1940956 is 0), 5 for an Action Trigger as the last blow and the number of hits of a Final Strike (+1940960).
More than 10, 20, 40, 60, 80 and 100 points are 10, 20, 30, 50, 75 and 100 %. `b_jakuten_check` sets the weak
point: a fighter's hit whose element or kind the enemy takes 150 or 200 % from (factor 1 or 0 at +92..+116 of
its data); a critical hit (`b_critical_check`) has nothing to do with it. Six of the fifteen have no such factor
in any form (2, 20, 74, 73, 96, 97), nor have the helpers they bring, so at another place they would cost the
player points its own boss gives: with 17 to 24 turns 30 % instead of 50 %. `story_boss_weak_point` (`weak_point_given`)
counts the points as reached when the boss who fights has no weak point and the place's own one has; both are
looked up in the battle's enemy table, so randomized weaknesses count. Nothing is taken away where it is
the other way round. The turns start again at 0 when Psyche changes into Mad Nautilus (`battle_event_s04_02_hensin`,
the only place that resets them), at 20 as elsewhere; Epsilon's change does not touch them.

For a boss away from home, `story_boss_bonus_turns` gives one extra turn per eight for each
missing fighter. At the results the party list still includes any guest and defeated fighters,
so a defeat cannot extend the limits. The score uses the ceiling of eight times the turn
count divided by 9 for a pair or 10 for one. The counter itself, its display, the rest of the
points and the EXP percentages stay unchanged. A party of three and a boss at home keep
the original limits. The place already sets the boss's strength and base EXP, including
any adjustments for party level in New Game+.

Two things do not follow the values:

- A sub weapon attack (flag 2 at +28 of its effect without 1 and 0x100) does
  amount * (1 + power / 100) * (1 - defence / 500) with an amount of 150 to 600
  whatever the level. `b_sub_damage_calc` asks `story_boss_sub_amount`, which
  multiplies an enemy's amount by the life energy X usually has at the place / at the
  boss's own place, and by the ratio of the two power terms: the hit takes the
  same share of a life bar as at home.
- Drains (10 to 75 % of the life energy left) and the heals of Eject Epsilon, Jentra,
  Incentas and Silver Horn are shares already. Metacrush leaves its target 1 life
  energy everywhere.

Measured for 0.5.0 with one or two fights per pair: plain attacks with the strongest weapon
of the shops, no sub weapons, a usual party of the place (at 2 with Zero at level 16, though
he has level 5 there) that never loses life energy, and the same random number every frame
(`--force-seed`). The first number is the life energy the attacks would have cost in the whole
fight, the second the length in turns, both against the original boss there. A fight repeats the
same rolls that way and Scarface's drains find a full life bar every time, so the numbers only
tell the big differences; below a factor of 1.5 it is no finding. The rule of "shuffled" goes by them
and stays as it is, as codes need it. The numbers for the gentler rule below are better ones.

| Place (its fight: life bars lost, turns) | Bosses there |
| --- | --- |
| 2 (0.8, 16) | 3: 0.2, 0.7; 10: 0.5, 0.7; 16: 1.4, 0.9; 20: 1.7, 2.1; 74: 0.6, 0.9; 88: 1.4, 1.0; not allowed: 68: 7.8, 4.9; 81: 3.0, 4.3; 87: 4.1, 1.8; 96: 11, 2.6 |
| 3 (0.7, 17) | 10: 1.1, 0.6; 16: 3.1, 1.3; 74: 1.6, 0.8; 87: 1.1, 0.9; not allowed: 2: 9.0, 4.1; 88: 6.8, 2.3 |
| 10 (2.0, 30) | 3: 0.5, 1.3; 16: 2.5, 1.6; 20: 2.4, 2.4; 74: 1.7, 1.1; not allowed: 2: 5.0, 5.9; 78: 3.2, 1.7; 87: 3.4, 1.6; 88: 6.4, 3.7; 96: 8.4, 2.9 |
| 16 (6.8, 50) | 2: 1.1, 2.3; 68: 1.5 to 2.0, 1.7 to 2.0; 78: 0.9, 0.9; 87: 2.2, 1.2; 97: 2.5, 1.8 |
| 20 (3.5, 77) | 68: 0.8, 0.9; 73: 1.3, 0.5; 78: 1.3, 0.6; 97: 2.0, 1.1; not allowed: 87: 3.5, 0.8 |
| 68 (3.8, 55) | 10: 0.7, 0.6; 73: 0.6, 0.7; 78: 0.9, 0.6; 87: 0.6, 1.0; 97: 2.2, 1.7 |
| 74 (2.1, 28) | 3: 0.7, 1.1; 20: 0.9, 1.8; 68: 2.2, 1.9; 78: 3.0, 1.8; 88: 1.5, 1.4; 97: 1.4, 2.2; 16: 0.4, 0.9 (below); not allowed: 87: 8.4, 2.5; 96: 14, 4.3 |
| 73 (11, 63) | 2: 0.3, 0.9; 3: 0.6, 1.0; 87: 1.4, 2.8; not allowed: 16: no end (he absorbs water, the element of the weapon used); 20: 3.2, 9; 68: 3.5, 9; 81: 1.9, 4.0; 97: 0.7, 3.1 |
| 78 (8.1, 93) | 68: 1.0, 0.7; 87: 1.9, 1.2; 95: 2.1, 0.9; 97: 0.9, 1.1; not allowed: 96: 4.4, 1.3 |
| 81 (3.3, 64) | 73: 0.9, 0.8; 87: 1.2, 1.1; 97: 2.2, 1.7; 16: 1.5, 0.8 (below); not allowed: 96: 7.7, 2.1 |
| 87 (4.8, 86) | 2: 1.3, 1.6; 10: 1.2, 0.9; 16: 1.7, 0.8; 78: 1.6, 0.7; 97: 1.5, 2.3; 96 with 40 %: about 3, 0.7 |
| 88 (3.9, 53) | 3: 0.2, 0.7; 20: 0.4, 1.1; 87: 0.5, 0.8; 97: 1.8, 1.2; 96 with 40 %: 2.5, 0.8 (with 100 %: 6.0, 2.1) |
| 95 (5.2, 65) | 81: 0.6, 1.0; 87: 0.2, 0.7; 97: 0.9, 1.2; 96 with 40 %: 2.6, 0.8 (with 100 %: 3.8, 1.6) |
| 96 (16, 105) | 10: 0.2, 0.7 |
| 97 (4.9, 109) | 2: 1.0, 1.0; not allowed: 96 with 40 %: above 3 |

Epsilon is the exception: Metacrush makes up about half of what he costs, and Eject
Epsilon heals himself by half, later a quarter of his life energy every third turn or
so, more than plain attacks do. So he only goes to places of the chapters 8 and 9 (87, 88, 95),
where a party has the means the story expects against him, with 40 % of the
life energy (`kEpsilonLife`).

A boss who absorbs an element (Silver Horn water, Wild Jango and Scarface thunder, Jentra and
Incentas fire) is healed by a weapon of that element as in the original game: with X's
and Zero's water weapons of chapter 6 Silver Horn at 74 has no end, without them he is one of
the easier ones there. Sub weapons and the others' weapons still hurt him, and after a defeat the
last save lets the party change its weapons; every starting weapon is free of elements.

The rule of "shuffled" (`Rule::kShuffled`: `draw`, `may`; codes are shared, so it must never change). Four places
draw first, each from its list (`kLists`) and nobody twice: battle 3 (X alone) from 10, 16, 74
and 87, 2 from 3, 10, 16, 20, 74 and 88, 10 from 3, 16, 20 and 74, 73 from 2, 3 and 87.
The first three are teaching fights, where the other bosses cost 3 to 11 times as much; 73
was measured with Zero alone and one weapon, so nobody who absorbs an element may come (he could
not be hurt), nor who takes several times as long (in the game the lineup only puts Zero
first there and the party fills the other two places, so this list is stricter than it need be;
it stays, as codes need it). The other 11 places get the bosses
left in any order. The whole draw is repeated until nobody is at his own place, Epsilon
is at one of his three places, and no pair of `kNever` came up: the two fights of Shadow
and of Scarface, which would look like no change, and Ferham at 20 and 74.

The gentler rule (`randomizer_bosses=similar`, `Rule::kSimilar`, `kFits`) only has pairs
whose fight was measured to be about as hard as the original one there, or easier. All of
them are pairs of the first rule. Where a boss took too long or cost too much he gets a
share of the place's life energy (`life_percent`, 35 to 85 %) and was measured again with it.
The limits, against the mean of the original fights there:

- at most 1.4 times the life energy lost, at most 1.5 times the turns and the time;
- the party's biggest single hit at most 0.7 of a life bar, or 1.5 times the original boss's;
- for a fighter alone (Solo battles) at most 1.6 times the life energy, 2.3 times the turns and
  2.1 times the time.

How it was measured: a measuring build that logs every hit and draws nothing (four fights compared
with drawing: the same hits); the battle started from the debug stage select with a usual party of the place
(2: X at level 6 and Zero at 5; 3: X at 8; 10: X and Spider at 12; 16 and 20: X, Spider and
Massimo at 16 and 20; then X, Zero and Axl at 25, 28, 29, 30, 33, 36, 38 and 40) and the strongest
weapons of the shops; plain attacks by auto battle. The random state is set once before the fight,
a different one per fight, and runs on as in a played game. The party really loses its life energy; a member a hit
would leave with less than a tenth is healed to full first, which costs no turn, so nobody falls by a hit and
drains take their share of what is there. Six fights per pair and eight per original.

Per boss: life bars lost, turns and time against the original boss there, then the biggest hit in life
bars; in brackets his share of the place's life energy. For the place's own fight the numbers themselves,
the time in minutes.

| Place (its fight: life bars lost, turns, minutes, biggest hit) | Bosses there |
| --- | --- |
| 2 (3.6, 40, 2.7, 0.58) | 3: 0.7, 0.8, 0.8, 0.24; 10: 0.9, 0.7, 0.7, 0.51; 16 (65 %): 0.5, 0.5, 0.5, 0.44; 74 (80 %): 0.7, 0.6, 0.6, 0.75; 88 (70 %): 0.5, 0.5, 0.5, 0.38 |
| 3 (0.5, 12, 0.8, 0.20) | 10 (55 %): 1.0, 0.5, 0.5, 0.40; 16 (40 %): 1.3, 0.8, 0.8, 0.37; 74 (45 %): 0.5, 0.6, 0.6, 0.50 |
| 10 (2.0, 31, 2.4, 0.36) | 3: 0.4, 1.1, 1.0, 0.13; 16 (60 %): 0.9, 1.0, 0.8, 0.50; 20 (35 %): 0.6, 0.9, 1.2, 0.21 |
| 16 (5.5, 55, 4.5, 0.50) | 2 (50 %): 0.5, 1.0, 0.9, 0.29; 3: 0.7, 1.1, 1.1, 0.23; 10 (85 %): 0.7, 0.7, 0.8, 0.55; 20 (50 %): 0.8, 0.9, 1.4, 0.26; 74: 0.9, 0.8, 0.7, 0.75; 73: 0.9, 0.9, 0.8, 0.75; 78 (85 %): 1.0, 0.7, 0.9, 0.46 |
| 20 (6.2, 73, 8.3, 0.30) | 2: 0.4, 1.0, 0.7, 0.25; 3: 0.2, 0.5, 0.4, 0.26; 10: 0.6, 0.5, 0.4, 0.54; 78: 0.8, 0.6, 0.5, 0.48; 88 (70 %): 0.6, 0.6, 0.5, 0.37; 95 (60 %): 0.6, 0.5, 0.4, 0.37 |
| 68 (3.8, 56, 3.9, 0.59) | 2: 0.4, 0.8, 0.7, 0.25; 10: 0.6, 0.6, 0.5, 0.52; 16: 0.6, 0.7, 0.6, 0.50; 20 (60 %): 0.9, 0.9, 1.4, 0.48; 74: 0.4, 0.6, 0.5, 0.50; 73: 0.4, 0.7, 0.6, 0.50; 78: 1.0, 0.6, 0.6, 0.42; 81 (50 %): 0.7, 0.8, 0.8, 0.25; 87: 0.5, 0.9, 0.7, 0.39; 88 (45 %): 0.4, 0.4, 0.4, 0.33; 95 (45 %): 0.5, 0.4, 0.4, 0.31 |
| 74 (2.3, 30, 1.7, 0.75) | 2 (40 %): 0.5, 0.8, 0.8, 0.25; 3: 0.7, 1.1, 1.2, 0.13; 10: 0.8, 1.0, 1.1, 0.49; 68 (40 %): 0.8, 0.7, 0.9, 0.35; 78 (60 %): 1.2, 0.7, 0.9, 0.39 |
| 73 (4.5, 45, 2.7, 0.68) | 2 (50 %): 0.3, 0.8, 0.7, 0.25; 3: 0.6, 1.0, 1.0, 0.20 |
| 78 (9.5, 81, 6.4, 0.41) | 2 (60 %): 0.3, 0.8, 0.6, 0.25; 3: 0.5, 0.7, 0.5, 0.38; 20 (55 %): 0.8, 0.8, 1.1, 0.61; 74: 0.4, 0.7, 0.5, 0.65; 87 (70 %): 0.8, 0.9, 0.6, 0.41; 88 (45 %): 0.6, 0.5, 0.5, 0.41; 95 (45 %): 0.6, 0.5, 0.4, 0.43 |
| 81 (9.6, 167, 12.6, 0.25) | 2: 0.2, 0.5, 0.4, 0.25; 3: 0.1, 0.3, 0.2, 0.15; 10: 0.4, 0.3, 0.3, 0.34; 20 (85 %): 0.4, 0.5, 0.7, 0.24; 68 (55 %): 0.3, 0.4, 0.3, 0.36; 74 (75 %): 0.2, 0.2, 0.2, 0.50; 73 (75 %): 0.2, 0.2, 0.2, 0.50; 87: 0.3, 0.4, 0.3, 0.33; 88 (75 %): 0.4, 0.3, 0.3, 0.33; 95 (75 %): 0.4, 0.4, 0.4, 0.29 |
| 87 (5.1, 83, 4.7, 0.34) | 2 (40 %): 0.4, 0.6, 0.6, 0.25; 3 (55 %): 0.3, 0.5, 0.5, 0.18; 10 (55 %): 0.7, 0.4, 0.5, 0.40; 16 (45 %): 0.6, 0.4, 0.5, 0.50; 74 (60 %): 0.7, 0.5, 0.5, 0.66; 78 (70 %): 1.1, 0.5, 0.8, 0.36 |
| 88 (3.9, 56, 4.3, 0.30) | 3: 0.2, 0.7, 0.5, 0.17; 16: 0.6, 0.8, 0.6, 0.50; 68 (60 %): 0.7, 0.8, 0.7, 0.43; 74: 0.4, 0.7, 0.5, 0.50; 73: 0.5, 0.7, 0.6, 0.50; 78: 1.0, 0.7, 0.6, 0.35; 81 (50 %): 0.9, 1.1, 0.9, 0.25; 87: 0.5, 0.9, 0.6, 0.32 |
| 95 (4.0, 60, 4.6, 0.29) | 2: 0.5, 1.2, 0.8, 0.25; 16: 0.7, 0.8, 0.6, 0.50; 20 (70 %): 0.7, 1.0, 1.3, 0.20; 68 (60 %): 0.9, 0.7, 0.7, 0.46; 74: 0.4, 0.6, 0.5, 0.50; 73: 0.5, 0.7, 0.5, 0.70; 81 (55 %): 0.6, 0.7, 0.6, 0.25; 87: 0.4, 0.8, 0.6, 0.32 |
| 96 | his own boss |
| 97 | his own boss |

The six fights of a pair scatter around their mean, in the life energy lost typically by a fifth, so a mean is good
to about 10 %. Botos' own fight (81) differs most, from 65 to 400 turns, as plain attacks go for his
helpers first and he heals himself.

One fighter alone: X with the level all the EXP gives him (7 at 2 up to 50 at 95), two or three
fights per pair and three per original, cut after 12 minutes (a group's after 16) and projected from the damage done.
The highest: life energy 1.6 times at 78 with 88; turns 2.3 times at 73 with 2 and 2.0 at 74 with 2. (At 3
X is always alone.) Botos is the exception: plain attacks of one fighter hardly get him down anywhere, at his
own place neither (0 of 3 fights ended), so everybody else is easier at 81, and he himself takes 2.3 to 8
times as long at 88 and 95 and 1.5 times at 68. A run meets him once either way. One attack of Shadow (skill 29) can
defeat whoever it hits at once, whatever the values are: that also ends the fight for a fighter alone, as at his
own places.

Left out, measured with two fights per pair at full life energy:

- Scarface (88, 95) at 16, 74 and 87: for a group he would do with 60 to 75 % of the life energy, but a
  fighter alone does not get him down there (he drains life energy and heals himself): even with 40 to 45 %
  the fight takes 2 to 3 times the turns.
- Mach Jentra (68) at 16 and 87 (2.2 and 3.2 times the life energy).
- Shadow (74) at 10 and both his fights (74, 73) at 20: single hits of 0.75 of a life bar where the original boss
  does 0.3 to 0.4; Wild Jango (10) at 78: one of 0.78.
- Botos (81) at 16, 74, 78 and 87: 1.6 to 7 times the turns.
- Silver Horn (16) at 74 and 78: no end, he absorbs water, the element of the weapons used; at 81 1.6 times the
  life energy.
- Mad Nautilus (20) at 2 and 74 (1.9 to 2.3 times the turns), at 88 (twice the time) and at 87 for a fighter alone
  (4 times the turns with 40 % of the life energy).
- Ferham (87) at 73 (2.9 times the life energy). She is not at 2, 3, 10 and 16 either, although her fights
  there were short: while her trace image is broken every turn she does nothing but make a new one, and a player
  who does anything else meets all her attacks (one found her at 3 far harder than Spider).
- Redips (97) takes 1.6 to 5 times the turns at 16, 68, 74, 78 and 87 and costs 1.5 times the life energy at 20. He
  would do at 81, 88 and 95, but he and Epsilon keep their places: everybody's fight at 96 is far easier than Epsilon's,
  who has no other place.

A few more pairs kept the limits in their two fights (3 at 68 and 95, 2 at 88, 10 at 88 and 95, 16, 68 and 81 at 20,
68 and 73 at 78, 73 at 87, 78 at 81 and 95). They were not measured further and are not in the list. The pairs of the
first rule named neither here nor in the table were not measured this way.

The same fights with a party that can fall and is never healed, at the first three places (12 fights per boss at 3, six
at 2 and 10): at 3 all four bosses were beaten every time; at 2 Hippopressor and Wild Jango never, Silver Horn and
Scarface two times of six; at 10 Wild Jango three times, Silver Horn four, Mad Nautilus six.

`draw` counts for every set of bosses already placed in how many ways the other places can
get the rest (`ways`, 2^15 numbers, made once), takes for each place one random number below
the count and so gives every one of the 33,163 orders the same chance. Epsilon and Redips
always stay, nobody else does. The orders of two seeds have on average 5.6 of the 15 places in common
(Epsilon's and Redips' included). The most common pairs: 20 at 10 in 62 % of the orders, 2 at 73 in 60 %,
68 at 74 in 58 %; the first boss is Scarface in 43 %.

Axl's forms (DNA change) go by the enemies of a battle won, not by its place:
`b_pl06_act_trg_lv_check` notes Mach Jentra (26, 0x8) and Incentas (28, 0x10) in
`0x804A328E`, and the results screen moves the note to `0x804A3280` if Axl is in the party. At
16 and 20 he is not, and `pl_add` clears the note when he joins (chapter 5): the form would be
lost, for these enemies fight in no other battle of the story. So `story_boss_early_form`
(`early_form`) sets the form's bit at once until flag 932, his joining, is set; the game does the same for
Rafflesian (40), whom a party can meet without him. `pl_add(6)` leaves `0x804A3280` alone.
A run in which he learns them boss by boss has its own way (Axl's forms, under Party options).

Names: `event_boss` (achievements, the boss rush's list, `--list-music`) gives the
boss of the original story (`original_boss`), and the song list beside him the song of the
original battle (`original_song`: the record holds the other boss's, and F1 can write the list
during such a game). Discord Rich Presence reads the running record, so the one who fights. Achievements, statistics, the lineup and Ironman go by the battle's
id, which is the place. `write` runs with the other tables
(`write_tables`), so the title, a boss rush and every other game have the disc's
records back. The spoiler log's enemy drops name, for a story boss, who pays them now and in
which chapter. `--test-randomizer-codes` draws 20,000 seeds against each rule and, for
200, compares every part of the records, the other tables, the names and the originals
afterwards; it also checks Axl's two forms with and without him.

A character's total speed (+44 of the block or +368 of the fighter, the
weapon's +32 and the Force Metals') is never below 0: `b_get_speed_wfm` (the
pages), `b_get_speed` (the time to the next turn, `101 - speed / 2`) and
both sums of `btl_hit_calc` (the chance to hit) take a negative one as 0. The
original game does not get there (its enemies have 1 or more; of its weapons
only Massimo's Protect Lances could, at a level far below the one they are
found at), but a weapon's speed of up to -48 (+-50 %) or one carried to level
1 (New Game+ with the equipment but not the levels) does: the pages would
show it without its sign, and an attacker below 0 would get the bonus
`btl_hit_calc` gives the fastest one (the target's speed below half of the
attacker's: the chance x 1.25).

The life cycle (`g_applied`: memory differs from the originals; at the
defaults nothing is ever written, so the reference runs stay bit-identical):

- `new_game` in `start_new_game` (the title's New Game and New
  Game+, which calls it before `ngplus::apply`), before
  `battle_status_init`, whose `pl_add(0)` gives X the starting equipment, and in
  the debug stage select's start (`play`, `--boot 1`: there X was set up at the
  boot and keeps the original equipment): with `randomizer=1` the options of
  the settings (a seed of 0 / empty: a new one from the clock and
  `std::random_device`) are generated and written; otherwise the originals. A
  run code confirmed in the Challenges window says both instead
  (`run_code::next_randomizer`). The spoiler log
  `save/randomizer/<flags>.txt` (named by the code, so the same
  seed with other options has its own log) follows at the end of the start
  (`write_spoiler`, called by `run_code::new_game`), when the run's code is
  known: it stands in the log.
- `title` in `title_task`'s first step (0xFE): the originals, whatever comes
  next (a reset, a game over's Continue, a quick load from the field, the
  boss rush's way back all pass there).
- `boss_rush_started` right after the boss rush's start applied the slot's
  save with `set_load_data` (`bossrush.cpp`), and `loaded` while
  `bossrush::active()` (the rush's way back restores the state from before
  it): the originals for the whole rush, so a randomized slot's rush fights
  the bosses as always; the save is randomized again when it is loaded
  after the rush.
- `loaded` from `set_load_data` (`work/tools/fixups.py` hook,
  `btl_randomizer_manual.cpp`): the FNV-1a 64 of the 0x1898 bytes of the
  master work area being loaded is looked up in `save/randomizer/saves.txt`;
  a record gives its code, whose tables are generated and written; no record
  gives the originals. The spoiler log follows once the run's code is known
  (`run_code::loaded`, `write_spoiler(false)`), when the file does not hold the
  very same text. Its name and head do not tell: runs with the same randomizer
  code share the file, and so do the saves of one run, which may differ in the
  rules and so in what the Tank boxes hold.
  Every load goes through `set_load_data` (`mc_load`, the quick load's
  title hook, the boss rush's start and return). Two saves with byte for
  byte the same master work area (the play time in frames is part of it)
  cannot be told apart; the first record found wins.
- `card_written` from `CARDWriteAsync` (a write of `RockmanX CM` at
  `0x4000 + slot * 0x2000`: the slot image `set_save_data` prepared, XOR
  0x5A) and `quick_saved` from the quick save and autosave writer: the hash
  of the slot's master work area (XOR undone: the same bytes `set_load_data`
  copies back) is recorded per place, `<place> <hash> <code>` per line with
  the places `quick`, `auto` and `card<N>` (written to a temporary file and
  renamed). A save of a randomized game replaces its place's line; a save
  of a game that is not randomized removes it, unless its bytes are those
  of a recorded save (a copy keeps that code). The file holds at most a
  line per place, so a memory card slot that is not saved over keeps its
  record however much is saved elsewhere (the first version kept a line
  per write, at most 1000, and dropped the oldest: a long run of autosaves
  could push out a card slot's record). Nothing is written while there is
  nothing to change, so a game that is never randomized creates no file
  and the folder only appears once one is played.

New Game+ reads its source slot directly (no `set_load_data`), so a new
game started from a randomized save is randomized only when `randomizer=1`.

The code (`encode` / `decode`): `MMXCMR1-` and 13 characters of Crockford's
base 32 in groups of 5: 60 bits (the 32-bit seed, then 28 option bits: 0
boxes, 1 by chapter, 2 shops, 3..4 the price variance index, 5 drops, 6..7
the encounter groups (0 off, 1 chapter, 2 wide, 3 level; up to 0.3.0 a 3 is
refused as "a newer version"), 8..9 the weapon stats (0 off, 1 shuffled, 2 +-25 %, 3 +-50 %;
0.1.0 left them 0 and refuses a code that has them), 10..11 the sub weapon
values and 12..13 the Force Metal values (0 off, 1 +-25 %, 2 +-50 %; 3 is
refused as "a newer version", as 0.1.0 and 0.2.0 refuse any of the four), 14
the box colours and 15..16 the starting equipment (0 off, 1 similar, 2 any, 3
refused; 0.3.0 and older refuse both; the box colours have a second, higher bit
at 21: 0 of the places, 1 each by itself, 2 of the contents, 3 refused; 0.6.0
and older refuse bit 21), 17..18 the enemy weaknesses (0 off, 1
elements, 2 similar, 3 refused; 0.4.0 and older refuse them), 19..20 the story
bosses (0 off, 1 shuffled, 2 similar difficulty, 3 refused; 0.4.0 and older
refuse them too, 0.5.0 knows bit 19 only and refuses bit 20), 22 is 0,
23..27 the second check below) and a check character (FNV-1a 64 of the payload mod 32). That one does
not see the three highest bits of every payload byte, so about 7 % of the
single wrong characters pass, and those bits include 14, 15 and the encounter
groups. So a code with an option 0.3.0 does not know (bit 14 or higher, or 3 in
6..7) carries a second check in its first character, 1..31 (`sealed`: a
weighted sum of the 11 characters after it mod 31, plus 1), which is 0 in every
other code: one wrong character never switches such an option on or off, and
in such a code none passes. The older codes stay as they were, and older
versions still find the check character right and say "a newer version". New
options go into bit 22 and are covered as they are.
Decoding ignores case, spaces and dashes, reads O / I / L as 0 / 1 / 1, and
refuses other versions (`MMXCMR2...`) and option bits this version does not know
("a newer version"). `--test-randomizer-codes` checks 500 random round trips, the
loose spellings, every single wrong character of 100 codes and the error cases;
`--randomizer-tables` writes the generated tables as numbers (two runs of a
code write the same file, another seed differs in every part).

The Extras tab's section edits the `randomizer_*` keys (`Apply::Live`: they
take effect at the next new game, which it says in so many words), shows
the game in play ("This game: randomized, flags ..." with Copy and the
spoiler view, `spoiler_text` of the active tables in a read-only
multi-line field, which `write_spoiler` renews while it is open: another save
or another choice whose weapons are found; or "not randomized"), the presets (Custom when the
options match none) and the flags of the current options (seed 0 while it
is empty: "the seed is chosen when the game starts") with Copy, Paste and
Use; a text that is no code shows why under the field and changes nothing.
Automated runs keep their own clipboard string and never touch the
system's. `--test-randomizer-ui` (host.cpp `test_randomizer_frame`, steps of
`randomizer::test_ui`) shows the presets, custom options, a copy pasted
back in lower case with spaces, a mistyped code, a run code and the spoiler view.

`platform/run_code.cpp` is the code for a whole run. A game has one when it is
randomized or began with a challenge rule; a rule added or given up later does not
change it. `MMXCMRUN1-` and 9 to 29 characters
in groups of 5, the first bit of a field the highest:

| Bits | Content |
| --- | --- |
| 1 | the randomizer's block follows |
| 3 | 0 New Game; 1, 2, 3 New Game+ with the enemies off, by cycle, by level; 4 New Game+, its enemies not known; 5 not known which of the two |
| 3 | difficulty: 0 not known (nor the encounter rate), 1 Normal, 2 Easy, 3 Hard, 4 the four percents follow |
| 1 | the encounter rate follows (else 100) |
| 16 | the rules at the start (`challenge::Rule`, ten so far); the highest, bit 15, is True Ironman, only together with bit 8 |
| 3 | Solo battles' fighter + 1, 0 the first of the party |
| 1 | only this fighter's weapons are found (`challenge::own_finds`); 0 without a fighter |
| 1 | Axl learns his forms boss by boss (`challenge::boss_forms`); 0 unless he is the fighter |
| 1 | 0 |
| 23 + 32 | randomizer: its option bits (as in its own code) and the seed, never 0 |
| 4 x 9 | enemy life energy, damage, EXP, zenny in percent |
| 8 | the encounter rate |

Then zero bits up to a whole character and three check characters. The check is a
Reed-Solomon code over GF(32) (x^5 + x^2 + 1, roots a, a^2, a^3, the number of
characters fed first): two codes of one length differ in at least four
characters, so up to three wrong ones are always found; another length or more
wrong ones pass once in 32768. The alphabet is the randomizer's with U for Q:
in the game's font a Q is a 0 (looked at in both sizes); a Q is read as U. O, I
and L are read as 0, 1 and 1, the last two also as the digit of `MMXCMRUN1`
(and of `MMXCMR1`): that font draws a 1 as a bare stroke.
`decode` writes what it read again and refuses the code if that differs
("newer"), so every unused value or bit is free for a later version: rules from
bit 10 to 14, option bit 22, the 0 bit (more blocks at the end),
kinds of game 6 and 7, difficulties 5 to 7. A later version must give its
additions a value this one never writes; a new layout is `MMXCMRUN2`. (Bit 15 of the
rules, True Ironman, is no rule of its own: new rules go on from bit 10.) A code
without randomizer and without a rule is refused as well. Up to 0.4.0
`randomizer::decode` answers a run code with "made by another version of the
randomizer". 0.5.0 has 0 in the bits of the finds and of Axl's forms: it refuses a
code that sets one of them, or True Ironman's bit, as "made by a newer version", and
every code without them is the same in both versions (checked with the published build).

`run_code::new_game` (game.cpp, last in `start_new_game` and in the debug
stage select's start) makes the code from the state itself: the active tables' options,
the rules and the fighter, New Game+ (`starting`, `begin_new_game`) with
`ngplus_enemies`, `difficulty::percent` and `encounter_rate` (percents equal to
a preset's are that preset). It stays in memory until `title`, another load or
the boss rush's start. `save/runs/saves.txt` keeps it: `<place> <FNV-1a 64 of
the master work area> <code>`, the places and hooks of
`save/randomizer/saves.txt`, called after them; a code of a newer version stays
as it is. A game without a code whose first rule was added later (`challenge::switch_on`)
has `-` (`kNoCode`) in its place: without the line `loaded` would make up a code that
says the game began with that rule. v0.6.0 drops such a line as damaged (a warning) and
makes up that code, which then stays with the save (checked with the published build).
`loaded` without a line there makes one from the two other records:
the rules on and switched off, the fighter, the randomizer; New Game+ if
`level_limit::available`, not known if the game was cleared more than once
(`g_word21BC`), without the difficulty and the New Game+ choice, which no
record holds. Versions up to 0.4.0 neither read nor write the file; a save made
there has other bytes, so its old line does not match and the code is made
from the records too (checked with the published build).

The code for the next new game is the setting `run_code` (`choice`: decoded
each time; a randomizer code goes there too and fits both kinds of new game).
`Paste` and `Use` of the F1 section set it, or, for a randomizer code, the
`randomizer_*` keys as before (which also takes a chosen run code out and
switches Randomize on). `challenge_select_open` reads it for the kind of new
game: one that does not fit (`Problem`) is named in the window and nothing of it
is used. Start calls `run_code::accept`: the randomizer of the code is this
one game's (the keys stay), and a difficulty or encounter rate that differs is
written to the settings (`settings::set`, saved), which the window's second
line has said in orange. The enemies of a New Game+ go to `ngplus_enemies` as
the row's choice always does; its value is orange while the code's differs from
the setting (`code_sets_enemies`). With a code the window opens without
`challenge_select` as well (`challenges_first`, game.cpp).

The other parts read the randomizer and never change it: the enemy lexicon's
details show `active_drop` and `active_weakness` (the active table's drop and
elements, "(randomized)" where they differ, the original in the tooltip); Discord Rich Presence joins
"Randomizer" to the chapter of the state line ("Chapter 3 · Randomizer ·
Lv. 12 · X, Zero") while `active()`; achievements and statistics count as
in any game (no achievement depends on what the randomizer shuffles: the
GBA radar's treasures, bosses, the Force Metal Generator and the battle
counts stay; the cheat lock, `achievements::cheat_blocks`, is unchanged). Item names in the spoiler log come
from `game_text` (`namitem`, `nambuki`, `namforce`, `namsubw`, `namspitm`,
`namkey`, `namomake`); category 5 is Force Metal Energy and 6 zenny
(`item_add` adds 0x50000 to `0x804A2C98` and 0x60000 to `0x804A2C94`).

On top of these tables, and out of them again before the randomizer reads or writes
one, lie the additions of a Solo battles run with a chosen fighter
(`solo_shop.cpp`, `solo_finds.cpp`, see Party options below): `g_tables`, the codes
and the self-tests do not know of them; the spoiler log, `boxes_opened` and the
lexicon ask `solo_finds::find` what an item of theirs has become. The same goes for
the Tank boxes of a run without Sub Tanks (`tank_finds.cpp`, see Challenge runs
below; `tank_finds::item_in` and `kind_of`). `solo_finds` changes weapons only and
`tank_finds` gives none, so the two never meet in a box.

Not covered: the boxes scripts place with their own contents (`script02`,
`script04` tables), the items events hand over and the enemies' own values but
their elements.

### Challenge runs

`platform/challenge.cpp` holds the rules of the game in play (a mask of
ten bits, `challenge::Rule`, and a mask of the rules switched off during
the run; a new rule goes at the end, the bits are in the records). Both are the same
for a rule chosen at New Game and for one added later (Adding rules, below);
`battle/btl_challenge_manual.cpp` enforces rules 0..5 through
`work/tools/fixups.py` hooks (its `HOOKS` list, applied only where that
file exists), rules 6 and 7 fix a setting (below), rule 8 ends with the
first defeat (`battle/btl_ironman_manual.cpp`) and rule 9 takes the EXP away
(`battle/btl_difficulty_manual.cpp`). Every one of the first six
blocks the action the way the game blocks one:
the battle menu's own "can be chosen" byte (grey, A gives the buzzer), the
buzzer (`Se_On(0, 3)`), or the game's own path of a battle that cannot be
run from. Nothing is taken away afterwards, and no game value is invented.

The battle menu (`b_menu` -> `b_menu_task`, menu work at task +24: +74 the
open sub-menu (0 the main list, 1 Sub Tank, 2 Item, 3 the Hyper Mode
armour list), +82 the cursor row, +98 + row "can be chosen"; `b_menu_main`
fills the six bytes once when the menu opens: 0 Sub Tank, 1 Item, 2
Defense, 3 Hyper Mode (or Cooldown while the fighter's +584 says Hyper
Mode is on), 4 Run (`614552 & 1` clear), 5 Analyze (an alive member with
Force Metal 79); `disp_main_menu` draws a cleared entry grey, A on it plays
sound 3 and stays). The battle texts are the `battle` message chunk of
`data/battle/{en,fr,ge}/b_mes.arc` (32-byte entries of eight lines: 1..7
the menu's names, 9..17 its help lines, 15 "Cannot activate Hyper Mode",
16 "Cannot run from this battle"). The Z button's shortcut is the fighter's
action +220, set from the Options page's `g_option21C5` (0 `b_z_sub_tank`,
1 `b_z_item`, 2 or above 5 `b_guard`, 3 `b_z_hyper_mode`, 4 `b_pl_z_esc`,
5 `b_z_analyzer`); B opens the menu (+224), L the unit change (+216).

| Rule (bit) | Enforcement points |
| --- | --- |
| No items in battle (0) | `b_menu_main` row 1 cleared (`challenge_battle_row`); `b_z_item` step 0 refuses (`challenge_z_refuse`: sound 3, the action's state +1 = 1 and +2 = 0, where `b_z_hyper_mode`'s own refusal ends, the command input) |
| No Sub Tanks (1) | `b_menu_main` row 0; `b_z_sub_tank` step 0; the field menu's Sub Tank page (`subwin_subtank_menu`): A on a recovery takes the branch of too little energy (cockpit sound +40 = 3). The Tank boxes hold something else (below) |
| No Hyper Mode (2) | `b_menu_main` row 3 unless the fighter's +584 (Hyper Mode on: the Cooldown stays); `b_z_hyper_mode` step 0, after its own refusals (+152, +584) and before it opens the armour list |
| No running (3) | `b_menu_main` row 4 (its help line is then the game's message 16); `b_pl_z_esc` takes the branch of `614552 & 1` (sound 3, `b_mess_entry` message 16) |
| No shop purchases (4) | `shop_buy_menu`: A on an article clears the "can buy" flag the stock count and zenny set (sound +36 = 3, as without the zenny); `shop_trade_menu` (the weapon trade-in, which costs the price difference): A takes the branch of its refusals (+36 = 3). `shop_sell_menu` stays |
| No Force Metals (5) | `subwin_fm_menu`: A on a Force Metal of the list (one in stock or equipped) gives sound 3 instead of `sw_equip(w, 2)`; the empty row (`sw_equip_remove`) stays. `pl_add`: right before `pl_status_set`, after its end took the equipment from the stock, `challenge_on_join` puts the joining character's Force Metals (+192.., the starting values of Spider, Massimo, Marino and Zero's return have some) back into the stock list (`0x804A3328`: equipped -1, in stock +1, the slot -1), as `pl_del` does, and works the maximum life energy (+20) out again without them (`get_pl_max_le`: a block carried by New Game+ holds it with their bonus, and `pl_add`'s end fills the life energy up to it); at the start of a new game (`challenge_party_start`, after `ngplus::apply`) the same for the party, with life energy and its maximum from `b_get_status` as `subwin_fm_menu` sets them. The equipment sets page (`pause_ext_equip_manual.cpp`) leaves Force Metals off (shown grey, counted as missing) |
| Solo battles (6) | `battle_party` (`party_options.cpp`) cuts the party to `challenge::battle_fighters()`: 1 with the rule, else the setting. What stays uncut there (battles 2, 10, 73, the boss rush, the debug battle menu) stays uncut. With a chosen fighter (`challenge::solo_fighter()`) the party is that character everywhere, not only in battles: "Chosen fighter" under Party options |
| No random battles (7) | `check_encount` (`field.cpp`) reads `challenge::encounter_rate()`: 0 with the rule, else the setting. The scripts start their battles themselves (`g_gameMode` 8), also the ones that take the battle from the area's encounter table (`script03`, `script04`, `script05`, `script07` case 5, `script09` command 0x232) |
| Ironman (8) | `battle_event_die` (`btl_core.cpp`) calls `challenge_battle_lost` in the step that shows the defeat's message; `b_die_task` (`btl_die.cpp`, the choice Retry / Load / Game Over) draws two port lines in place of Retry's help; only True Ironman refuses Retry and Load (Ironman, below) |
| No EXP (9) | `difficulty_results` (called first in `make_result`) sets the battle's EXP `0x804A3838` to 0, before the results screen shows and credits it; the screen's own line for 0 EXP ("Unable to obtain EXP") comes by itself |

The Tank boxes of No Sub Tanks (`platform/tank_finds.cpp`). 54 boxes hold Tank
Energy (41, yellow) or Tank Parts (13, pink), all in the chapters 1 to 10. While the
rule is on, each of them that is closed holds something else: `put()` writes the item
(+12) and the kind (+0, blue) into its 20 bytes of the area tables, on top of the
randomizer's; `undo()` takes them out at the places of `solo_finds::undo`.

- A chapter's contents: what the blue boxes of the original chapter hold
  (`read_originals`), each as often as there, without items of 5000 zenny or more
  (Backup, Gain Hyper, Build Hyper) and without Figure Tokens (record 27 wants
  exactly 120 of them). Left out as well is what another rule of the run makes
  useless: zenny without shops, Force Metal Energy without Force Metals, without
  items in battle the ones the field menu cannot use (item table `0x803263E8`, 36
  bytes, +16 bit 0). Below four different things the chapters before it join in, then
  the ones after it.
- They are shuffled with splitmix64 (the randomizer's seed, 0 without; the chapter)
  and dealt to the chapter's Tank boxes in the order of `pickups()`, whether a box is
  open or not. The rules counted are the ones the run has or had (`rules()` and
  `broken()`). So the contents are the same after every load, on every PC with the
  same run code, and do not depend on what was opened when.
- A rule can be added until the boss of chapter 1. Chapter 1 therefore leaves out what
  any of those three rules would make useless (`kUselessBy`), whatever the run has: a
  box opened there stays what it was. The boxes of the later chapters, none of them open
  then, are dealt anew (`switch_on` calls `refresh()` and writes the spoiler log).
- The kind stays the place's own in a randomized game with shuffled boxes and
  `kColorsPlaces`, where a color says nothing.
- An open box keeps what the player got. The records' mask (`tank=`, below) names the
  ones opened with something else in them, a bit per Tank box in the order of
  `pickups()`; the other open ones (a save of 0.6.0) stay Tank boxes. The spoiler log
  and the checklist list them so.
- `switch_off` calls `refresh()`: the closed boxes are Tank boxes again, also on
  screen (`fit_area`: the box task's +40 and +220 and the +200 of the crystal's
  effects, prio `0x24291000` and `0x24298000`, whose +196 is the address of the box's
  +216), and the spoiler log is written anew. `parts_gone()` is the number in the
  question.
- 53 of them are in `pickups()`. The last one (`kRoom`, the highest bit) is in the
  Rare Item Storage Room, stage 4 area 14: behind door 21 `set_houmotu` (`script04`)
  writes Tank Parts, pink, flag 1414 into the fifth record of `0x802FA540`, which
  behind the other doors holds something else or nothing. `make_itembox` therefore
  asks `room_box()` first, which writes the find into the record it is about to build;
  `put()`, `take_out()` and `fit_area` touch that record only while it has the flag.
  It is dealt to after the chapter's other boxes, and blue in every game: the
  randomizer does not shuffle that room. The spoiler log of a game with shuffled boxes
  lists it by itself.

Nothing counts boxes by their kind: the game's records, the achievements and the
checklist go by the flags, which stay. Tank Parts and Tank Energy are asked for by
the Sub Tank page and two recipes only (`subwindow.cpp`: 600 and 800 stored energy
set the flags 1318 and 1319, Auto Recover and Auto Sub Tank). Enemies still drop and
yield Tank Energy.

Rules 6 and 7 never write `HostConfig` (so nothing gets into
`settings.ini`): the two functions above give the value in force, and
everything that acts on or shows it asks them. On More options the row is
grey (`fixed_by_challenge`), without arrows, Left/Right give the buzzer
once per press and the help line names the rule (`kHelpFightersFixed`,
`kHelpRateFixed`); in F1, Gameplay, Random encounters is disabled with
"(challenge)" beside it and a tooltip, and Reset tab leaves the key alone.
After `switch_off` the setting counts again: `check_encount` reads it on
the next step, `battle_party` at the next battle.

While the cursor of the battle menu's main list is on an entry a rule
cleared, `b_menu_task` draws "Not allowed in this challenge run." (port
text, 24 px at (32, 24), priority 5) instead of the help line
(`challenge_battle_help`). `challenge_battle_row` keeps a bit per row it
cleared itself (set or cleared for every row each time the menu is set
up); a row the game cleared already (Run in a boss battle, Hyper Mode
while the fighter's +152 or +154 is set or its +588 is 0) gets no bit, so
its help stays the game's own (for Run message 16 "Cannot run from this
battle"). Every refusal writes a `challenge:` line to the
log. Checked against the story: the event battles cannot be run from
anyway, no battle event (`battle_event_*`, `b_choice_event_check`: the
enemies' choices) waits for an item, a Sub Tank or Hyper Mode, no script
buys or equips for the player, and the shops sell no key item. For rules 6
and 7 (2026-12): only `check_encount(t, 0)`, called by the walk and the
dash, starts a random battle, and nothing in the scripts asks for one (no
script reads a battle counter; the key items whose flags the scripts check,
1908..1916, 1921..1926, 1934 and 1935, come from boxes and scripts, an
enemy drops no key item); the battle events look at the enemies' units and
at messages, never at the number of fighters, and one fighter is what the
game has anyway once the others have fallen. So no rule
makes the game unwinnable. Not covered: the vending machines (tokens,
`vender_sys_*`) and the Force Metal Generator stay, both are no purchase
with zenny and no Force Metal put on.

**Ironman.** The event battles' records (`0x803242E8`, conditions at +64 +
28 n) send "the party is down" to event 3, `battle_event_die`, in 116 of 117
battles; the exception is 88 (Scarface, chapter 9), whose defeat goes on with
the story (event 1), so it never gets to the hook. Random battles use the
same event. `challenge::battle_lost` clears the rule's bit, sets it in the
switched-off mask and the flag `ironman_lost` (the page says Lost), and does
the same in every record of `saves.txt` with the run's id: the saves
themselves are not touched, and whichever is loaded next has no Ironman. The
id is a random number other than 0, made by `new_game` when the rule is on
and carried in the records (below). That is all the defeat costs: Retry, Load
and Game Over work as after any other (up to v0.6.0 Retry was refused), and
the help of Retry says that the rule is lost. Retry puts the copy of the
master work area back that `make_battle_core` made (`0x80561880`); the rules
are no part of it, so they stay as the defeat left them. `ironman_lost_now()`
holds from the defeat until the next one, the next title, load or new game: a
second defeat of the same battle has the game's own help again. What does not
count: running away, loading a save, leaving the game before the defeat's
message.

**True Ironman** (`challenge::true_ironman`) is no rule of its own but a flag beside
Ironman, so the badges, their number and `three-rules` stay as they are. At the
defeat `battle_lost` does the same as above and sets the flag in the same records:
lost and the flag together (`SaveRecord::locked`) mean that the run is over. The file
is written in that step, the first frame of the defeat's message. `run_over()` holds as
long as `ironman_lost_now()`: `b_die_task` starts on Game Over (`challenge_die_choice`),
draws Retry and Load grey, gives sound 3 for A on them and shows two lines of its own
(`battle/btl_ironman_manual.cpp`). `switch_off` clears the flag for the game in
play, so saves made from then on are never locked, those made before are. `game_cleared`
clears it for the game and for every record of the run that is not locked
(`finish_true_ironman`). `new_game` gives every New Game and New Game+ its own id, so
neither can lock the other's saves.

`save_locked(place, hash)` answers for one save: the place's own record when its bytes
match, else any record of the same bytes, unless one of them is not locked. Every way
that ends in `set_load_data` or reads a save's master work area asks it:

| Way to a save | Where it is refused |
| --- | --- |
| Load on the title and after a game over | `mc_selection` (`memcard.cpp`): A on a slot (`challenge_card_refused`: `card_locked`, the text box says why); the list marks the slot (`challenge_card_mark`), in the save screen too |
| Quick load key, F1's Load buttons, A on the page Save slots, `--test-quickload` | `quicksave::request_load`; F1 disables its button, the page says it before |
| Boss rush | `quicksave::read_master` |
| New Game+ | `new_game_plus.cpp` (`Source::locked`), which reads the card file itself |

`loaded` logs a warning if a locked save should come through another way. Saving over
a locked place writes a new record as always.

**No EXP** leaves the EXP the story gives at a join alone (levels X, Massimo
and Cinnamon 1, Zero 5 and 18 at his return, Spider 9, Marino 15, Axl 17; a
chosen fighter's first level). Worked out from the tables with these levels
and the weapons the shops sell (`b_main_damage_calc`: 10 x (power x skill % -
armor or shield) a hit, plus for an elemental weapon 10 x power / 3 x the
enemy's factor, which no armor lowers): no boss of the story is out of reach,
Marino does about 3,300 and more a normal attack to each, Mega Man X at
level 1 at least 350 with an elemental buster; Redips (armor 146, shield 133,
51,500 life energy) takes 910 from Zero. Spider and Cinnamon do
nothing to him with any main weapon at their first level except with a
critical hit (it adds 10 x power / 3 x the enemy's factor for the kind of
attack, which no armor lowers either: 240 for Spider with the Ace of Clubs),
hence the warning about Solo battles in [MANUAL.md](MANUAL.md#challenge-runs).
Not played to the end.

Selection: `challenge_select` (`HostConfig::challengeSelect`, on by
default, off in automated runs unless `--challenge`; also the fourth row of
Hints and markers). The title's New Game (`title_task` mode 3, A on row 0)
and a New Game+ request (`ngplus::title_start`, in modes 1 and 3, the question
of Exit game and this window itself) go to title mode 12
(`kTitleModeChallenges`, game.h), a mode the game never uses, instead of
`start_new_game`: `menu/challenge_select_manual.cpp` draws a
window as the load recap's (`disp_panel`: the window from x 96 to 544,
its bottom at line 412, above the title's copyright line, as high as its
rows need: ten rows 23 pixels apart (top 18); with the two New Game+ rows
twelve 21 pixels apart and only one small line under the title (top 14), at priority 6, its frame and the cursor's pulsing bar at 5, the text at
4: a lower number is drawn over a higher one), `title_draw` leaves the
menu sprites out in that mode. Under the title and the subtitle a grey
line says until when a rule can be switched on and off later (`kLater`); under Start the cursor's
help line (on Start, in orange, that the settings the run would start with
earn no badges: `settings_easier`), then the buttons. Each rule's name has 264 px from x 120, its
value 120 px right-aligned at x 520 (a `static_assert` keeps 16 px
between them, so the port text width check warns before the two could
touch; the widest, French "Aucun objet en combat" and "DÉSACTIVÉ", fit).
Up/Down move (sound 0, with the pad's repeat), A or Left/Right switch a
rule (sound 1, on the press only: holding does not flip it back and
forth). Ironman goes through OFF, Standard and True (`next_ironman`: A and Right on,
Left back). On Solo battles Left/Right go through OFF, the first of the party
and the seven characters instead (`next_fighter`), A switches between OFF
and the first of the party; its help line and the buttons line have texts of
their own (`draw_solo_help`, `kSoloButtons`). With a chosen character a small
tag left of the name says whose weapons are found ("own weapons", each time the
window opens, or "all weapons"); Y on the row changes it (`kFighterButtons`), and
a code brings its own choice. A row of its own would not fit into the window of a
New Game+ with a code. With Axl a row "Axl's forms" does come below Solo battles
(From the start, each time the window opens, or Boss by boss; A, Left or Right), and
the rows move closer together for it: eleven 21 pixels apart (top 17), thirteen in a
New Game+ 20 (top 6), with a run code 19 (top 5); `line_at` says what a row is. A on Start or START
calls `challenge::choose` and then `start_new_game` (which plays the
game's start sound and takes the choice in `challenge::new_game`), then
`ngplus::apply` for a New Game+, `challenge_party_start`, mode 5 as before;
B (sound 2) goes back to mode 3. `challenge_select_open(true)` (New Game+)
adds the row "Carry over" above the rules and its second page with the six
groups, and below it the row "Enemies" (`ngplus_enemies`: Left/Right or A,
see Stronger enemies); Start stores the choices (`ngplus_carry`,
`ngplus_custom`, `ngplus_enemies`, written to settings.ini) before `apply`
reads them, B on the first page leaves the old ones. The line above Start is `randomizer_line`: off, or
`randomizer::preset_of` the options and their code (`encode`; "new seed"
while the seed is empty). With a run code chosen (Randomizer, above) the
window starts with its choices and the cursor on Start; two small lines under
the title are the code ("Changed: this run gets a code of its own." once a
choice differs) and the difficulty and encounters it brings, orange if Start
changes the settings, or the reason it cannot be used and "{X}: Remove the
code". The twelve rows of a New Game+ are 20 pixels apart then (top 8). A line
wider than its 424 px is logged (`challenge: "..." is ... pixels wide`). With
the setting off and no run code mode 3 runs
`start_new_game` as the original. The debug stage select's start has no
window and no rules. While the window is open the title is not idle
(`quicksave::title_idle`): a quick load says "not while the Challenges
window is open" (`title_blocker`). A New Game+ or a boss rush from the F1
Extras tab takes the window's place (`quicksave::title_ready`; the New Game+
opens it again with its own lines, all rules OFF), and one asked for while
the title fades in starts when it has (F1 pauses the fade). In the title's
options and its load screen the button names what to close first
(`quicksave::title_start_blocker`).

**Leaving the game** (`platform/leave_game.h`): everything that ends the
program goes through `host_quit(from)`, which logs who asked (`quit: ...`)
and sets the flag that `host_frame` looks at after each frame and
`pause_loop` leaves on: the window's close request and SDL's quit (no
question), and Yes in one of three questions. `quit_now` then waits while
`game_state::card_busy()`: the game's own mark for a memory card step under
way (`g_resetState` & 3 == 1, which holds its reset button back as well),
at most 600 frames; the game runs on for those frames, whatever would pause
it. So a save written in several steps is whole or was never begun
(checked by closing the window at the first frame of a save: 0.5.0 left an
empty slot). Quick saves are written within one frame. After that comes
`shutdown()` as always (settings, statistics, shader cache, Discord,
adapters) and exit code 0. The questions:

- the title: the menu has a fourth entry (`HostConfig::titleExit`: on, off in
  automated runs unless `--exit-entry`; no setting). The other three are
  pictures, so it is text in the game's font, drawn wider
  (`leave_game_title_entry`), and all four stand 12 pixels higher
  (`kTitleExitUp`), clear of the copyright line. A goes to `title_task` mode
  13 (`kTitleModeLeave`), which the game never uses: the menu gives way to
  the window, there is no idle timer (after No it starts anew, then the
  opening film as always), and a quick load, a boss rush or a New Game+ may
  start from it as from the menu (`title_waits`, `quicksave::title_idle`);
- the Extras book's first page: bar 7 is "Exit game" with the cursor box;
  the question lies over the page, B, L/R and Y close it with or before the
  page (`goal_back`, `leave`);
- F1: "Exit game..." in the footer (`leave_game::draw_popup`). Where the
  footer's buttons do not fit in one line (a small window, a large menu
  size), it stands in a second one with Close (`footer_in_two_lines`), and
  the page gets that much lower. Yes closes the menu as Close does; the
  internal resolution or MSAA level chosen but not applied is carried out and
  saved at the end of `pause_loop`, as the next frame's `apply_pending_actions`
  may not come any more.

`menu/leave_game_manual.cpp` draws the first two: the cursor starts on No, B
is No. In a running game the second line says that everything since the last
save is lost, and a third one how long ago that was: `leave_game::saved()`
notes the time in `save_now` (quick save, autosave, slots) and in
`CARDWriteAsync` for a game's slot (an empty slot of a new file starts with
0, a saved one with 0x5A); `title_task` forgets it, as every game, also a
quick load's, starts there.

Records: `save/challenges/saves.txt` holds "<place> <FNV-1a 64 of the
master work area> <rules hex> <switched off hex> <marks hex>" per line (a
line without the fifth field, from an older version, reads as no marks; a
sixth field, hex, is the character id + 1 of a chosen fighter of Solo
battles, written only when one was chosen, also after the rule was switched
off; a run with Ironman, chosen or added, has the sixth always, 0 for none, then the
run's id, eight hex digits, and 0 or 1, Ironman lost; a ninth, 1, means that only
the fighter's weapons are found, with the two before it 0 in a run without
Ironman; a tenth, 1, that Axl learns his forms boss by boss, the ninth then 0 in a
run that finds everyone's weapons; an eleventh, 1, True Ironman, with all before it
written, and with the eighth at 1 the save is locked; at the end of the line, by its
name, " tank=<hex>", the Tank boxes opened without Sub Tanks, only when there are
any: 0.6.0 and older read the fields before it and drop it when they write the file)
for the places
`quick`, `auto`, `slot<N>` (the Extras page's save slots), `card<N>`, kept
as `save/equipsets/saves.txt` (the same hooks: `card_written` in
`CARDWriteAsync`, `quick_saved` in the quick save writer with the slot's
place (`quicksave::place`), `save_deleted` when the Save slots page
deletes a slot, `loaded` in `randomizer_loaded` from `set_load_data`,
`new_game` and `title` in `game.cpp`): a save of a challenge run replaces its place's
line, a save without rules removes it unless its bytes are a recorded
save's, a load looks its bytes up, the title clears. A boss rush has no
rules: `bossrush::title_start` calls `challenge::boss_rush_started` right
after its `set_load_data` (whose `loaded` found the slot's record:
`bossrush::active()` is not yet true there), and its way back to the title
(`restore_snapshot`, `bossrush::active()`) loads no game, so `loaded`
leaves the rules empty, as the randomizer and the achievements' cheat
lock do. A game whose every rule was switched off still has a line (all
switched off). Lines of v0.1.0 and v0.2.0 hold bits 0..5 only and mean the
same. The other way round v0.2.0 masks what it reads with 3F: a run of
bits 6 and 7 has no such rules there (a line of these alone is a run
without rules, which earns nothing), and the first save it records
rewrites the whole file without the two bits; its `badges.json` reader
ignores the two new ids and its next earned badge writes the file without
them (checked with a v0.2.0 build). v0.3.0 reads the first five fields and
ignores the sixth (checked with the published build): Solo battles is on
with the first of the party, the chosen character is an ordinary member, and
the lines it writes have no sixth field. v0.4.0 masks the rules with FF and
reads six fields (checked with the published build): a run loaded there goes
on with the rules it knows, and the first save it records rewrites every line
without bits 8 and 9, the id and the flag; back in this version such a run
has no Ironman and no No EXP. Its `badges.json` reader ignores the nine ids
it does not know, its next earned badge writes the file without them. v0.5.0
reads eight fields and v0.4.0 six (both checked with the published builds): a run
with the ninth goes on there with everyone's weapons, and the first save they
record rewrites every line without it; back in this version such a run finds
everyone's until the player changes it on the page. The tenth is lost the same way:
Axl has the original's forms there and afterwards (Axl's forms, under Party options).
The eleventh as well (checked with the published v0.5.0): a run with True Ironman goes
on there with Ironman, a locked save loads as one whose Ironman was lost, and the first
change of the file there takes the flag, and with it the lock, from every line: a save of
a run with rules, but also one without any over a recorded place (its line goes), a
deleted save or a lost Ironman. Without the file no save is locked, and none has rules.
At the defaults nothing is written. `--test-challenge HEX[:ID[:own][:forms][:true]]`
gives every game of a run those rules (the debug boots too), Solo battles the fighter ID,
the run only his weapons, Axl his forms boss by boss and Ironman its True kind (ID -1:
no fighter), without recording them: a defeat or the ending changes no line of the loaded
save's run either.

Badges (`challenge::game_cleared`, called by `s_result` in `gamemain.cpp`
right before its chapter-10 branch counts the clear in `g_word21BC`: the
ending movie, the staff roll, the epilogue and demo 104 are over): a badge
per rule of `challenge::rules()` (on now, so on since the first boss at the latest:
after it rules are only ever switched off), `three-rules` when three or more are on, and one for
the chosen fighter of Solo battles (`solo-x`, `solo-zero`, `solo-spider`,
`solo-massimo`, `solo-marino`, `solo-cinnamon`, `solo-axl`) beside
`solo-battles`: 18 in all (`kBadges`; the order is the rules' bits, then
`three-rules`, then the characters; the file goes by id).
`challenge::frame()` (from `host_frame`, after `difficulty::test_frame`)
marks a run with rules on: `kMarkCheat` while `cheats::active()` (a toggle
on, or a one-shot cheat used in the last frames: the input of the
achievements' cheat lock, read directly so a stale lock of an earlier game
with `achievements=0` cannot mark a new run), `kMarkEasier` for settings that
are too easy (`challenge::easier`): enemy life energy or damage below 100,
EXP or zenny above `difficulty::reward_limit` (the higher of these two: 400 %
EXP goes with enemies of 400 % life energy), or `encounter_rate` below 100
(fewer random battles make every rule cheaper to keep). `encounter_rate` is
not looked at while No random battles is on: the player asked for none at
all, which costs the EXP, and the rule has its own badge; nor is EXP while
No EXP is on.

Each value counts where the game uses it, so the order in which a player moves
the sliders does not matter, and a value passed on the way to another costs
nothing:

| Setting | Counts | Hook |
| --- | --- | --- |
| Enemy life energy | when an enemy of a battle is set up, reinforcements too | `enemy_set_up`, from `difficulty_enemy_setup` |
| Enemy damage | in every frame of the battle played since (not while the battle is paused or F1 is open) | `frame` |
| EXP, zenny | when the battle's results are computed, if it gives any | `battle_won`, from `difficulty_results` |
| `encounter_rate` | in every frame played, not while the field menu is open (`g_pauseCount` above 0) | `frame` |

`Fight g_fight` keeps the lowest life energy and damage of the battle under
way. Below 100 they mark the run at once; EXP and zenny are measured against
their `reward_limit` at the win. Values raised in the middle of a battle
therefore do not make up for how it was fought until then. The record ends with
the win, a flight (the first frame without a battle), a new game or a load; a
defeat (`battle_lost`) ends it as well, so a Retry sets the enemies up anew and
counts with the values of then. The log names the reason and the numbers, and
"the badges stay" for a win with more than 100 % EXP or zenny. Up to v0.5.0
EXP or zenny above 100 marked the run, and every setting did so at once while
it was set; `rate_pending` and `exp_pending` held the mark back after a rule
was switched off. Their marks stay in the records, whose form is unchanged;
v0.5.0 marks a run by its own rule when it loads a save with such settings.

`challenge::outlook()` applies the rule to the settings of the moment, for the
texts that warn before a mark: the ninth bar of the page Challenges ("Set EXP
to 150 % at most, or no badges."), the help line of the row Difficulty of More
options, and in F1 the last sentence of the four sliders' tooltips (there
`easier` itself, also outside a run). `challenge::battle_limit()` gives the F1
note about the battle under way. The Challenges window warns on Start, from
the run code's values or else the settings. The achievements'
`fights_not_easier` and the boss rush's best times go by enemy life energy and
damage alone, as before. Checked 2026-12 (hidden runs of random battles
that read the records and the log): the table of the manual, Easy and Hard, EXP
set before the life energy, life energy lowered later, values changed in the
battle, No EXP and No random battles on and switched off, a defeat with Retry,
a flight, a run code with 400 % life energy and EXP, an old mark.

A New Game+ whose source save is in the achievements' `cheat_saves.txt`
(`achievements::save_loaded`, called by `ngplus::apply`, returns the mark;
`begin_new_game` then calls `challenge::mark(kMarkCheat, ...)`) starts
marked: its levels, items and zenny come from that game. A marked run earns
no badge; the mark lives with the run (cleared by `new_game` / `title`, set
from the record by `loaded`, written into each record as its fifth field),
so a save made after a cheat carries it, and a save made before it does not.
`save/challenges/badges.json` (`mini_json`, through a temporary file)
holds `{"version": 1, "badges": {"<id>": "YYYY-MM-DD HH:MM"}}` with the ids
of `text()` plus `three-rules` and the characters'; it is read on first use (the page, a clear),
a file that does not parse is renamed `badges.json.bad` (a warning) and the
badges start over, an entry that is no date of that form counts as not
earned (a warning), unknown keys are ignored. It is written only when a
clear earns a badge not earned before.

Adding rules (`challenge::switch_on`, only from the page Challenges):
`open_for_rules()` is chapter 1 (`g_scenario`) without flag 7, which `script01` sets
right before the boss (event battle 2, whoever the randomizer put there); a New Game+
starts there too. `not_added(rule)` says why a rule that is off stays off:

| Answer | From |
| --- | --- |
| given up, lost | the run's mask of rules switched off, `ironman_lost` |
| too late | not `open_for_rules()` |
| run from a battle (No running) | `0x804A38D4`, the escapes `b_pl_esc` counts |
| bought something (No shop purchases) | `0x804A2A88`, `2A90`, `2A98`, `2AA0`, the four purchase counts of `shop.cpp` |
| a random battle (No random battles) | `0x804A3760`, the battles `battle_core_init` counts, above 1, or above 0 before flag 39: the only event battle ahead of the boss (Retry puts the count back) |
| EXP (No EXP) | `0x804A380C`, the EXP `make_result` adds up |

They are in the master work area and 0 in every new game, New Game+ included. Nothing
there counts items used in battle, Sub Tanks, Hyper Mode or battles with a Force Metal
on, so these rules are not refused. `switch_on` sets the rule's bit and does at once what
the rule needs: No Force Metals takes the worn ones off (`challenge_party_start`), Ironman
gets the run's id (`new_run_id`; older saves have none and are never touched by a
defeat), No Sub Tanks and the rules that decide what is of use deal the Tank boxes. In a
game with an earlier cheat (`achievements::game_cheated`) it marks the run
(`kMarkCheat`). Fights at an easier difficulty before that are not known: without a rule
nothing marks a game. Only the window can choose what shapes a run from its start: a
fighter with his finds and Axl's forms, and True Ironman.

The records have no new field. A save made before the switch has no line or one without
the rule, so it loads without it and the page offers it again; v0.6.0 and older read an
added rule as any other (checked with the published v0.6.0: loaded, saved there, back
here).

The Extras page Challenges (`menu/pause_ext_challenge_manual.cpp`, always
listed) has two views; a visit starts in the run view while
`challenge::active()` (rules or rules switched off) or `open_for_rules()`, in the
badges view otherwise, and X switches between them where there is a run view. The run view shows each
rule ON / OFF / Switched off, for Solo battles who fights instead of ON
(`challenge_fighter_text`; with a chosen character the small line at the
bottom says that nobody else is in the party, and while the page asks, that
the others come back and, while a `pl_del` of the story is still
ahead of Zero, Spider or Massimo (`story_takes_out`: chapter, flags 384 and
784), that the character may leave it later); A on a rule that is on asks, A again calls
`challenge::switch_off` (the bit moves to the switched-off mask, which the
next save records); A on one that is off and can be added asks as well (`kAskAdd`), the
ninth bar then counting it in (`outlook(added)`); on any other that is off it is the
buzzer, and the bottom band says why (`kNotAdded`). Bars 0..7 are the rules, which scroll with the
cursor; with a chosen fighter in play the row "Weapons found" comes below Solo
battles, whose A, Left and Right change `challenge::set_own_finds` at once, and with
Axl below it "Axl's forms", "Boss by boss" with how many he has, which A gives up after a
question (`challenge::all_forms`; the buzzer when no form is locked any more, for it
would give him nothing), or "From the start" (the buzzer); an
Ironman rule ended by a defeat says Lost, and True Ironman says True instead of ON, with
what a defeat costs in the small line and, while the page asks, what giving it up means.
The ninth bar says what the run can still earn
(or, orange, the mark that keeps it from badges, or what has to be set first
(`outlook`): the enemies to 100 % or more, EXP or zenny to the limit at most,
Encounters to 100 %; grey, without a rule: no badges so far while one can still be
added (`any_to_add`), no badges at all otherwise). The badges view lists
the rules' badges and `three-rules`
(light yellow name and the date in the game language's form, green, or a
grey name and "Not earned") and, in its last row, the seven characters in the
16 px font, each green once its badge is earned; Up/Down scroll its twelve
rows. A rail at the right edge (x 616, `disp_panel`) shows the part of the
list on screen. The bottom band explains them or, outside a run,
how to start one (at New Game or on this page before the first boss; with
`challenge_select` off only the latter),
or in a marked run why it earns none. Both views have nine bars 34 pixels
apart, the most that fit (as on More options), and small (16 px) at the
bottom left, beside the page indicator, the rule for every badge and, in the
run's view, the run's code above it (`run_code::active`; at 24 px if it ends
before the page indicator, as one without randomizer and own percents does,
since 5 and S, 8 and B are hard to tell apart at 16 px). The top
band "{X}: This run" or, outside a run, the count earned. Checked 2026-12 (hidden runs, pictures in
`build/w9_shots/challenge`): the window in English, French and German, B
back to the title and Start (`a new game with the rules ...`); `--boot 4`
battles with all rules: the menu with four grey entries and the note (also
German and French), A on Run, the Z shortcut set by an AR
byte write of `g_option21C5` to Item, Run (the game's message 16) and
Hyper Mode, each back at the command input and the battle going on; the
user's chapter 2 quick save with a hand-made record: the Sub Tank page,
the Force Metal page ("Equip X Heart?" refused, the slot stays empty), an
item shop's Buy (`--test-randomizer-shop`), the Extras page switching a
rule off, a quick save (`quick ... 3E 01`) and a second process loading it
with the rule still switched off; `--test-ngplus-join 1000:3` (Massimo's
two starting Force Metals back in the stock).
Save slots checked 2026-12 (hidden runs, E, F and G, pictures in
`build/w9_shots/integration`): the user's chapter 2 quick save recorded as
`quick ... 3F 00 00`, quick loaded; the Extras page Challenges switches No
Hyper Mode off, the Save slots page saves into slot 1 (`challenge: slot 1
recorded as slot1 (...): ... switched off no-hyper-mode`), its A loads the
slot through the title (`the loaded save (...) is a challenge run: ...
switched off no-hyper-mode`; the page shows it Switched off again), and X
deletes the slot (`slot1 was deleted: its record removed`).
Badges checked 2026-12 (hidden runs, pictures in `build/w9_shots/challenge_badges`):
`--boot 1` with `work/dref/trans/ch10_clear.txt` (main repository) and the
chapter 9 opening of `in_end_probe.txt`, A every 20 frames: with
`--test-challenge 3F` the clear (frame ~2400) earns all seven and writes
`badges.json`; with `--cheat invincible` or `--difficulty easy` the log
says "a cheat" / "easier fights" (since the review fixes "easier settings"): no badges, no file; a broken file becomes
`badges.json.bad` and a fresh one, a date that is no date counts as not
earned, earned badges stay (merge). A four-field record of the user's chapter 2
quick save (four fields) loads with no marks; with `--cheat invincible` its
quick save records `quick ... 07 00 01`, and a second process loading it
without a cheat has the mark. The page in English, French and German, both
views, with and without a run, a cheat and Easy (texts measured: no width
warning), and Discord against `fake_discord.py`: "Chapter 2 · Lv. 5 · X ·
Challenge (4 rules)".
Review fixes checked 2026-12 (hidden runs, pictures in
`build/w9_shots/review_fixes`): `--test-bossrush 850:count=1` with the
user's chapter 2 quick save recorded as `quick ... 3F 00 00`: the record is
found, `boss rush: no rules`, the battle menu with every entry white; with
`--test-challenge 0C` in that boss battle Hyper Mode shows the challenge
note and Run the game's "Cannot run from this battle" (German); a card
slot made a cleared game (count 1, flag 1926, CRC) and listed in
`cheat_saves.txt`, `--challenge --test-ngplus 800:1`: the window (French),
Right held 60 frames switches once, `--test-quickload 850` says "not while
the Challenges window is open", Start gives `a cheat in this run (the New
Game+ source save ...)`; the window in English, German and French with
every rule ON; the Extras page with `--exp 200` (German), `--encounter-rate
50` (English), `--zenny 150` (French): marked, each reason logged, no width
warning; outside a run (German) and with every rule switched off.
Rules 6 and 7 checked 2026-12 (hidden runs; the user's quick saves with
hand-made records): the window with and without "Carry over", both rows of
More options and both views of the page in English, French and German; the
autosave's chapter 1 party (Zero, X) with `--encounter-rate 200` and
`--auto-battle attack`: Zero alone wins (both are back in the field) and
loses (RETRY, again alone), after the rule is switched off the next battle
has both; walking 8000 frames there: 14 encounters by default, none with the
rule, also at 200 %, and 9 again once it is switched off after 2300 frames;
with `--test-challenge C0` the event battles 10, 16, 20, 21, 69, 78, 81, 96
and 105 start, battle 81 with X alone of a party of four, battles 2, 10 and
73 with the game's lineup, and so does the fight of the factory's alarm
(stage 5 area 1, taken from the area's encounter table); a clear with rule 7 alone earns its badge, with
rule 0 both, with 0 and 6 `three-rules` as well, also
at `--encounter-rate 50`, which without the rule earns none; switched off
during the run the other rule's badge at 100 %, none at 50 %, and again when
the row is raised to 100 % before the menu closes; v0.2.0's records and
badges, a boss rush from such a save (no rules, both fight), loading saves
with and without rules in turn.

Checked 2026-12 (hidden runs, new games and saves made for the test):
Ironman in a new game with No Sub Tanks: three saves of the run, the party
falls in a random battle, the log names the records that lose the rule, Retry shows
the two lines (English, French, German) and starts the battle again without the rule (since
v0.7.0; before, it was grey and refused A), a second defeat has the game's own help; the
older save loads without Ironman and with No Sub Tanks; a save made after the
loss keeps the flag; the published v0.4.0 loads the lost run with its other
rule and its next save writes five-field records. Event battle 88 lost: the
story goes on, nothing is lost. No EXP: "the battle's EXP 4 -> 0", the results
screen's own line in the three languages, level and EXP stay; switched off on
the page together with a chosen Solo fighter, whose shop had the original
stock right after. The windows of New Game and New Game+ and every row of the
page in the three languages (no text needs more room than it has). Shops:
the rows of all seven characters read from the running game; Spider in
chapters 6 to 10 (list, price, power and description on the trade-in page in
the three languages; the Joker bought for 11,000, and traded in for his King
of Clubs at 10,300; the same after a save and a load), first of the party and no rule:
the original stock; a randomized save: the additions behind the shuffled
stock with prices in proportion, the original places back once the rule is
off, `--randomizer-tables` of two codes byte for byte as with v0.4.0. The
clear of the game in a second playthrough with Solo battles (Axl), Ironman and
No EXP: the four badges and, as the other six characters were there,
`solo_seven` and `ngplus_2`; in a fifth one `ngplus_5`; with a cheat nothing.
Event battle 105 won in a New Game+: `ngplus_strong` only with stronger
enemies on and not at Easy; switched on in the middle of that battle it does
not unlock, switched off there it still does. No EXP switched off at EXP
200 %: the page asks for 100 % in the three languages, the run is marked when
the menu closes, and not with Difficulty set to Normal before. A save with a
level 150 unlocks `level_150`. Not played: a whole run with any of these.

True Ironman, checked 2026-12 (hidden runs): new games through the window, saves on
the card, as quick save, autosave (a copied file) and in two slots; a lost random
battle locks those of the run, two frames later the records are on disk; each way of
the table above refuses them, in the three languages where the text is the game's;
another run and a save without a record load, saving over a locked slot (card and
page) frees it; the rule given up before the defeat, event battle 88 and a defeat in
another game lock nothing; the ending earns the `ironman` badge and takes the flag
off the run; a New Game+ from that save, lost, leaves the finished save alone; the
same with Zero alone, the randomizer and the run's code. Standard Ironman writes the
records it wrote before.

## Game tab: Mettaur dispatch timers

`platform/dispatch.cpp` draws the settings menu's Game tab (`kTabs` in
`settings_menu.cpp`, between Extras and Cheats; its own tab rather than an
Extras section because Extras is a long page of trackers and modes, while
this is the live state of the running game the player checks at a glance)
and raises the notice when a dispatch's time is over. The dispatch center
(the `haken` task, `src/game/menu/haken.cpp`) keeps its state in the master
work area (`0x804A2060`, native byte order, carried whole by every memory
card save, quick save and autosave):

| Address | Type | Meaning |
| --- | --- | --- |
| `0x804A2068` | s32 | play time in frames: `gamemain` adds 1 each frame (also in battles, menus, cut scenes), 60 a second; the pause menu shows it as HH:MM. The port's pauses (settings menu, pause key, photo mode, focus loss) stop the game thread and so the clock; fast-forward and `battle_speed` run more frames a second |
| `0x804A2490 + d` | u8 | destination d (0..7): 0 locked (`haken_status_init`), 2 available (`set_hakensaki` at a chapter clear: chapter 4 d 0..2, 5 d 3, 6 d 4, 7 d 5, 8 d 6, 9 d 7), 3 away (set when the team leaves), 4 back with results not seen (`make_haken`), 1 explored (`haken_result_add_metto` when nothing is left to find) |
| `0x804A2638 + 112 * d` | run record | valid while the state is 3 or 4: +0 u32 play time at the start, +4 s16 duration in minutes (clamped >= 0 by `haken_data_set`), +71 + 2k s8 unit id of slot k (-1 none); the rest is the outcome |
| `0x804A24E8 + 14 * id` | unit record | +0 s16 unit status (0 not owned, 1 available, 2 away, 3 Hall of Fame) |

The game's check, in `make_haken` only (the dispatch menu opening, the
`script02_000` event at the Hunter Base): state 3 with
`(u32)(play time - start) / 60 / 60 >= minutes` becomes 4. So the frames
left are `minutes * 3600 - (u32)(play time - start)` (0 from the frame the
game would accept the return on), shown as h:mm:ss rounded up to whole
seconds; a dispatch whose time is over stays in state 3 ("Back: open the
dispatch menu at the Hunter Base") until that menu opens. The outcome
(failed units, items, zenny, level gains) is rolled in `haken_data_set` /
`metto_lv_set` when the team leaves and sits in the same record: the tab
reads only the start, the minutes and the unit ids. The minutes themselves
include part of the roll, though: `haken_data_set` first rolls each unit's
flag (+70 + 2k; 1 = failed: `disp_kekka` draws that unit grey with sprite
498, `haken_result_add_metto` gives it no gains), then takes the
destination's base time (`0x802FD5F0`), adds `0x802FE220[3 * t + k]` for
each failed unit in slot k (t = the unit table's +4, 1 for all 24 units:
5 / 3 / 1 minutes for slot 1 / 2 / 3) and subtracts the units' own values
(unit record +12) and the work's +260, clamped >= 0. So a longer time than
usual for the same team and destination hints at failed units; items, zenny
and level gains stay hidden. Only hiding the exact time would avoid that,
and the time is what the tab is for. Names: destinations are
`namstage` 1..8, units `namspitm` 240 + id (the unit table at `0x802FDFB0`
+0), through `discord_presence::game_name` in English or the game's
language (`dispatch_names`).

Reads use the game's widths (`mem<u8>`, `mem<u32>`, `mem<s16>`, `mem<s8>`),
only while `gamemain` is in the task list (`game_state::in_game`) and no
boss rush runs (its master work comes from a save and is put back), and
check the values: a state above 4, minutes outside 0..600 or a unit id
outside -1..23 show as an unknown state. The tab reads while the menu is
drawn in `pause_loop` (the game thread waits at the frame boundary, so
memory is stable). `dispatch::frame` (from `host_frame`, after the lexicon)
reads the eight destinations each frame only while the overlay exists
(interactive runs; automated runs read nothing) and raises
`overlay::notice` (shown for 6 s whatever `notifications` says) when a
destination it saw away at the last frame with the same start value has no
time left (`dispatch_notify`); loading a save in which a time is already
over raises none, as the destination was not seen away before (a load
passes through the title, where nothing is read). No game function is called,
and only `dispatch::recall()` writes: minutes (+4) = 0, as the game's own
debug page sets them, for every destination on its way with time left, so
`read` gives no time left (Over, "Back: open the dispatch menu ...") and
`make_haken` turns it to 4 at the next visit; `dispatch::frame` raises no
notice for these. It is a convenience of the player, not a cheat: the
outcome was rolled when the units left, and nothing is marked. Three places
call it: the Game tab's button "Units return now" (enabled while units are
away and `quicksave::save_blocker()` is empty), X on the Extras book's page
Dispatched units (the dispatch menu is closed while the field menu is open),
and the test action `--test-cheat-action F:dispatch`.

`--test-dispatch F` is the test fixture (the one place that writes): at the
first frame from F on where a game runs it takes a picture of the game's
own state, then (at the next frame) sets destinations 0..5 to away
with 900 frames left, away with 27:50 left, back (4), available, explored
and away with no time left, with units and their unit records at 2, from
the play time of that frame; then the window pictures (`dispatch_*.png`)
and the log lines named in [DEVELOPING.md](DEVELOPING.md#command-line).

The reading is shared: `dispatch.h` exports `State`, `Entry`, `read(d,
now)`, `readable()`, `play_time()` and `clock_text()`, which the Game tab
and the field menu's Extras page (`Field menu extras` below) both use, so
the two always agree.

## Field menu extras

`pause_menu_extras` (Gameplay tab, on by default; automated runs keep the
original menu unless `--pause-extras` is given, `host.cpp` right after
`use_menu_defaults`) adds the entry Extras to the field menu, with pages of
the port in the game's own windows and font (`menu/pause_ext_manual.cpp`).

The field menu is the `cockpit` task (`menu/subwindow.cpp`, work at task
+24): +52 is the page (0..11 the game's pages, 12 the main list), +49/+50
the list's cursor row and scroll, +28 the left window's x, +55 its slide
(1 in, -1 out), +1 the close state (100 fades out), +40 the sound that
`cockpit` plays at the end of the frame (0 cursor, 1 decide, 2 cancel). The
main list shows the entries 0..10 (four of them only after a story flag:
22, 1352, 1353, 1921); an entry's id is the page it opens. Extras is id 13,
a page the game never uses, appended at the end. Six `HOOKS` in
`work/tools/fixups.py` (applied only where `pause_ext_manual.cpp` exists)
take it in: `subwin_main_menu` and `sw_set_menu` append it to their lists
(`subwin_main_menu`'s list has one spare slot, `sw_set_menu`'s three) and
widen the scroll range by one, the list draws its label through
`pause_ext_label`, `sw_disp_caption` reads the entry under the cursor
through `pause_ext_entry_at` (its list has no spare slot: the helper
returns 13 for the row after the game's entries) and lets
`pause_ext_caption` draw the caption, and `cockpit` runs `pause_ext_page`
for page 13. Each hook asks `pause_ext_on()`, the setting copied when the
menu opens (`pause_ext_latch` in `field.cpp` right before `make_cockpit`):
with it off every hook takes the game's own path, so the menu, its memory
and its pictures are the original ones (a hidden walk through every page
with the setting off gives the same frames as before), and changing the
setting in F1 while the menu is open never removes the row under the cursor.

Choosing Extras takes the game's generic way into a page (the left window
slides out, `sw_leftwin_move` row 12 calls `sw_set_menu`, page 13; the
cursor rectangle row 13 of `0x80311EE8` is all zero). The page then works
like the Help page: it slides in with Help's row of the slide table
(`sw_leftwin_move(w, 8, 12, 0)`; row 13 of `0x80311F74` is no page row, so
never `sw_leftwin_move(w, 13, ...)`), its content follows the window's x
while it slides, B returns to the list as `subwin_help_menu` does (page 12,
x -290, slide in, cursor rectangle of row 12, sound 2; +49/+50 stay, so the
cursor is on Extras again), Y closes the menu (+1 = 100, sound 2; a page
with `ownsY`, the equipment sets, takes Y itself), L and R
switch between the port's pages (cursor sound), and nothing reacts while
the window slides or the menu closes. It draws the top and bottom bands,
the page's title at (24, 20) and the game's own "{B}: Back" (`subgamen`
360) as the Help page does. Its state (the page shown) lives in
`pause_ext_manual.cpp`; of the cockpit work it writes only the fields the
game's pages write. The menu is not tagged for the widescreen HUD, so the
page stays in the 4:3 centre like the other pages at 16:9, 21:9 and 32:9.

Text: `game_text::encode` (`platform/game_text.cpp`) turns the port's UTF-8
text into the game's 16-bit text codes, the inverse of the decoding of the
game's dictionaries: digits, A-Z, a-z, U+00C0..U+00FF and oe in the slots
of the PAL fonts `mj01e` (24 px) / `mj02e` (16 px), their punctuation and
symbols, a space as the game's half-width space 0x8B00; `{A}` `{B}` `{X}`
`{Y}` `{L}` `{R}` `{Z}` `{C}` `{STICK}` `{START}` are the controller icons
0x20B..0x214 (`icon24`, which `gx_glyphs` paints for the controller in
use), `{c0}`..`{c7}` the game's text colours and `{/c}` back to the line's
own. A character the fonts lack (`# @ $ [ ] { } |`, the euro sign,
guillemets, capital OE) becomes '?' and is named in the log. `PortText`
(`game/port_text.h`) holds one text per game language (English, French,
German: the order of `g_language`; "not chosen yet" counts as English),
encoded on first use and kept for the run, with the room it has where it is
drawn (`maxWidth`: a wider text is named in the log once, so a long German
word can be shortened). `disp_port_text` draws a line with one draw command,
`disp_codes2` (`mdlware_text.cpp`, built like `disp_dic2`: characters,
spaces, colour codes; at 24 or 16 px with the game's advance widths), left,
centred or right aligned through `codes_width`. One command per line
matters: `alloc_cmd` hands out 576 commands a frame and then reuses the
last one, so text drawn glyph by glyph (`print_mes2`) would run out on a
full page. The command keeps a pointer to the codes, which never move
(static storage), and no message, dictionary or string buffer of the game
is used. A text that changes while it is shown (a time left) is a
`PortLine`: `set()` encodes it again only when the text differs, into
codes held in the object (static storage as well), and `disp_port_line`
draws it like a `PortText`.

The pages are a book (`kPages`: title, draw, input, closed, leave, ownsY,
back, listed): L/R turn them (wrapping, the cursor sound, `leave` of the
page left runs first, a page whose `listed` says no is skipped: the
randomizer outside a randomized game; when the book opens on a page no
longer listed it moves on to the next one), B asks the page's `back` first
(true: the page went a step back itself, the enemy lexicon's details or the
Checklist's area to its list, the randomizer's spoilers to its summary,
with the cancel sound; otherwise the book goes back to the main list), the
bottom band shows "{L}/{R}: Page 2/11" (the place among the pages listed
now) right-aligned at (612, 418) (a `PortLine`), and a page's own line (a
note, the Options help) is at (24, 380); a game caption of two lines (the
recipes) starts at y 372, so its second line (y 396) ends above the page
line (measured: the widest second line of the 92 German captions and of
the French hints and captions of a chapter 2 save ends at x 578 and leaves
the page line free). The page shown (and the Options cursor) stay in
`pause_ext_manual.cpp` for the whole run, so the book opens where it was
left. `closed` returns the note of a page that is not available yet:
the page stays in the book and shows only its title and that note
(centred at y 196) and takes no input. Order: the story's next step first,
then the saves, then the settings and the challenge run's rules (switched
off there, so next to the settings), then what the player tracks and looks
up: Next objective, Save slots, More options, Auto battle, Hints and
markers, Challenges (see Challenge runs; listed always since its badges
view), Checklist, Equipment sets, Statistics, Chapters and records,
Mettaur dispatch, Force Metal recipes, Enemy lexicon, Achievements, and
while the game in play is randomized the Randomizer (14 pages, 15 in a
randomized game; checked 2026-12 with L/R through all of them, the wrap
from the last listed page to the first and back, in E, F and G with the
user's chapter 2 quick save, and the 15 of a randomized game in E with a
randomizer record for that save). A page of its own file
(`menu/pause_ext_<name>_manual.cpp` with a small header, or declared in
`menu/menu_manual.h`) is one line of `kPages`.

**Next objective** (`goal_draw`) shows `objective_now()` of
`menu/objective_manual.cpp`: bar 0 the chapter and its title (yellow; the
s_title pictures' words, as the Discord presence has them), bar 1 the
place as the area banner names it (cyan; `disp_stage_name`'s rule: the
stage/area table at `0x802EF474` into namstage and nammap, read from the
disc files by `game_text::entry`), a gap, then the objective wrapped to
the bars' 560 pixels (`objective_wrap`: word by word, measured with
`codes_width` at 24 px) on up to four bars. A title or place wider than
its bar is drawn in the 16 px font (the French title of chapter 5, the
German silo deck of the Melda Ore Plant). The bottom line says the load
recap shows the same. Bar 7 is the way out of the game (Leaving the game,
above).

**Save slots** (`menu/pause_ext_slots_manual.cpp`, the files in
`platform/quicksave.cpp`, Saves above) lists the quick save, the autosave
and slots 1..10, seven rows at a time (y 65 + 41 n, 36 high), each a window
built from the option bar (pattern 622, 592x32) clipped in pieces: its two
ends for the sides, its top and bottom 16 rows for the edges, its rows
8..24 for the middle; the clip rectangles live in a static ring until the
frame is drawn. The picture is a GX texture of the page's own (`GXInitTexObj`
RGBA8 over a static tile buffer, rebuilt when the cursor or the slots
change), drawn by a draw command at the menu's priority with the render
states `draw_sprite` sets; `g_currentTexture` is reset after it so the next
sprite loads its own texture again. 192x144 is drawn 192x134 in the 640x448
menu, which is shown at 4:3. Questions (overwrite, load, delete) take A for
yes and B (`back`) for no; the page owns Y. A load leaves the page
(`save_slots_leave`, as the book's Y does) before it closes the menu. The
autosave row's help line follows whether the autosave runs
(`quicksave::autosave_enabled()`: `autosave=area`, or `--test-autosave`):
"Saved when you enter an area." only then, else "The autosave is off
(F1)." (an older autosave still loads). Checked 2026-12 with copies of
the user's saves: three slots saved in two stages (Central Tower shaft,
Lagrano Ruins) and loaded back from the page, the state equal to
`--test-quickload F:slotN` from the same frame (log digests, the master
work area, the status block and the picture after the load; the RAM differs
only where opening the field menu at all leaves it different), the files
kept across processes, damaged slot files, a cut picture and a foreign file
in E, F and G, the refusal from the debug stage select, and 16:9.

**Equipment sets** (`menu/pause_ext_equip_manual.cpp`, the storage in
`platform/equip_sets.cpp`) keeps three sets per character of what the
game's Weapon page (`subwin_weapon_menu`) and Force Metal page
(`subwin_fm_menu`) equip. The model, per status block (`0x804A2CA8 + 212
* id`, the party's ids after the count at `0x804A3294`): +4 the id the
equip checks take, +12 / +20 life energy and its maximum, +184 the main
weapon (`nambuki`, never empty), +186 / +188 the X and Y sub weapons
(`namsubw`, -1 none; one id may sit in both), +190 the Force Metal slots
(s16; the Force Metal page offers that many of its four rows, the rest
shows the lock), +192.. one s16 per slot (`namforce`, -1 none; at most 4:
`b_get_status` takes four), +200 the immunity (s32, the page's "Immunity
11 > 9"; `b_get_h_lv` overloads in battle above it, the menu never stops
it). The stock lists are {u16 id, u8 in stock, u8 equipped}: weapons
`0x804A34B8` (120), sub weapons `0x804A3698` (50), Force Metals
`0x804A3328` (100); an item another character wears is counted as
equipped, not in stock. A character who leaves the party gives its
equipment back to the stock and keeps the ids in its block; `pl_add`
takes them from the stock again, so only party members are offered.

Bar 0 has the character between the Options page's arrows (Left/Right
through the party, wrapping) and the name of the cursor's row in yellow
on the right; the left halves of bars 1..4 are the rows (Up/Down,
wrapping, the choice box as cursor): Current, Set 1..3 (grey "Empty", or
green "Equipped" while the set is exactly what is on); the right half of
bars 1..7 is the row's equipment by the game's dictionaries (`disp_dic`
4, 11, 5, drawn only while `g_dic` holds that dictionary): {A} the
weapon, {X} / {Y} the sub weapons, then the Force Metal slots ("-" for
an empty one). For a set, an item the game would not put on now is grey
(`plan`: the same rules as `apply`, without writing). Bar 7's left half
has the game's own "Immunity" (`subgamen` 22) and "limit > erosion"
(`b_get_pl_fm_sin` of the Force Metals the row would leave on; orange
above the limit), shown while the field menu lists its Force Metal page
(flag 22, as `subwin_main_menu`); before that the Force Metal rows are
not shown and a set's Force Metals are not applied. The bottom line
(24, 380) has the buttons ("{Y}: Store {A}: Equip {X}: Clear", on
Current a hint) or for 300 frames what just happened.

Y stores the current equipment (`ownsY`: the book leaves Y to the page;
replacing a different set asks "Replace set 2? {A}: Yes {X}: No", any
other button of the page answers no, B or L/R leave the question with the
page); X asks the same before it clears; A puts the set on (`apply`)
with the game's helpers and the cockpit work, as the game's pages call
them: +58 the party member, +376 the slot, +377 + +379 the list row; the
fields and the sound +40 are put back afterwards. `plan` first works out
with the game's rules which of the set's items can go on (the
character's equip check, one in stock, counting what the emptied slots
give back) and which slots are emptied: a sub weapon or Force Metal slot
the set wants empty, and one whose new item can go on; a slot whose item
cannot go on keeps what it has on, so it is never emptied for nothing.
A swap works (X and Y exchanged: both are emptied, then both go on);
when an item freed that way was needed by a slot that then keeps its
own, the emptying is dropped again until nothing changes. Then those
slots are emptied (`sw_equip_remove(w, 1)` / `(w, 2)`, which puts the
item back into stock) and each item of the plan goes on with `sw_equip`:
the weapon (kind 0) by its row in the list `sw_equip` builds
(`b_wep_equip_check` for the character, in stock or equipped), a sub
weapon (kind 1, slot 1..2) or Force Metal (kind 2, slot 0..3) by its
stock list entry with one in stock. `sw_equip` checks what the game
checks and moves the counts; an item that cannot go on (sold, used up at
the generator, worn by another character, the second of an item held
once, a slot beyond +190) is counted as missing and its slot keeps its
current item (as the weapon does; should `sw_equip` refuse an item the
plan allowed, the slot gets its old item back from the stock). After the Force
Metals changed, +12 and +20 are set from `b_get_status` and +12 is
clamped, exactly as `subwin_fm_menu` does after each change. Sounds:
cursor 0, store / clear / questions 1 (decide), no 2 (cancel), an empty
set, A or Y on Current and nothing put on 3 (the buzzer), a set put on 4
(the equip sound). Messages: "Set 2 equipped.", "Set 2 equipped, 2 items
missing.", "Set 2 is already equipped.", "Set 2: 1 item missing.", in
French ("Favori 2 équipé ...") and German ("Set 2 angelegt ...").

The sets belong to the save, never to the memory card data:
`save/equipsets/saves.txt` holds "<place> <FNV-1a 64 of the master work
area> <sets>" per line, a set as `<id>.<slot>=<weapon>,<sub>,<sub>,<fm>,
<fm>,<fm>,<fm>`, for the places `quick`, `auto` and `card<N>`, kept as
the randomizer keeps `save/randomizer/saves.txt` (the same hooks next to
its own: `card_written` in `CARDWriteAsync`, `quick_saved` in the quick
save writer, `loaded` in `randomizer_loaded` from `set_load_data`,
`new_game` and `title` in `game.cpp`): a save replaces its place's line,
a save without sets removes it unless its bytes are a recorded save's (a
copy), loading looks the bytes up (a record gives its sets, none gives
none), the title and a new game start without sets. Sets changed after
the last save are lost with the game state when the game is not saved,
like the equipment itself. At the defaults nothing is stored, so no file
appears. Checked with the user's chapter 2 quick save (Zero added with
`--test-ngplus-join 950:1`, sets recorded by a quick save and extended
by hand in `saves.txt`): every step put on what the plan showed, the
game's Weapon and Force Metal pages show the same equipment ("Immun 11 >
3" on both), and the RAM dumps after each step keep each item's stock +
equipped total, with the equipped count equal to the party's slots
holding it; a quick save and a new process bring the sets back
(`equipment sets: the loaded save has sets` in `mmxcm.log`).

**More options**, **Auto battle** and **Hints and markers** draw the game's
Options page (`subwin_config_menu`) with the port's settings, one
`OptionPage` each (`draw_options` / `input_options`): one `opt_w00` bar per
row (`kOptions`: battle speed, text speed, enemy info, info for, Trigger
time, walking speed, fighters, Spider, the New Game+ rows enemies and level
limit, listed only where they mean something (`list_game_options`), encounters,
difficulty; `kAutoOptions`: the auto battle's mode, its boss
battles; `kHintOptions`: the dispatch notice, the load recap, the chest
markers, the Challenges window (`challenge_select`);
each row: label, help,
settings key, choices or an arrow value, get, step), the label at x 40 and
a colon at 222; a row with few choices shows them side by side in the
game's choice boxes (patterns 631/632/633: 2 + 24 n + 2 pixels, drawn
piece by piece with `disp_sprite`, so no `SPPAT2_TBL` of our own is
needed; 4 choices: boxes 76 wide 88 apart, 3: 100 / 120, 2: 124 / 160,
centred between x 241 and 581, at the bar's y + 5), the chosen one boxed
in blue (colour 0xFFFF) and, on the cursor's row, in the pulsing colour
the game uses (`(s16) work +36 | 0xFF000000`); a row with many values
(random encounters, difficulty) shows its value centred between the blue
arrows 626/627 (x 247 and 557, y + 8; the game has 241 and 553, but our
colon sits at 222, after the longer German and French names), which move
outward by tick / 3 (0..10 px over 31 frames) while the row has the
cursor, as the game's Sound row. Up/Down (pad `repeat`, wrapping) and Left/Right (no wrap; a
value of `settings.ini` between the steps of the encounter rate moves to
the next step) play the cursor sound (+40 = 0, as the game's page). A
change writes `host_config()` and calls `settings::changed(key)` exactly
as the F1 menu does, so it applies at once (battle speed from the next
battle frame, encounters from the next roll, difficulty as its F1 tooltip
says); `options_leave` (L/R, B or Y) writes `settings.ini` with
`settings::save` when something changed (automated runs never write it,
`--test-save` runs do). A custom difficulty adds two read-only grey bars
under the rows with its four values (set in F1). While achievements are
on and enemy life energy or damage is below 100 %
(`difficulty::fights_not_easier` false) the difficulty row's help line
says that no boss achievements unlock (`kHelpEasier`, for a custom
difficulty `kHelpCustomEasier`), as the F1 Extras tab warns. The enemy
info row (`battle_info`, the third row, as in F1 Gameplay) is an arrow
value (`info_step` / `info_text`: Off, Life energy, LE and weak points),
since its names are too wide for three choice boxes in German and French;
at `full` its help line says that weak points show only for enemies
defeated before (`kHelpInfoFull`). The fourth row, Info for
(`battle_info_enemies`), is two choice boxes (`who_get` / `who_step`:
Target, All). The change applies from the next
battle frame (`battle_info_draw` reads `host_config()` each frame). The
fifth row, Trigger time (`action_trigger_time`, `trigger_get` /
`trigger_step`: 1x, 1.5x, 2x), is described under More time for Action
Triggers above (at 1.5x and 2x its help line says that the boss rush keeps no
best times, `kHelpTriggerOn`), the sixth, Walking speed (`walk_speed`,
`walk_get` / `walk_step`: 1x, 1.5x, 2x), under Walking speed below, the
seventh and eighth, Fighters (`battle_fighters`) and Spider
(`spider_stays`), under Party options. The
encounters row's help line
says that below 100 % a challenge run earns no badges (`kHelpRate`, at a
lower rate `kHelpRateBelow`), the difficulty row's that the next battle would
cost the run its badges (`kHelpLevelBadges`, by `challenge::outlook`). A challenge rule can fix the fighters and the
encounters row (see Challenge runs). In a running New Game+ the row NG+
enemies (`ngplus_enemies`, an arrow value: `enemies_step` / `enemies_text`)
stands before the encounters; `list_game_options` copies the rows that mean
something now into `g_gameRows` each frame. The page shows nine bars, the most that fit (34
pixels apart), of its ten rows (more in a New Game+ or with a custom
difficulty's two): it scrolls with the
cursor (`OptionPage::scroll`: the last row brings the bars below it into
view) and the top band says which ones show ("1-9/10"). The
third page, **Auto battle** (`kAutoOptions`, right after More options),
has two rows: Mode (`auto_battle`) is an arrow value too (`auto_step` /
`auto_text`: Off, Attack, Repeat) whose help line follows the value
(`kHelpAutoOff` / `kHelpAutoAttack` / `kHelpAutoRepeat`, each naming the C
stick's glyph); Boss battles (`auto_battle_bosses`, Pause / Continue) has
two choice boxes and its help line follows the value as well
(`kHelpBossPause` / `kHelpBossContinue`); both are only here and in
`settings.ini`, not in F1 (see Auto battle). A new
row is one entry of `kOptions`, `kAutoOptions` or `kHintOptions` (each row
keeps its `settings.ini` key, so moving one between the pages changes
nothing saved). A page draws its bars the other pages' 37 apart while they
fit above the help line (y 380, eight bars; the first page's six rows and
two custom bars make eight), else 34 (`opt_step`, 2 pixels between the 32
high bars, nine at most); `static_assert`s check all three pages, and the
first page counts the custom bars whether shown or not, so no row moves
when the difficulty becomes custom. The two pages were one until the
chest markers made it ten bars; the auto battle rows got their own page
when the enemy info's second row would have made the first page ten.

**Statistics** and **Chapters and records** read `achievements::summary()`
(the counters of `achievements.cpp`, also in automated runs, which load
`save/achievements.json` but never write it): eight bars with a name at x
40 and its value right-aligned at x 600; the chapter times sit two to a
bar (chapters 1..5 left, the value right-aligned at x 300; 6..10 from x
330), grey "-:--:--" for a chapter never played. Numbers use the
language's thousands separator (1,234 / 1 234 / 1.234). The bottom line
says when nothing is counted (`achievements=0`, or the cheat lock).

**Achievements** (`menu/pause_ext_achievements_manual.cpp`) lists the 63
achievements of `achievements.cpp` in the F1 list's order through
`achievements::count()` / `info(i)` (read only: id, the English title and
descriptions, the battle whose boss a description names, hidden, whether
F1 shows a progress bar and its value and target from `measure`, whether
easier fights keep it locked: the flawless and fast boss feats and the
boss rush ones and `ngplus_strong`, and the unlock date). French and German titles and
descriptions are the page's own (`kTexts`, by id; an id missing there shows
English). It tells what the F1 list tells: a locked boss achievement says
"the boss of chapter 2" (`locked`), an unlocked one names the boss with
the game's own name in the game language
(`discord_presence::event_boss(battle, lang)`), and a hidden one is grey
"Hidden achievement" with "Keep playing to find out what it is." until it
unlocks. Bars 0..5 are the list (the title at x 40, light yellow once
unlocked; right-aligned at x 600 the date in green, written as the
language writes dates, or grey "Locked" or the count "9 / 100" /
"0:37:04 / 1:00:00" where F1 has a progress bar; orange while
`difficulty::fights_not_easier()` is false for one easier fights cannot
unlock; a title wider than its room goes to the 16 px font), the cursor
the Options page's choice box; bars 6..7 the cursor's description,
wrapped word by word at 24 px (and at most a `PortLine`'s 64 codes per
line), in the 16 px font when two lines are not enough. Up/Down (pad
`repeat`, wrapping), Left/Right jump 6, X cycles the filter (all,
unlocked, locked) shown with the place in the top band ("{X}: All 3/63",
right-aligned at x 512). The bottom line says why nothing unlocks
(`achievements=0`, the cheat lock), else that the orange ones stay locked
at an easier difficulty, else "Unlocked: 7 of 63 (11 %)". The first draw
in a language measures every title (against the widest state) and every
description (locked and unlocked, with the boss's name) and logs the
result (`achievements page:`; in English, French and German every title
fits at 24 px, the widest 330 pixels in French, and every description in
two lines at 24 px).

**Enemy lexicon** (`menu/pause_ext_lexicon_manual.cpp`) shows the F1
lexicon (`platform/lexicon.cpp`: the enemy table of `battle/b_enc.arc`
and the counts of `save/lexicon.json`) through four read-only functions
of `lexicon.h`: `listed_enemies()` (the 115 entries with an English
name, by number, built once), `met_count(id)`, `defeated(id)` and
`entry(id)` (level, life energy scaled by `difficulty::percent(kEnemyHp)`
as `difficulty_enemy_setup` scales it, kind, elements, the six status
values, the drop and steal chances and items; a drop the randomizer
changed in the game in play comes as `randomizer::active_drop` gives it, the
elements as `active_weakness` does).
It tells no more than `battle_info=full`: an enemy never met is a grey
"???", one met shows its name (`namenemy` in the game language through
`discord_presence::game_name`, English where that language has none) and
its counts, and only one defeated at least once shows its values.

List: bar 0 the column heads (light yellow: Enemy, Met, Defeated), bars
1..7 one enemy each: its number in the whole list ("012", grey,
right-aligned at x 84), the name at x 96 (light yellow for a boss
defeated before; a name wider than its 274 pixels is drawn in the 16 px
font), met right-aligned at x 476 and defeated at x 600 (grey while 0);
the cursor is the Options page's choice box (24 middles from x 30, the
pulsing colour). Up/Down move (pad `repeat`, wrapping), Left/Right jump 7
(no wrap), X cycles the filter (all, met, defeated; cursor sound), A opens
a met enemy (decide sound; the buzzer on "???"). The top band shows
"{X}: All 3/115" right-aligned at x 512 (as the recipes' filter), the
bottom line "{A}: Details" (or orange "Counting is off (F1)" with
`achievements=0`) and right-aligned the kinds met and defeated of all.

Details: bar 0 the number, the name (yellow) and the kind right-aligned
in cyan (the game's word, `namcap` 23 + kind); bar 1 level (value at x
300) and life energy (x 600); bar 2 fire, water and thunder in thirds of
the bar (from x 40, 226, 412: the game's word, `namcap` 9..11, then 12
pixels on the factor of `b_get_atr_d_atr`, in the 16 px font where it would
reach the next third, coloured as the battle info: orange above 100 %,
cyan below, grey 0 %, green "Absorbs" / "Absorbe" / "Heilt"); bar 3 the
status effects at 10 (the
game's words `namcap` 17, 16, 15, 13, 14, 12), "Immune to all status
effects" or a grey "No status immunities"; bars 4..7 the two drops and the
two steals (the game's item names by code kind: `namitem`, `nambuki`,
`namforce`, `namsubw`, special items) with their chances right-aligned,
grey "None" for a pair without any. An enemy only met shows the labels
with grey "???" and at the bottom right "Details once defeated". The bottom
line has its met and defeated counts, the top band its place in the
filtered list. Up/Down step to the previous / next enemy met in the
list's order (the list's cursor follows), B goes back to the list
(`back`), and leaving the page (L/R, B on the list, Y) closes the details.
Every changing line is a `PortLine` of its own (a draw command keeps a
pointer to its codes); lines that could be too wide are measured
(`codes_width`) and named in the log once, and the first draw in a
language logs the widest name and how many names need the small font
(`enemy lexicon page:`). The table not readable: the page is closed with
"Not available right now.".

The eleventh page (before the Force Metal recipes) is the **Mettaur
dispatch** (closed before chapter 4 while every destination is locked):
eight `opt_w00` bars (pattern 622 at (23, 65 + 37 * d), the Options
page's look), each with the destination's
name drawn by the game itself from its loaded dictionary (`disp_dic2(x,
y, 8, d + 1, ...)`: `namstage` of `common{E,F,G}.arc`, loaded for the
whole game, in the game's language; drawn only while `g_dic[8]` is that
dictionary), "???" in grey while locked, and a state word at x 300 (moved
right if a name were wider; none is in E, F or G): the dispatch menu's own
words, typed as `PortText` because their message file (`haken` of
`scommon2{E,F,G}.arc`, entries 24..26) is not loaded in the field:
Deployable / Déployable / Einsetzbar (light yellow), Deployed / Déployée /
Im Einsatz (light yellow) with the time left right-aligned at x 600,
Returned / Retournée / Zurückgekehrt (green) for state 4 and for a time
that is over (state 3 with no time left, which the game turns into 4 when
its dispatch menu opens), and our Explored / Explorée / Erkundet for state
1 (the game only greys the name; both are grey here). The bottom band says
"Their results wait at the Hunter Base." (Jägerbasis, Base de chasse: the
game's `nammap` 52) while something is back, "No destination yet." while
all are locked, "Not available right now." when `dispatch::readable()` is
false. While units are away its second line shows "{X}: Return now" (x 24,
y 418, left of the page indicator; `kDispatchRecall`) and X calls
`dispatch::recall()` with the decide sound (`dispatch_input`); with nothing
back yet the first line says that this is no cheat (`kNoteRecall`). The data come from `dispatch::read` each frame; the game's clock
runs while the field menu is open (`gamemain` counts every frame and
never looks at `g_pauseCount`; the test run shows 600 counts in 600 frames
with the page open), so the time left counts down live.
The units sent are not listed: three names do not fit a bar in German or
French at 24 px, so they stay in the Game tab. Measured in the test
pictures (640x448 coordinates): the longest name (Laboratoire Gaudile)
ends at x 248, the longest state word (Zurückgekehrt) at 448, the longest
one next to a time (Im Einsatz) at 412, a time starts at about 517, the
longest bottom line (the French one) ends at 554; the bars end at 615.

The **Force Metal recipes** (closed while the field menu has no generator
entry: flag 1352, `subwin_main_menu`'s entry 4) tell what the game's
generator (`subwin_fmg_menu`) tells and no more. Each frame `fm_update`
asks the game's own checks for ids 1..92: `sw_recipe_cheak(work, id,
&closed, 0)` (closed: flag 1249 + id off, set by `recipe_open` and the
story; the count of conditions not met: closed, Cinnamon (status id 5)
in the party with the recipe's level (in a run with a chosen fighter the
fighter's level, `party_recipe_level`), each ingredient in stock, the
energy at `0x804A2C98`, fewer than 9 of the Force Metal carried; 0 = it
can be made now), the Data library's bits 500 + id (obtained) and 999 +
id (made: `subwin_fmg_menu` step 11 sets bit 1000 + cursor), and
`shop_search_num(id, 3, 2)` (in stock and equipped, the list's count).
The list follows the generator's rule: the name (`namforce`, dictionary
5, drawn by the game) shows when the Force Metal was obtained or can be
made now, white when both, pink (3) when it can be made but was never
obtained, grey when obtained but not makeable; otherwise one '?' per
letter (`get_dic`'s count; the game draws dictionary 10's masks), cyan
while the recipe is open, grey while it is closed; the generator's "New"
badge (pattern 587) for an open recipe never obtained, else the count
right-aligned at x 300, and a star (5, green) at x 256 for one made
before. The left half of the eight `opt_w00` bars is the list (the
cursor is the Options page's choice box, 11 middles, pulsing; Up/Down
wrap as the generator's list, Left/Right move 8, X cycles the filter:
all, open recipes, can be made now; the filter, the cursor's place and
the count stand in the top band right-aligned at x 512, before the
game's "{B}: Back"). The right half (from x 330, values right-aligned at
600) is the cursor's recipe: while it is open `b_get_fm_recipe` (count,
energy, level, then {kind 0 item / 1 weapon / 2 Force Metal / 3 sub
weapon, id, count}) gives the generator's own labels `subgamen` 87
(required level, grey unless Cinnamon is in the party at that level;
the game greys by the level at `0x804A30CC` only; again the fighter's in
such a run), 88 (energy used, grey
above the stock), our energy in stock, refined before or never (and
"Ready" when it can be made now), and up to four ingredients by their
dictionary (`namitem` 3, `nambuki` 4, `namforce` 5, `namsubw` 11) with
"in stock / needed" (`shop_search_num(id, list, 0)`: lists 0 items, 1
weapons, 2 sub weapons, 3 Force Metals, as the generator takes them;
grey when short); the bottom band prints the Force Metal's caption
(`b_set_fm_caption_string` then `print_mes2` of `caption` entry
`b_get_fm_caption`, both as the generator does). While it is closed the
right half has `subgamen` 90 ("NO DATA") and the bottom band the game's
hint (`b_get_fm_recipe_caption`, "[Conditions for obtaining recipe]"), or
the one that counts with fewer than three fighters (`recipe_condition`,
"Recipes with fewer than three fighters" below);
with no hint, 91 and the Force Metal's caption only while one is carried
(the generator's rule). Nothing is written but the message string slots
51..54 and 60..68 that `b_set_fm_caption_string` fills before a caption,
as the generator does (their only writer; it sets them again before each
caption), and, with fewer than three fighters, the flags of Protect +3, +5
and +10 once enough Action Triggers were used (`recipe_check_triggers`, as
in the generator). Measured (640x448): the
widest name in the list (Force Metal 66, German) is 206 pixels and ends
at 246, before the star; "★ Schon veredelt" ends at 522 and "Bereit"
starts at 532. Test fixture without new code: the game's own controller-2
debug keys when the field menu opens (`--cheat debug_controller2`,
`P2_R` held: flag 1352; `P2_B`: all recipes open; `P2_A`: 10,000
energy), `--test-cheat-action F:items,sub_weapons` for ingredients and
`--ar` for Cinnamon in the party (`004A3294 00000002`, `004A3296
00000005`, level `044A30CC`, id `044A30D0 00000005`) and a made bit
(`044A2C68 00000100`: Force Metal 1).

The **Randomizer** (`menu/pause_ext_randomizer_manual.cpp`) is in the book
only while `randomizer::active()` (`listed`): a new game with the
randomizer on, or a save recorded in `save/randomizer/saves.txt` loaded.
Its eight bars: the run's code (`run_code::active`; a long one in the 16 px
font), the seed with the preset
(`preset_of`: Light, Standard, Chaos or Custom), the treasure boxes, the
shops and prices in one bar ("New stock, +/- 10 %", "New stock" or "Prices
+/- 10 %"), enemy drops and starting equipment in one bar ("Shuffled";
"Similar" or "Any"; the parts meet at x 270 / 286, measured for the German
names), random battles ("Same chapter", "Nearby chapters", "Similar strength") and story bosses ("Shuffled" or "Similar") in one bar (the
parts meet at x 398 / 410 in English, 428 / 440 in French, 390 / 402 in German), weapon stats ("Shuffled" or
"+/- 25 %") and enemy weaknesses ("Other elements" or "Shuffled") in one bar (the
parts meet at x 338 / 350, measured for the French and German names), and the last bar in two parts, Sub Weapons and Force Metals ("+/- 25 %", "+/- 50 %" or grey
"Unchanged"; the parts meet at x 296 / 312, measured for the French names). It
shows nothing of the tables: the bottom line offers "{X}: Spoilers (boxes
opened: 14 / 308)" and, with shuffled story bosses, beside the page number in the
small font "Experimental: scenes show the original boss"; the count of the boxes shuffled
(`randomizer::boxes_shuffled()` / `boxes_opened()`: the boxes of `g_boxes`,
one per flag, whose flag `check_flag` finds set); X asks "Show spoilers? {A}: Yes
{X}: No" (decide sound; A opens, X or a direction says no with the cancel
sound, B leaves the question through `back`), and the spoiler view lists
only the boxes already opened: bar 0 the heads (Found, Original game),
bars 1..7 one box each, the item it held in this game (`OpenedBox.item`,
from `g_tables`) and right-aligned in grey what it holds in the original
game, named by the code's kind from the game's dictionaries in the game
language (Force Metal Energy and zenny as amounts with the game's
abbreviation FME / EMF / KME), the cursor's box's chapter and place
(`discord_presence::location(stage, area, lang)`) in cyan in the bottom
band, its place in the list in the top band. Up/Down (wrapping),
Left/Right jump 7, B back to the summary; leaving the page (`leave`) or
any frame without it (`host_frame_count` not the next one: the menu closed
by another way) closes the view and the question, so each visit asks
again. The full spoiler log
stays in F1 and `save/randomizer/<flags>.txt`. Test fixture: a line
"quick <FNV-1a 64 of the quick save's master work area> <flags>" in a
test folder's `saves.txt` makes a copy of a played quick save load as
randomized (the user's chapter 2 save: 14 of 308 boxes opened).

### Checklist

`menu/pause_ext_checklist_manual.cpp` lists every pickup of the field.
`game/pickups.cpp` (`pickups()`, also used by the achievements, so both
count the same) reads them from `main.dol` in memory on first use (no table
of ours):

- the area table `0x802BDD08` (32 areas per stage), part type 2: 20-byte
  boxes {s32 kind, f32 x, f32 z, s32 item, s16 flag}, built by
  `make_itembox` (`gamemain.cpp` `make_part`): kinds 0, 1, 2, 4 are chests
  (`itembox`), kind 3 a hidden item (`gba_itembox`, only there while the
  GBA Treasure Radar is linked), -1 an empty slot. Stages 1..10 hold 315
  chests and 71 hidden items (stages 0 and 11 only empty slots), as the
  randomizer counts them;
- the four tables script 123 (`script02_080` case `'{'`, the floor triggers
  of stage 2 areas 1 and 2) builds, as those areas' own lists are empty:
  the Special Sealed Area (area 1) `0x802DC214` without flag 749 and
  `0x802DC2DC` with it (10 figure and file boxes each), Shaft 999F (area 2)
  `0x802DC3A4` with flag 747 (15) and `0x802DBE2C` without it (3 chests and
  a hidden item). Flag 1912, the lock of one of Shaft 999F's two scripted
  portals, is set by `script02_200` only while flag 1926 is set (the game
  was cleared, `gamemain.cpp`). While flag 747 is set the
  area banner names every area of stage 2 after area 1 (`disp_stage_name`),
  so the 15 boxes of the flag-747 Shaft count for the Special Sealed Area
  (35 there, 4 in Shaft 999F): 353 chests and 72 hidden items in all.

Not counted: script04's boxes in `0x802FA540` (the Rare Item Storage
Room's rewards: built from `g_areaTimer`, several boxes on one flag, 1382)
and items events hand over. A pickup is opened when its flag is set
(`itembox` / `gba_itembox` call `flag_on` when the item is taken; flags
1468..1906, no two boxes share one). The item is read from the table when
it is shown (category << 16 | index: 0 `namitem`, 1 `nambuki`, 2
`namforce`, 3 `namsubw`, 4 `namspitm`, 5 Force Metal Energy and 6 zenny
with the amount as index, `item_add` adds them to `0x804A2C98` /
`0x804A2C94`, 7 `namkey`, 8 `namomake`), so a randomized game shows what
its boxes held (after a change of a Solo battles run's finds, what they would hold
under the present choice); names come from `game_text` in the game language, the
amount of energy as the generator's FME / EMF / KME.

Visited: an area whose minimap marked a part (`0x804A21D0`, u16 per
`32 * stage + area`, set by `minimap_flag_on` from `world()` while the
player walks; saved with the game; `0x804A2450..` for stage 10 lies after
the 640 bytes a new game clears and before the dispatch states at
`0x804A2490`), an area with an opened pickup, or the area the player is
in. A box that holds a Mechaniloid's part does not count for this
(`mechaniloids::part_place`): the cheat and a New Game+ open it from afar, and
who opens it by hand has the minimap mark. An area seen only in a cut scene stays "???" (the user's chapter 2
save: Lagrano Ruins 5F: Test Hall 2, where chapter 1 ends in demo 3, has
no minimap bits). Areas are named as the banner names them: `nammap` of
the stage/area table `0x802EF474`, the place by `namstage` 1..10.

The page: bars as the other pages; per stage with a visited area a row
with its name (yellow) and opened / total, its areas below it (name and
count, green when all are opened; an area not visited yet a grey "???"
without a count); the stages with no visited area share one grey "???" row
at the end, without a count, so the list tells neither how many places
are left nor how many pickups they hold (only the game-wide total counts
them). The Special Sealed Area (stage 2 area 1) is not listed, and not
counted in the Central Tower row, before the game opens it: flag 1926,
1912 or 747 set, or the area visited (`listed()`); its 35 pickups stay in
the game-wide total. The cursor is the Options page's choice box over the
row, Up/Down wrap, Left/Right jump to the stage row before / after, A on a
visited area shows its pickups (the hint "{A}: Contents" only there; a
bar with the area and its count, then one per pickup:
"???" while unopened, the item and its amount once opened, "Radar" for
hidden ones; Up/Down scroll, the range in the top band), and B goes back
to the list through the book's `back` (the cancel sound; B on the list
returns to the menu as on every page). The bottom line holds the game-wide
"Chests 189/353   Hidden items 43/72". Names wider than their room are
drawn in the 16 px font (none in E, F or G in the test pictures). The
page writes nothing.

`--checklist-log` logs every pickup with its area, flag, item and state at
the first free field frame, then for every area entered the pickups the
game built there (the task list: `itembox` tasks with their flag +150,
`gba_itembox` tasks with +108, told by the task function,
`gimmick.cpp` `itembox_task` / `gba_itembox_task`: `make_task` and
`kill_task` clear no work data, and `eventeye` / `time_count`, built with
the same priority on every area entry, write next to none of theirs, so a
slot an item box had would still look like one; flags 1400..1999, not the
Rare Item Storage Room's 1382) against the table's (chests, and hidden
items not found yet):
`match` for the user's chapter 2 save in Shaft 999F (1531..1534) and the
debug starts in stage 4 area 2, stage 9 area 16, stage 6 area 11 and
stage 3 area 18.

Missables (none marked; what the code shows):

- The world map (`worldmap.cpp`) offers destination d (1..9) while d <
  `g_scenario` and sets flag 385 for 1 and 386..392 for 3..9; the
  transporter (`transporter.cpp`) then sends the player to stage 1 area 18
  or to area 1 of stages 3..9. So every stage but 10 can be revisited in
  later chapters; stage 10 is the final chapter's.
- Flags only accumulate, apart from explicit `flag_off`: the lock flags of
  portals (part 6, +24), doors (part 0, +28) and stoppers (part 5, +22)
  never get cleared except for 910 (stage 4 area 14's portal: `script04`
  sets it again from chapter 5 on), 939 (stage 5 area 6, set again by
  `set_flag_on` from chapter 6), 1096 and 1115 (stage 8 areas 12 and 4,
  set again from chapter 9), 1162 (stage 9 area 7's way into the revolver
  rooms, a one-shot flag the revolver switch in the same area, script 547,
  sets again; `set_flag_on` clears it at chapter 10's start), 354 (stage 2
  area 13's portal, cleared by the retry after the chapter 2 countdown ran
  out, `time_count`, set again by `set_flag_on` from chapter 3), the stage
  6 rocks 1363..1376 (part 5 kind 5, broken again with the dash) and 363 /
  368 (below). `set_flag_on` (every chapter start) sets no box flag.
- The stage scripts of stages 1 and 3..9 read `g_scenario` once
  (`script04` case 8, flag 910 above); stage 2, the hub, reaches every
  area with pickups from its transporter's area 5 through portals whose
  lock flags (4, 352, 354, 1916) are set for good.

Open point, not proven either way: `set_flag_on` clears 353, 358 and 368
at chapter 3's start (`g_flags[11] &= 0xFFFEFFBD`; chapter 2's start sets
353 and 368), and stoppers block while their flag is off: Shaft 999F
(stage 2 area 2) has two kind-0 stoppers on 368 (x 8500..12330, z
8000..12250) and one kind-7 on 363, the Air City Gate (area 3) one kind-2
on 368 (x -21000..-15000, z -16500..-14500). Only script 123's flag-747
way in sets 363 / 368 again (case `'w'`), and with 747 set the Shaft
builds the 15 figure boxes instead of its 3 chests and hidden item
(1531..1534). The stoppers lie away from area 3's portal into the Shaft
(0, -18000) and from the Shaft's boxes (x -15000..-12000), so the code
alone does not show that the four close; a walk there in chapter 3 would.
Nothing else was found that closes after a story point, and the final
chapter's pickups (stage 10) end with the game, so the page marks none.

### Chest markers

`menu/chest_markers_manual.cpp` (`chest_markers`, default on; off in
automated runs unless `--chest-markers`, `host.cpp`, as `load_recap`).
The game's minimap already marks the closed chests of its area:
`make_itembox` enters each one into the minimap's table `0x8052F8B8` (32
slots; the itembox task's MINIMAP_TBL at +152: +0 shown, +2 orientation
-1, +4 type 0, +8 / +12 x and z), `disp_minimap_3d` draws type 0 with
orientation -1 as the `cube` model at scale 1, flat, at y -100 in the
cyan of an open door (`alpha | 0x00FFFF00`; 2 or 3 pixels), and itembox's
mode 1 (the dash that opens it, `g_plMode` 1, `g_plStep` 2, within 1200)
takes it out with `remove_minimap_tbl`, whose loop only clears the first
28 slots. Hidden items (`gba_itembox`) are never entered. The field
menu's area map (`disp_block_minimap`) marks the same chests from the
area table the same way.

`minimap` (minimap_manual.cpp) calls `chest_markers_draw(work)` after
`disp_minimap_3d`, inside its `hud_edge(kHudRight)` bracket, so the marks
share the minimap's sub viewport, its placement in every widescreen and
`widescreen_hud` mode, its fade (work +8) and its zoom, and are drawn only
while the game draws the minimap (`g_dispMode` 1, `g_plMode` 0 or 1:
never in battles, cut scenes, the field menu or on lifts). For each
closed chest, found in the task list by its function (`gimmick.cpp`
`itembox_closed`: an `itembox` task with +216 = 1; not by its work data,
which a new task of the same priority, such as `eventeye`, keeps from the
item box that had the slot before), two `cube` draws
turned by 0x2000 (a diamond): a dark rim (scale 2.8, y -130,
0x181000) and a diamond on it (scale 2.0, y -160) in the colour of the
chest's crystal, brightened by up to a quarter towards white and back over 64
frames, held while paused. The crystal is effect 43, whose parts (849 to 852,
909) pick their pattern by the chest's kind (the first word of its record,
itembox +40): 0 blue, 1 green, 2 pink, 4 yellow (seen side by side in stage 4
area 12; 3 is a hidden item). Both have
the minimap's alpha, blend -17 like the game's cubes (command priority 8,
drawn last queued first, so the diamond is queued before its rim). The
marks lie above the game's (depth decides, the camera looks down from
y -30000 / -39000), so the diamond covers the chest's cyan square and the
view cone; standing right beside a chest it also covers part of the
player's arrow. The matrices are port memory (48 marks at most); the
marks stop before the frame's draw commands pass 480 (`g_cmdCount`
0x805ABBD0, battle_info's budget: `alloc_cmd` hands out its last slot
again and again once the 576 are used up, and a command queued twice into
one list loops `exec_cmd` forever; the field used 124 at most in Shaft
999F); nothing writes game memory.

The rule: exactly the chests the game's own minimap marks, the closed
chests built in the area the player walks in (a visited area by the
Checklist's rule), whether or not the minimap has shown the part of the
map they lie in yet (the game's cyan squares show there too); found via
the tasks, not the table, so a chest in a full table still gets its mark
and an opened chest loses it at once even from a slot past 28. Hidden
items get none: the GBA Treasure Radar is the game's way to find them.

Checked (`--chest-markers`, `--boot 1` debug starts, `--ar` pinning
`g_plX` / `g_plZ` 0x803E75B0 / 0x803E75B8 beside the chests and setting
chest flags in `g_flags` 0x804A2094): stage 3 area 18 (two chests; a dash
opens one and its mark goes in the same frame), stage 1 area 7 (1510 and
1511 opened: marks at 1509 and 1512 only, where the game's squares are;
the hidden item 1508 none), stage 9 area 16 (1873 and 1876 opened: marks
at 1874 and 1875), in 4:3, 16:9 with the HUD centred and at the edges,
21:9 at the edges and 32:9 with `widescreen_hud=16:9`; the field menu
hides the minimap and its marks.

## Next objective and load recap

`menu/objective_manual.cpp` reads the story state the save data holds and
picks the first rule that matches; it writes nothing. Inputs: the chapter
`g_scenario`, the place `g_stage` / `g_area`, the event flags
(`check_flag`), the party (count `0x804A3294`, ids after it) for one step
of chapter 3. The flags are the ones the event scripts set right before
the cut scene or event battle of a story step (`flag_on` next to
`g_gameMode = 4` / `8` in `scriptNN.cpp`; the demo table at `0x802C3958`
names each demo's file, stage and area; the cut scenes' captions,
`data/demo/cap/{eng,fre,ger}/u*.arc`, tell what happens). The base
(stage 2) sends the player to the chapter's place by its transporter (the
transporter's table `0x802FCEC8` holds stage N, area 1 for chapters 3..10;
the world map only offers the stages of earlier chapters), "go" before
the place's first-arrival flag, "back" after it. An earlier stage gives
"return to the base". The rules (flag set = step done):

| Chapter | Steps (rule: condition) |
|---|---|
| 1 Lagrano Ruins | enter: !9 (entrance hall demo 1); climb: !7 (Zero joins, demo 2); top: !11 (5F, demo 3) |
| 2 New Hope / Central Tower | look: !342 (East Square, demo 6); north: !343 (demo 7); gate: !344 (Aile, demo 9); tower: !346 (demo 12); search: until 369; bomb: 369 (the countdown, `g_areaTimer` 7200) and !355 (stopped); heliport: 355 and !348 (demo 16) |
| 3 Tianna Camp | go/back: 800 (arrival, demo 19); nana: !802 (demo 21); deeper: !805 (demo 23, `pl_del(3)`); massimo: !788 (his return, `pl_add(19)`); warden: !806 (demo 25) |
| 4 Gaudile Laboratory | go/back: 901 (demo 28); in: !902 (demo 29); prof: !906 (demo 33); chase: !908 (demo 35); rescue: !909 (demo 36); fight |
| 5 Ulfat Factory | go/back: 932 (Axl, demo 39); search; axl: !933 (demo 40); boss: !935 (demo 42); fight |
| 6 Gimialla Mine | base: wait !962 (demo 47, leaving for the Base Gateway), nana !963 (demo 48); go/back: 964 (demo 49); down: !965 (demo 50); lab: !968 (demo 53); fight |
| 7 Vanallia Desert | go/back: 1027 (demo 57); sand; under: !1028 (demo 59); jammer: !1029 (demo 60); fight |
| 8 Melda Ore Plant | go/back: 1103 (demo 63); look: !1104 (demo 64); photos: !1105 (demo 65), counting 1112..1114 (demos 92..94); missile: !1106 (demo 66); key: !1107 (demo 68); west: !1108 (demo 70, area 4); thief: !1110 (demo 72, area 11); warhead: !1111 (demo 73) |
| 9 Grave Ruins Base | base: report !1147 (Nana, demo 77); go; levels: areas 1..6; revolver: areas 7..15; hall: areas 16..; fight: 1153 (demo 79) |
| 10 Far East HQ | go (base); find: !1212 (demo 86); lift: areas 13..18; chase |

Every chapter ends in a generic line of its own for a state no rule
knows, so a wrong guess never names a later step. Checked with
`--objective-log` on 57 story states (the debug start `--boot 1` with
stage, area and chapter as `work/tools/dref_story_sweep.sh` enters them,
which runs `set_flag_on`, plus `--ar` byte writes of the step flags and
the party) and the user's chapter 2 save (look).

The load recap: `set_load_data`'s port hook (`randomizer_loaded`,
`battle/btl_randomizer_manual.cpp`; the memory card's load, a quick load,
not the boss rush) arms it; field mode 4 calls `objective_field_frame()`
every frame (before the player task, which has the higher task number),
and at the first frame Mega Man X walks freely (`g_pauseCount` 0,
`g_plMode` 0 or 1, no fade) it shows for 360 frames (15 frames fade in and
out) a window at the bottom left: `disp_panel` x 24..452 (the minimap
starts at x 460, the area banner is at the top), the chapter and place
in the 16 px font, the objective at 24 px on up to four lines. A or B
fades it out early and is taken from `g_pad[0].trig` that frame (no talk,
no save point), between its fade-in and its fade-out only (a press while
it fades reaches the game); the field menu, an event, a battle or a door
end it. The boss rush's own loads leave no recap: the load at its start
(not yet active) arms it, the load that puts the game state back at its
end (active) disarms it again.
`load_recap` (default on) is off in automated runs unless `--load-recap`
(`host.cpp`, as `pause_menu_extras`); with it off nothing is drawn and no
game memory is touched, so the bit-identity runs stay as they were.

## Battle info

`battle_info` (`off` / `hp` / `full`, off by default and in automated runs
unless `--battle-info`; F1 Gameplay, "Enemy info", and the field menu's
Extras page More options) draws enemy information, for the enemies that
`battle_info_enemies` picks (`target`, the default, or `all`; F1 "Enemy
info for", the Extras page's Info for; `--battle-info-enemies`),
in the game's own draw commands: `battle_cockpit` (`btl_cockpit_manual.cpp`,
hand code, so no `HOOKS` entry) calls `battle_info_draw(cockpit flags)`
(`battle/btl_info_manual.cpp`) after its own parts; with the option off it
returns before it reads anything. It draws only while the game draws its
party status panel (cockpit flag 1 and the battle work's HUD bit +614600 &
4, the condition of `disp_data`), not while the Final Strike's counters and
timer use the top left (cockpit flag 8), and not while a task of
`b_menu_task`, the three Z menus, `b_analyzer_task` / `b_z_analyzer_task`,
`battle_result`, `pl00_act_trg` ... `pl09_act_trg` or `b_final_strike` is in
the task list (the battle menus' window and help line cover the left side
and the top).

`target` shows one row: the enemy unit the order bar marks while a party
member's command is chosen (battle work +1921552, which `b_player_turn` /
`b_menu` / `b_player_chg` set from the target +614716 and set to -1 once
the command plays; `disp_xorder` lights that unit's order panel). The last
marked enemy stays (`g_target`) while the command plays, so the bar shows
the damage, and through the enemies' turns until the next mark, but not
past 2 seconds without a draw (an Action Trigger, the results, the next
battle): before a battle's first command no row is drawn. `all` shows a
row for every enemy.

Each enemy unit (3..6: +0 bit 0 present, +2 enemy id,
+336 / +344 life energy and maximum, +72..+80 position) that is present and
alive gets a small row on the floor right under its feet: `b_get2d_adr` of
its position (the game's marks and its own gauge during a Final Strike,
`disp_fs`, use the mark point +84..+92 on the body), the row's top 6 below
it, drawn untagged (`hud_edge(kHudNone)`, like the game's marks over the
fighters, so it follows the 3D picture in every widescreen mode). The row:
a faint `disp_panel` (prio 9), a 48 px bar (track prio 8, fill prio 7: the
colours of `disp_data`'s Weapon Energy, 0x1FCB3A green, 0xE5DA12 yellow at
half, 0xFF2B6C below a quarter) and the value beside it at 12 px (its room
measured on the maximum, so nothing moves while the value counts down). No
name: the game names the target itself. The value moves towards the unit's
life energy by 1/30 of the difference a frame (`disp_data`'s step) and
starts over for a new enemy in the slot or after 2 seconds without a draw.
The unit's own values carry the difficulty (`difficulty_enemy_setup`) and
the cheats (`cheat_damage_apply`, `--test-win`). A row stays between y 54
(below the band of the enemy's action name) and 336 (above the party status
panel, `disp_data` from y 345), and moves down past a row already placed
there (two enemies one behind the other).

`full` adds one line centred below the bar from the unit's elements (+432..+440,
which come from the enemy table's +108..+116, a randomized game's too, and change
with Incentas' and Twotails' Elemental Change): the elements whose
factor is not 100 % (`Fire 150%` orange above 100, cyan below, grey at 0 %,
green "Absorbs Water" / "Absorbe : Eau" / "Absorbiert Wasser" at -100 %),
nothing when all are normal. The status immunities are left to the enemy
lexicon's page: under every enemy they were too much. The element words are
the game's (`namcap` 9..11 Fire / Water / Thunder; Feu / Eau / Foudre;
Feuer / Wasser / Donner), "Absorbs" / "Absorbe :" / "Absorbiert" our own.
The first build checks the longest line in all three languages against
320 px at 12 px text (`battle info: its longest line N px of 320` in
`mmxcm.log`). Enemy
types with no defeat in `save/lexicon.json` (`lexicon::defeated`) show
"???"; the line is built once per enemy and language, and again when its
elements or the known state change.

The battle menu's window (x 24..210, y 90..270) and its help line (y
20..50) would overlap, hence the task check. Priorities 7..9 are behind the
game's HUD (3..6), the damage numbers (`damage_mess_disp`: 1..3) and the
target marks. At most 5 commands per enemy, and none once the frame has
used 480 of the 576 commands (`g_cmdCount`, 0x805ABBD0): `alloc_cmd` would
reuse its last command for the game's own draws after that.

## Auto battle

`auto_battle` (`off` / `attack` / `repeat`; `attack` for players, off in
automated runs unless `--auto-battle`, `host.cpp`) and `auto_battle_bosses`
(`pause` / `continue`), set on the field menu's Extras page Auto battle
and in `settings.ini` only. `battle/btl_auto_manual.cpp` (hand code, no
`HOOKS` entry) has two entry points. `battle_auto_pad(PADStatus*)` is called
by `get_control` (`gclib.cpp`) for player 1's status after `PADClamp` and
before `get_control(0)` turns it into `g_pad[0]` (trig, repeat), so what it
adds is a press of a pad as a player's would be: it never writes the
game's memory. `battle_auto_draw(cockpit flags)` is called by
`battle_cockpit` after `battle_info_draw` and draws the badge. With the
option off both return at once, and nothing else changes: the
bit-identity runs are as before (automated runs have it off).

Toggle: the C stick, pushed past 24 (`PADClamp` leaves at most 44) in any direction
and back below 10, while the battle core task (prio 0x24200001) runs in
any function but `battle_pause` and `battle_hud_covered()` (the enemy
info's `hidden_by_tasks`: `b_menu_task`, the Z menus, the analyzers, the
Action Triggers, `b_final_strike`, `battle_result`) is false: those are the
places where the game reads the C stick itself (`ctrl_cursor`'s page keys,
the analyzer, Cinnamon's Action Trigger). `Se_On(0, 1)` on, `Se_On(0, 2)`
off. The state is a file-local `State`: on, the mode's records per
character (`Record`: attack, sub weapons, target unit), the current
command input, the plan (up to 8 presses), the pause; it is reset when no
battle core exists (between battles only the records and the pause go;
`on` stays until the player turns it off, the option is set to off, no
battle core and no gamemain run (`game_state::in_game()`: the title
screen after a game over or a reset, also the end of `--boot 4`'s debug
battle) or a save is loaded: `battle_auto_loaded()` from
`randomizer_loaded` in `set_load_data`, so a quick load, a save slot, the
memory card and the boss rush's start and end all begin with the player
in command; `auto battle [frame N]: off, ...` says which).

Command input: battle core step (+24) 10 and `b_player_turn` phase (+25)
1, the acting unit at battle work +614712. 20 frames after the phase began
a plan is made: `attack` = A; `repeat` = the character's `Record` (kept
when the phase leaves 1 after a turn of the player's: phase 10 or 29 means
an attack, with the sub weapon pointers at core +232 / +236 cleared for
each one fired and the target at work +614716; after a turn auto battle
pressed, `on`, planned, not given up and not paused, only the target is
taken, so a recorded sub weapon it left out for want of Weapon Energy
stays recorded) turned into D-pad downs to the recorded target's
place in the target list (+614824 cursor, +614825 count, +614826 entries
of 7 bytes), X / Y (as `0x805AB880` maps the sub weapon buttons) for each
recorded sub weapon still offered and paid for (unit +42824 Weapon Energy
against +42868 / +42870), then A. One press every 3 frames (press, two
frames released); before the next press the previous one is checked (the
cursor index, the cleared pointer); one not taken ends the plan with A.
An A that has not left phase 1 after 40 frames is pressed again, twice at
most, then the turn is left to the player. A Final Strike offer
(`b_fs_check`, mode 1) is declined with B after 30 frames (again every 30).

Pauses: once per battle a boss check over the enemy units 3..6 (present,
`lexicon::loot(id).boss`: kind 7 or an event battle's boss slot) unless
`auto_battle_bosses=continue`; each frame a life check over units 0..2
(present, life energy x 100 < maximum x 30, so a fallen fighter counts).
Paused, nothing is pressed; the low-life pause ends by itself.

Badge: x 232..332 from y 78, tagged `hud_edge(kHudRight)` like the
command navigator: below the navigator's sub weapon Weapon Energy (x
233.., y 28..75 with the action names' band, which reaches y 75 at a Final
Strike's or a special attack's title), left of its Menu label, above the
party status panel. A `disp_panel` (prio 8, 0x00081CA0) and `disp_port_text`
lines in the 16 px font (prio 7): "{C} AUTO" (the C stick's glyph of the
controller in use) green (5) with the mode below while running, orange (2)
with "LE < 30 %" / "Boss battle" (FR "EV < 30 %" / "Boss", DE "LE < 30 %"
/ "Bosskampf") while paused, grey (7) without a second line while off (only
in a command input). Shown only under the enemy info's conditions (cockpit
flag 1 and HUD bit 4, not flag 8, nothing covering) and while fewer than
480 commands are used.

Log: `auto battle [frame N]: ...` for each toggle, pause, chosen command
(`Zero: repeat: sub weapon X + attack on Preon Spark (unit 4, id 0)`,
`(the game's cursor)` when no cursor move was needed), each recorded
command in `repeat` mode, each declined Final Strike and each turn left to
the player. Test runs: `--boot 4` (the debug battle) with
`CSTICK:0,-100 3` in the `--input` script once the battle stands; a party
through the debug menu (Lv, LAYOUT, POS); `--test-quickload 850:auto` with
`--encounter-rate 200` and a walk for field encounters.

Challenge runs (`platform/challenge.h`): auto battle presses only A,
D-pad down, X / Y and B; the rules block entries of the battle menu and of
the Z shortcut (Item, Sub Tank, Hyper Mode, Run), which it never opens, so
it keeps a run's rules without a check of its own. Checked 2026-12: the
autosave's random battle (`--test-quickload 850:auto`, `--encounter-rate
200`, `--auto-battle attack`, a push of the C stick at frame 1400) with
and without `--test-challenge 0F` makes the same choices on the same
frames, and no `challenge:` line refuses anything.

## Cheats

`platform/cheats.cpp` holds the Cheats tab's built-in cheats in one table
(`Def`: id, group, name, description, kind, settings key, button labels,
action). Kinds:

- **Toggle / Value**: a settings key (menu key, so automated runs keep the
  default unless `--cheat NAME[=VALUE]` puts it into the run's option
  switches). The tab sets it through `settings::set`; `on()` compares the
  key's value with its default. `cheat_sub_tanks_full` is applied by
  `cheats::run()` (sub tank energy `0x804A329E` = 100 x count `0x804A329C`
  every drawn frame); `debug_controller2` by `gclib.cpp` `get_control()`,
  which then also runs `get_control(1)`. The retail `get_control__Fv` turns
  only channel 0 into `g_pad[0]`, so every developer read of `g_pad[1]`
  (`btl_damage` 75 % damage with L, `b_critical_check` with B, field R =
  forced encounter and A = `g_plCollide`, the item menu's debug mode, the
  debug start, the dispatch debug pages) is unreachable on a console and in
  the port by default. The `--input` script's `P2_` presses feed channel 1
  (`host_read_pad` reports a controller there while the script has any).
- **Action**: buttons; `run(choice)` returns the notification text.
  `run_action` runs only when `quicksave::save_blocker()` is empty (free
  in the field: no battle, event, conversation, menu, shop, transition) and
  at the click: the settings menu pauses the game in `pause_loop`, between
  two frames on the game thread. Actions that change the save open a
  confirmation first (`confirm`). They call the game's own code: full heal
  `b_pl_recover_bed()`; party level: for each set-up member of the party
  list (`0x804A3294`), EXP (+8 of the status block `0x804A2CA8 + 212*id`)
  raised to the sum of the level table's steps `0x803282D8 + 1980*id + 20*i`
  for i < target (what `b_check_lv_up` compares), then `pl_status_set(id)`
  (the game's level-up loop: stats, max LE with Force Metals, LE and Hyper
  refilled, Marino's level moves, record 30 for X); `item_add` up to 9 times
  per id for items 1..31, Force Metals `0x20000|1..92` and sub weapons
  `0x30000|1..43`, weapons `0x10000|id` once for each of the 118 ids of the
  game's debug list (`0x802699F0`) not yet in the weapon list (kinds 4, 7
  and 8 are never used: special items, key items/abilities, figures);
  direct writes for the zenny / Force Metal Energy (`0x804A2C94` /
  `0x804A2C98` = 9,999,999, the `item_add` cap) and the sub tanks (10, 0
  parts, 1000); the Mechaniloids, below.

**Mechaniloids** (`platform/mechaniloids.cpp`; the game's "metto"): one table
of the 24 units and the eight parts. A unit's record is `0x804A24E8 + 14 * id`:
s16 status (0 not owned, 1 at home, 2 away, 3 Hall of Fame), then six s16
values, the level first. Units 0, 8 and 16 are there from the start
(`haken_status_init`); each of the others stands in the field as an `npc0`
until its flag 1223 + id is on. Eight of them want a part first, a key item
(flags 1934, 1935, 1944..1949); six parts come from boxes, one from a person
(flag 1461), and the hammer lies on the ground as an `npc0` (flag 1930). The key
items 1936..1943 between them belong to the story.

The cheat (`give_all`) calls `set_metto` for units of status 0 only (it would
start an owned one again), sets every unit's and every place's flag and clears
the parts'. With the last unit `set_metto` records X's Room's reward for all of
them. In the area on screen the units and the hammer look at their flag every
frame and fade out as after a talk; a box looks at it only when it is built, so
`gimmick.cpp` `itembox_empty` turns a closed one into the opened one it builds
for a set flag. The checklist and the achievements read the same flags, so these
boxes count as opened: five of the six, as the Bone Key's (1411, script04) is
not in their list. An area counts as visited only by its other pickups.

The table's last group, `Group::NoCheat`, holds what was a cheat in v0.1.0
and is none any more: the walking speed (`walk_speed`, below) and the
dispatches' return (`dispatch::recall`). It is there for the test switches
only (`--cheat walk_speed=2`, `--test-cheat-action F:dispatch`): the tab does
not show it, `on()`, `active()` and `reset()` pass over it, and `run_action`
notes no use. Marks that v0.1.0 stored for them stay.

**Walking speed** (`walk_speed`, `HostConfig::walkSpeed`; F1 Gameplay and the
Extras book; `Entry::oldKey` keeps reading 0.1.0's `cheat_walk_speed`, and
saving renames its line): `field.cpp` `walk_speed()` scales the free walking
speed of `player()` mode 0 (30/80 x 1.5 or 2; the faster step is also added
to `g_encWalk`, so encounters come per distance as before; unchanged at 1x).
`walk_speed_held()` names what keeps the original speed, asked every walked
frame while the option is not 1x (a change is logged, `walking speed:`):

- `time_count`'s two clocks, by its own conditions: the chapter 2 countdown
  (`g_stage` 2, `g_scenario` 2, not flag 747, `g_areaTimer` > 0) and the
  factory's alarm floor (`g_stage` 5, `g_area` <= 2, not flag 747) while he
  stands in the rectangle the clock runs in (`on_alarm_floor`, `0x8024B9F0`:
  x 0..18000, z -19000..19000) or the clock is not at 0. The halls around it,
  with all the areas' entrances, are free;
- a push on the player (`g_plPushX` / `g_plPushZ`: the conveyor belts of
  stage 5 areas 4 and 5, 133 a frame, faster than the original walk of 80 and
  slower than twice that);
- `gimmick.cpp` `timed_gimmick()`, from the task list: a `guard_roid` that can
  still spot him (stage 3 area 2, until flag 770), an `alarm` sensor (stage 4
  area 3) of a section being shown (+54 = `g_sclCur` or `g_sclNext`, as
  `alarm()` itself asks: sections 0, 2 and 4 have some, 1 and 3 none), an
  `et_parts` pad or `emtrans` set whose time runs (stage 9 areas
  1 to 5).

`walk_notice` tells the player (`overlay::notify`, in the game's language):
"Timed section: normal walking speed", when he first walks in such a section,
once for each of these reasons until the stage changes (`walk_notice_area`, at
every area the field task loads, so a stage without such a section counts as
well) or the title comes, so not again each time he leaves and enters the alarm
floor or a sensor room. Not for the belts (`walk_speed_timed`): the floor moves
there, which one sees. The help line of More options says it too while the menu
is opened in such a place, F1 shows "1x here" beside the choice.

These are all the parts of the field that time the player: the area tables of
`main.dol` hold no others (checked for every stage), floors do no damage, foot
panels only count their order, and scripts wait for places and flags.
Checked 2026-12 (hidden runs, `--boot 1` starts, `--cheat walk_speed=2`):
countdown, factory floor and laser sensors give the same pictures at 1x and
2x, the halls around the floor and the sections without sensors are walked at
2x (the log names each change at the floor's edge and at a sensor room's
door), the patrol, a powered transporter (flags pinned with `--ar`) and a belt
are named in the log, and other areas move at the chosen speed.

**Party options** (`platform/party_options.cpp`; rows of the Extras book and
keys of `settings.ini`, no F1 widgets; both change the party list,
`0x804A3294`: u8 count, then the ids in formation order, of which the first
three fight). Hooks in `btl_party_manual.cpp`, inserted by
`work/tools/fixups.py`; at the defaults they return before touching game
memory.

- `battle_fighters`: `make_battle_core` and the retry in `battle_event_die`
  call `battle_party(battle)` right after `b_player_layout`. It takes the
  number from `challenge::battle_fighters()` (the setting, or 1 with the
  rule Solo battles), keeps a copy of the list and lowers the count; the game's own checks (fighters set up,
  EXP, results, Rotation, the `>= 3` of the Final Strike) read the count.
  Not cut: an event battle whose record (`0x803242E8`, +48..+50) puts members
  in front (battles 2, 10, 73), the boss rush, the debug battle menu.
  `battle_over()` at the very start of `battle_in_fin` puts the list back,
  before its `pl_add(33)` and before any script runs. The results screen can
  still run then, so `battle_result` holds a `PartyResults` that lowers the
  count for the length of each call only. A way out without `battle_in_fin`
  (reset, title) is caught by `frame()`: list cut and no battle left. While
  the list is cut `quicksave` refuses to save (`list_cut`), and neither the
  autosave nor the memory card can run in a battle, so no save holds a cut
  list.
- Chosen fighter (the challenge rule Solo battles with a character,
  `challenge::solo_fighter()`, ids 0..6; -1 is the first of the party):
  - Start: `fighter_joins()` in `begin_new_game`, after `start_new_game` and
    `ngplus::apply`, calls the game's `pl_add(id)`, so the character has the
    starting values and the equipment of `0x80327C38`. That table's EXP is the
    story's (Zero 150: level 5, Spider 1100: 9, Marino 6000: 15, Axl 12000:
    17); `joining()`, called by `challenge_on_join` right before
    `pl_status_set`, sets the EXP of the first level that fits the beginning
    (`kFighterLevels`, the EXP summed from the growth rows at `0x803282D8`).
    The rule: the first level at which one normal attack does at least what
    that of Mega Man X does at level 1 (143) to the enemy of event battle 1
    (600 life energy, armor 23, shield 18). Measured there (`b1.txt`-like AR
    redirect of the opening demo, normal attacks only, same seed):

    | | level | life energy | damage per turn | turns to win | life energy left |
    | --- | --- | --- | --- | --- | --- |
    | X | 1 | 523 | 143 | 5 | 163 |
    | Zero | 5 | 925 | 2 x 103 | 3 | 898 |
    | Spider | 2 | 633 | 162 | 4 | 215 |
    | Massimo | 1 | 837 | 182 | 4 | 572 |
    | Marino | 2 | 461 | 2 x 93 | 4 | 214 |
    | Cinnamon | 4 | 514 | 93 + 80 | 4 | 443 |
    | Axl | 1 | 470 | 2 x 164 | 2 | 412 |

    (At level 1 Zero and Cinnamon do 1 damage a hit and lose; Spider does 133
    and lost a fight.) A character with carried values
    (`ngplus::carries`) keeps them; New Game+ without the levels uses the same
    first level.
  - The list: while such a game is played (`game_state::in_game()`, the rule
    on, no boss rush), the list in memory holds the fighter alone. `frame()`
    and `battle_party()` keep it that way (`follow_rule`), so a new game, a
    loaded save and the rule switched off need nothing of their own. The
    others are aside behind the count, where the game keeps nothing:

        0x804A3294  1 | fighter | the others in the story's order | fighter ... (up to the end)

    `g_alone` (the fighter's id, -1: the list is the ordinary one) says that
    the bytes behind the count mean something, `loaded()` forgets it when a
    save or a new game replaced the list. The battle's retry copy
    (`0x80561880`) brings the bytes back with the rest. So every page and
    every function that goes through the list sees one member, without a
    change of its own. Where the game means the story's party, a `WholeParty`
    (`btl_alone_manual.cpp`, hooks) puts the whole list there for the length
    of the call: `pl_add` and `pl_del` do all they do for the others (status
    block, level, equipment, stock) in the right order, and whoever they
    brought goes aside again at its end.
  - Going aside (`take_off`): sub weapons and Force Metals move from equipped
    to in stock, as `pl_del` moves them, and the slots become -1; the main
    weapon, which nobody else can use, stays. Done a second time it finds
    nothing, so a save can be loaded any number of times, and one made by
    v0.5.0 or older changes with its first frame. Zero keeps his from his
    joining in chapter 1 until the story takes him out again (`guest_time`: in
    chapter 1, flag 11 not set yet), as he is the guest of a battle (below).
  - Saves hold the whole list, the fighter first: `set_save_data` and the
    quick saves copy the master work area and `whole_image()` writes the list
    into that copy, before the checksum and the key of the challenge record
    are made from it. v0.5.0, v0.4.0 and the original game load such a save
    with everybody in the party. The entry the save screen shows (40 bytes at
    9808 + 40 x slot of the card file) has the fighter's level at +28 instead
    of X's; its members at +32 come from the list in memory. The screen's
    name is the game's own text "X"; `party_card_name` draws the member's
    name instead if the entry has one member who is not X, which no other
    game writes. (An older version shows "X" with the fighter's level and
    portrait.) New Game+ names its source save the same way.
  - A join is told once Mega Man X walks freely again (`tell_joined`), as the
    story's own message says that somebody joined and no page shows them.
  - `pl_add` of a member who is there changes nothing, so the
    story's joins (scripts 1 to 5, `s_result`, `battle_in_fin`,
    `b_player_layout`) neither double nor reset the fighter. `pl_del` asks
    `keeps_member()` first (`btl_solo_manual.cpp`, a hook): the chosen
    fighter stays, with a message at the bottom left, since the story's own
    text says they left. Seven ids are the most the list holds, and each is
    there once. `pl_add(17)`, Zero's return (script 5, once a game: flag
    931), would give him weapon 51 and its sub weapons, which nothing else
    gives: `rejoins()` (a hook in the "already a member" branch) puts them
    into the stock. The later `pl_add(33)` gives no equipment in the story
    either. Owning the weapon is no sign that this happened: a New Game+ can
    bring it along.
  - Battles: the list is the fighter's already, so there is nothing to cut.
    Every condition of the event battles' records (type at
    +64 + 28 n) is one of 4 to 7 (party down, boss down, all enemies down,
    turns), none asks who fights, and the battles with a lineup of their own,
    2 [Zero, X], 10 [Spider, X] and 73 [Zero], run with one fighter, messages
    and cameras included. Whether one can win them, measured with normal
    attacks by script (no Hyper Mode, no Action Trigger), the original boss,
    the level of the chapter and the best weapon its shops have for the
    character; the number is how often the life energy had to be filled up:

    | battle | level | X | Zero | Spider | Massimo | Marino | Cinnamon | Axl |
    | --- | --- | --- | --- | --- | --- | --- | --- | --- |
    | 2 Hippopressor (5,000) | 6, 7 | lost with 9 | 3 to 5 | lost with 9 | 5 | 8 | 9 | 9 |
    | 10 Wild Jango (9,000) | 12, 13 | 3 | 1 | 4 | 2 | 4 | 2 | 3 |
    | 73 Shadow (28,000) | 31 | 6 | 6 | 6 | 6 | 6 | 7 | 6 |

    The Shark Missile of battle 2 takes 500 of anybody, and at that point
    there are two sub tanks (three full recoveries) and hardly an item. X and Spider still lose at
    level 14. So Zero, whom the story has just brought, is the fighter's guest
    there (`kGuestBattle`): `battle_party` puts [Zero, fighter] into the list
    and `battle_over()`, or `frame()` for a battle that was left, takes it
    back. He fights with what he wears, as in the original: Heat Haze and a
    Micro Missile, or the randomizer's starting equipment (v0.6.0 took it off
    him the moment he joined, so he had no sub weapon in his only battle). The
    story's own `pl_del(1)` behind the battle puts it into the stock, once.
    Empty sub weapon slots in older saves or New Game+ borrow equipment from
    Zero's starting block (`0x80327C38 + 212`) for this battle. With no sub
    weapons or Force Metals he also borrows that block's Force Metals when
    allowed, including their life bonus (`get_pl_max_le`). `lend` records the
    slots it filled in a bit mask so `take_back` only clears borrowed items.
    The stock counts never change. Retry puts the copy of the work area back that
    `make_battle_core` makes before the loan, and the loan is made anew.
    `b_make_exp_haibun` runs with the fighter alone
    (`OnlyFighter`), so the EXP is not shared. With the fighter down and Zero
    standing nobody gets any: the game works out the shares as ever (a fallen
    member has none), then everybody's but the fighter's is set to 0. With
    Zero as the fighter nobody is beside him: at levels 7 and 8 three
    recoveries were enough in four of six tries.
  - Readers of the list and of the members' status blocks outside battles:

    | reader | in such a run |
    | --- | --- |
    | field menu: `subwin_*_menu`, `disp_basic_status`, `sw_equip*`, `cockpit`, item and sub tank targets | the fighter |
    | sort window of the weapon page (`sw_sort_control`, `sw_sortwin_move`): names in the order of the ids 0 to n - 1, n counted from the story's flags when the field menu opens (`make_cockpit`) | the fighter (`party_sort_names`, `party_sort_member`), and all of them as soon as the rule is switched off |
    | Force Metal Generator (`recipe_open`, `sw_recipe_cheak`): Cinnamon there, the members' EXP for a recipe | the whole party (`WholeParty`) |
    | what opens ten of the recipes (`recipe_open`, `b_hit_effect_entry`) | "Recipes with fewer than three fighters" below |
    | the level a recipe asks for (`sw_recipe_cheak`, its colour in `subwin_fmg_menu`, the recipes page) | the fighter's (`party_recipe_level`); Cinnamon, aside, stays at level 1, and 73 of the 77 recipes ask for more |
    | shops: who can use it, the change of the values, trade-in (`shop.cpp`) | the fighter; for another one's weapon no portrait |
    | the stock on the item, weapon and Force Metal pages and their caption line, a shop's Sell (`subwin_item_menu`, `subwin_weapon_menu`, `subwin_fm_menu`, `sw_disp_caption`, `shop_sell_menu`) | his weapons (`FighterLists`), also saleable spares in the shop (`SellLists`) |
    | `check_encount` -> `b_get_range`: Force Metals 81 and 82, `subwin_config_menu`: 79 | the fighter's (the others wear none) |
    | `b_pl_recover_bed` (rest, chapter end) | the fighter |
    | scripts 1 to 5, `s_result`, `battle_in_fin`: `pl_add`, `pl_del` | the whole party (`WholeParty`) |
    | `set_save_data`, `set_load_data`, quick saves, New Game+ | the whole party; the entry on the save screen the fighter |
    | Extras: equipment sets, save slots, Discord, light bar, cheat Level up | the fighter |
    | recipes page (Cinnamon there?) | `belongs()`, the whole party |

    No script reads the list or asks for a member; the port's own objective
    hint asks flag 788 for Massimo's return (set with `pl_add(19)`). The
    field, the scenes and the hub show Mega Man X without a look at the list.
  - What the pages list. The original shows the whole stock, what the others
    wear with it, and no shop takes a character's starting weapon: flag 4 of
    its record (+16; 25, 50, 77, 100, 125, 150 and 175, also 51, 74 and 199,
    the sub weapons 34, 49 and 50 and the Force Metals 34, 37, 72 and 74)
    makes `b_get_wep_nedan` and its two sisters return -1. In every game
    `SellLists` clears the flag and sets the price to 4 (Sell pays 1 zenny)
    only for spare starting weapons and Z Saber+ that have this flag. For an
    absent member one first weapon stays reserved, counted as worn while the
    shop handles quantities. The scope ends with `shop_sell_menu`, restoring
    the reservation, prices and flags before buying or trading in. In Solo
    battles `his_lists_begin` hides other characters' weapons in the field
    menu. Sell still lists saleable spares. Both hide what others wear and
    what only they can equip and no shop takes. So Heat Haze (34), Massimo Plus (34), Fat
    Slicer (37), Bluff (72) and X Heart (74) are not listed for anybody but their
    owner, although Zero, Massimo, Marino and Spider put theirs into the stock
    and Heat Haze and X Heart can be found; the manual says so. For the length
    of a page's call (`FighterLists` or `SellLists` at the start of the five functions,
    a call inside another one does nothing) the lists hold the other entries without gaps,
    so the pages' own indices, sorting, moving, equipping and selling work on
    what is seen; `his_lists_end` puts the result back between the hidden
    entries, which keep their places. The lists themselves, saves, counts,
    recipes, the Data library and scripts always have everything, no zenny can
    come out of switching the rule off, and the pages have all of it in the
    next frame.
  - Switched off: the next frame has the whole list again, with the field
    menu open too, the fighter in front. Nobody lost a level or an item; the
    others' sub weapons and Force Metals are in the stock. The character
    stays an ordinary member until the story's own `pl_del`.
  - Weapon shops (`platform/solo_shop.cpp`): `refresh()` puts the run's
    additions into the shop rows (`0x80317300`) and the weapon table
    (`0x80345508`: price +12, flag 4 "not for sale" of +16, power +26),
    `undo()` takes them out. The randomizer calls `undo` before it reads or
    writes these tables (`new_game`, `title`, `loaded`,
    `boss_rush_started`, `read_originals`), so its stock, its values and
    every code stay as they are; `challenge.cpp` calls `refresh` right after
    it (`new_game`, `loaded`) and when the rule is switched off. A row holds
    16 ids with its end mark: the additions go behind the stock, an id that
    is there already stays, and in a full row (chapter 10 has 15) the last
    weapon neither the fighter nor X can use makes room. The rows follow
    `solo_fighter()` (rule on), price and power `chosen_fighter()` (also
    after the rule was switched off), so a weapon is never sold for more
    than it cost and keeps the power it was bought with. Randomized prices
    and powers scale them (`value * now / original`). The randomizer's
    spoiler log lists its own stock and, in a section of their own, the
    additions with the prices and powers in the tables (`solo_shop::spoiler`).

    | chapter | Zero | Spider | Massimo | Marino | Cinnamon | Axl |
    | --- | --- | --- | --- | --- | --- | --- |
    | 2 | Flame Saber 34 (1.58) | Jack of Spades 15 (1.09), Jack of Hearts 13 | Protect Lance 19, Shock Lance 20 (1.49) | Beam Dagger 42 (1.04) | Metal Boxer 20 (1.20) | Machine Bullets 28 (1.21), Mettaur Crash 40 |
    | 3 | Z Saber+ 10 (1.19), Thunder Saber 35 (1.53) | - | Crash Hammer 30 (1.21) | Beam Dagger, Beam Blade 24 (1.38) | Metal Boxer (1.17) | Machine Bullets (1.19), Noise Cancellor 45 |
    | 4 | Z Saber+ (1.18), Ice Saber 36 (1.27) | - | Crash Hammer (1.20) | Beam Blade (1.37) | Metal Boxer (1.17) | Machine Bullets (1.17), Noise Cancellor |
    | 5 | Z Saber++ 24 (1.47) | - | - | - | - | Axl Bullets 2 36 (1.30) |
    | 6 | - | Ace of Clubs 29 -> 33 (1.29; with its critical hits 1.48) | - | - | - | - |
    | 7 | - | Ace of Spades 25 -> 50 (1.47) | - | - | - | - |
    | 8 | - | Ace of Hearts 23 -> 60 (1.57) | - | - | - | - |
    | 9 | - | Ace of Diamonds 21 -> 75 (1.61) | - | - | - | - |
    | 10 | - | Joker 21 -> 90 (1.85) | - | - | - | - |

    In brackets the best one's normal attack compared with the character's
    starting weapon, against the chapter's random enemies at about its level
    (5, 8, 12 ... 35; the damage formula above). Mega Man X's weapons there:
    1.06 and 1.67 (Fire Buster) in chapter 2, then 1.24 / 2.17 (Thunder
    Buster), 1.20 / 1.81 (Ice Buster), 1.35, 1.9 to 2.0 (elemental), 1.36,
    1.47, 1.52 and 2.5 (elemental): the higher numbers are the elemental
    part, which resistant enemies take away. Spider has no elemental card;
    at 75 % Weapon Energy or more his Clubs hit twice, his Spades hit every
    enemy, Hearts and Diamonds raise the EXP and the zenny of a final blow,
    and the Joker does one of the four at random at any energy (skills 31 to
    35 -> 36 to 39 in `btl_core.cpp`), which the table leaves out. Spider's
    own cards end with King of Clubs (28) in chapter 6; the four Aces and the
    Joker have 21 to 29. Their power in the run makes up for his lower status
    power beside X's weapon of the same chapter (39, 43, 53, 72, 83), so that
    a hit does about what one of X does and each card more than the one
    before. The order is that of the game's own sources: Mega Mantor (110) of
    chapters 5 to 7 drops the Ace of Clubs (chance 10, about one of these
    enemies in five battles of chapter 5), the Aces of Spades and Hearts lie
    in boxes of chapter 6, Silver Mettaur (109, chapter 6) can be robbed of
    the Ace of Diamonds, and the Joker lies in the Rare Item Storage Room of
    chapter 4, at the end of one way through the doors (`set_houmotu` in
    `script04.cpp`, `g_areaTimer` 4), where its 90 is three times the power of
    X's weapons. The card that comes early for many is the weakest: the Ace of
    Clubs has only 33, as its critical bonus of 30 (`b_critical_check`: about
    that many percent; a critical hit adds a third of the power, past armor and
    shield) and its double hit come on top; the King of Clubs, on sale in
    chapter 5, hits twice as well. Against a single enemy at 75 % or more the
    Clubs therefore stay ahead of the later cards, as in the original.
    No enemy carries one of these cards, and every page reads the table, texts included. Prices
    are those of X's weapons in the chapter (500, 900, 1300, 3000, 4300 ...
    11000); a weapon of a later chapter at its own price would cost more than
    the random battles bring in before it. A weapon sold earlier is still in
    its own chapter's row, which then has nothing new for the character (Zero
    in 6, Massimo in 5, Marino in 6 and 7, Cinnamon in 3 to 5, Axl in 4 and
    7). Sub weapons and Force Metals have no gap: every character can use all
    of them from the first shop on.

    Measured in the port (normal attacks by auto battle against the chapter's
    boss, a new game with that fighter raised to the chapter's level, starting
    weapon -> shop weapon, the same seed for both): chapter 2 X 219 -> 391
    (Fire Buster), Zero 266 -> 568, Spider 202 -> 227, Marino 324 -> 346,
    Cinnamon 301 -> 540, Axl 440 -> 562, Massimo 286 -> 195 (Shock Lance; this
    boss resists it); chapter 3 X 219 -> 260, Zero 404 -> 472, Massimo 311 ->
    412, Marino 324 -> 506, Cinnamon 284 -> 564, Axl 410 -> 532; chapter 5 X
    425 -> 577, Zero 824 -> 1194, Axl 212 -> 276. Spider's cards, the same way
    against random enemies of the chapter (one hit with two seeds, in chapter
    10 two attacks of one; the second number of a pair is the chapter's shop
    weapon):

    | chapter, enemy | X | Spider | the Clubs, each of two hits |
    | --- | --- | --- | --- |
    | 5 Mega Mantor | 106 -> 146, 114 -> 157 | 94, 101 | King 126, 136; Ace (dropped) 136, critical 239 |
    | 6 Mega Mantor | 148 -> 204, 159 -> 220 (Thunder); 309, 333 (Ice) | 136, 146 | King 168, 181; Ace 178, critical 302 |
    | 7 D-Rex | 295 -> 483, 321 -> 469 | 262 -> 399, 286 -> 435 | King 320, 349; Ace 338, 368 |
    | 8 Preon Pressure | 640 -> 950, 698 -> 1035 | 583 -> 928, 636 -> 1012 | King 698, 761; Ace 734, 800 |
    | 9 Preon S Face | 748 -> 1195, 816 -> 1302 | 640 -> 1094, 698 -> 1192 | King 756, 824; Ace 792, 863 |
    | 10 B Blader | 698 -> 1224, 943 -> 1468 | 612 -> 1173, 856 -> 1418 | King 727, 972; Ace 763, 1008 |

    The cards found early, in chapter 6 against Mega Mantor: Ace of Spades
    212 and 228, of Hearts 232 and 250, of Diamonds 262 and 282, so between
    X's Thunder and his Ice Buster MKII.
  - Weapons found (`platform/solo_finds.cpp`; `challenge::finds_fighter()`: the
    fighter while the rule is on and the run finds only his). The game gives 49
    things that a single character can equip: 47 main weapons, Heat Haze and
    Energy Field. `find()` is a fixed table with a row for each and a column per
    fighter. The randomizer only deals out what the game has, so the table fits
    every randomized game, needs no seed and has no state: the choice can change
    at any time, and a second application changes nothing. Whether a fighter can
    use a thing is `b_wep_equip_check` / `b_sub_wep_equip_check` for his id.
    `refresh()` writes the items of the boxes (`pickups()`, +12) and of the boxes
    the area on screen has built, `undo()` takes them back at the places of
    `solo_shop::undo`; `battle_data_loaded()` changes the drops and steals of
    `b_enc.arc` behind the randomizer's, so the story bosses' (`get_enemy_dat`)
    and the Analyzer's too; `make_itembox` asks `find()`, which covers the
    Joker of the Rare Item Storage Room (`0x802FA540`), and `gift_weapon` does for
    the Doubletooth of the broken Mechaniloid in chapter 7 (script 486) and puts
    the weapon's name into its message. Nothing else gives one of the 49: looked
    through were the dispatches, the Force Metal Generator, the figure and vending
    machines, every other `item_add` of the scripts, the equipment of the joins
    and New Game+. Force Metals stay: of those with an owner (34, 37, 72, 73, 74,
    90) only X Heart (74) is found, and it is not for sale.

    What is given: a find of chapter n is, for Mega Man X, what the shops of
    chapter n + 1 sell, so the others get their weapon of that row, later the ones
    no shop has. Where none is left, a sub weapon of about the same price that
    everybody can use; for the two bosses after the story and a steal of 3 % a
    Force Metal. Green boxes hold these three kinds in the original too. Never
    given: the seven starting weapons and Z Saber+ (51), which comes with Zero's
    return. The 30 finds there are once in a playthrough:

    | | X | Zero | Spider | Massimo | Marino | Cinnamon | Axl |
    | --- | --- | --- | --- | --- | --- | --- | --- |
    | replaced by a weapon / by something else | 14 / 5 | 11 / 9 | 8 / 10 | 11 / 13 | 11 / 9 | 10 / 15 | 12 / 12 |
    | price of all, chapters 1 to 10, everyone's | 127,800 | 127,800 | 139,600 | 127,800 | 127,800 | 127,800 | 127,800 |
    | ... only the fighter's | 130,100 | 125,200 | 122,400 | 133,400 | 123,900 | 148,300 | 114,100 |

    (Spider's cards at the prices of `solo_shop`.) The 19 others come from the
    enemies of random battles and always give a weapon.
  - Axl's forms (`platform/axl_forms.cpp`; `challenge::boss_forms()`: chosen in the
    Challenges window, only with Axl as the fighter). His Action Trigger (DNA Change)
    keeps the forms in the u16 `0x804A3280`, `b_pl06_act_trg_lv_init` sets the first
    three:

    | Bit | Boss (enemy) | Event battle |
    | --- | --- | --- |
    | 0x01 | Wild Jango (22) | 10, chapter 2 |
    | 0x02 | Silver Horn (23) | 16, chapter 3 |
    | 0x04 | Mad Nautilus (25, Dr. Psyche's second form) | 20, chapter 4 |
    | 0x08 | Mach Jentra (26) | 68, chapter 5 |
    | 0x10 | Incentas (28) | 78, chapter 6 |
    | 0x20 | Depth Dragoon (38) | 103, stage 10, optional |
    | 0x40 | Rafflesian (40) | 107, stage 3, optional |
    | 0x80 | Ninetails (39) | 116, stage 2, optional |

    The word's high byte is free: with the choice it holds the forms still locked
    (`start()`, after the party of a new game is complete: every bit of the low byte,
    in a New Game+ also the ones carried over). The low byte stays what the original
    would have, and the locks count only while `boss_forms()` and Solo battles with
    Axl do. So wherever the choice does not apply (Solo battles switched off, a boss
    rush, a save without its record, an older version) he has the original's forms and
    never fewer. `beaten()`, in front of `early_form` in `story_boss_early_form`, notes a
    locked form in `0x804A328E` like the game's own five; `battle_result` adds the note
    with the game's message, and `learned()` takes the lock away. After a battle without a
    results screen (the victory's action 1) the note waits for the next one and is in the save. A
    lost battle notes nothing, but for 88, which the story goes on after
    (`battle_event_fin` does not ask who won): the form of a boss shuffled there comes
    either way, for he is met only once and Axl could not learn it any more.

    With no form at all every row of the list would be "????" and every end of the
    Action Trigger the miss, so it is not available: the navigator has it grey
    (`disp_navi`) and R gives the buzzer (`b_player_turn`), both as below 50 weapon
    energy, a line below the navigator says why for three seconds
    (`axl_trigger_note_draw`), and so does the page of skills (`subwin_status2_menu`).
    With at least one, a locked form is "????" as an unknown one (`pl06_act_trg_disp`,
    `pl06_act_trg`). `all()` ends the choice for the rest of the run
    (`challenge::all_forms`).
- Recipes with fewer than three fighters (`btl_recipes_manual.cpp`; issue
  48). Ten recipes ask for what one fighter cannot do. The rule for all of
  them: something else counts only while the original's condition is
  impossible, and nothing new is stored.

  | Force Metal (flag 1249 + id) | the original | while fewer than three may fight |
  | --- | --- | --- |
  | 27, 28, 29 Protect +3, +5, +10 | 60, 100, 180 hits in one Final Strike (`0x804A3824`) | 60, 100, 180 Action Triggers used (`0x804A3810`) |
  | 30, 31, 32, 33 Full specs +1, +3, +5, +10 | 7,500, 15,000, 100,000, 200,000 damage in one Final Strike (`0x804A3828`) | 750, 1,500, 5,000, 10,000 damage of one fighter in one turn |
  | 42, 45, 48 Fire, Water, Thunder Resist | Cinnamon is hit by the element (`b_hit_effect_entry`) | with a chosen fighter other than her: he is hit |

  - When. The first two rows: `challenge::battle_fighters()` below 3 (the
    rule Solo battles or the option) and no boss rush; in a battle there
    also have to be fewer than three in the party's list, whoever made it
    so. The battle in which the option is lowered therefore keeps the
    original's way, and so does event battle 73, whose own lineup the
    party fills up to three. The other two lineups of the game, event
    battles 2 (Zero, X) and 10 (Spider, X), are pairs without a Final
    Strike, and the new way counts there. The third row:
    `challenge::solo_fighter()` 0..6 but 5. With "the first of the party",
    or the option at 1 or 2, the player can put Cinnamon in front, so
    nothing changes there. A party that is still small in the story, with
    the option at 3, changes nothing either.
  - Where. `b_act_trg` behind the game's own count, `b_player_turn` (state
    0x1E) with the sum the game compares with 3,000, 5,000 and 10,000 for
    Power +3, +5 and +10, `b_hit_effect_entry`, and `recipe_open`, which runs
    when the field menu opens (`make_cockpit`) and when a Force Metal is
    refined: the original opens 27 to 33 only there, and the port looks at
    the Action Triggers there too (`recipe_check_triggers`). It does so as
    well on every frame in which the generator (`subwin_fmg_menu`) or the
    recipes page (`fm_update`) shows its list, because Fighters can be
    lowered in the same field menu: the list would ask for 60 Action Triggers
    a save already has. Lowering it and raising it again without a look at
    either opens nothing.
  - What a save holds. The game's own counters and flags, nothing else:
    the count of Action Triggers is the one for a figure in X's Room and
    goes on as ever, the damage of a turn is not kept, and the records of
    the Final Strike are only read, by the original's lines, which stay
    beside the new ones. So a save with such a recipe is an ordinary one
    for the original and for v0.6.0 (checked: it loads there, the recipe
    is known, and the rest shows the original's conditions). An opened
    recipe stays open with the rule off. An older save of a Solo run, or
    any save once Fighters is at 2 or 1, opens 27 to 29 with the next
    field menu, or with the next look at the list, if its count is high
    enough, by the player's own Action Triggers. New Game+ begins with no
    recipe and all counters at 0, as in v0.6.0.
  - The text. `recipe_condition` draws the first line of the game's own
    caption and the changed second line in its colours, in the generator
    (`subwin_fmg_menu`) and on the recipes page; false: the caller draws the
    caption. The widest one (French, 28 and 29) takes about 515 of 592
    pixels.
  - Uses, not hits, of the Action Trigger: Cinnamon's lands no hit, Spider's
    and Massimo's few, and a fighter has the Weapon Energy for about one in a
    battle. The numbers are the original's hits; 100 is also the game's mark
    for its figure.
  - The damage, measured in the port: a battle with one fighter, no Force
    Metals, main and sub weapons from the chapter's shops, buttons pressed
    without a plan, the best turn. Below it the Final Strikes of teams of
    three at the same level against one enemy, for the comparison.

    | level (chapter) | X | Zero | Spider | Massimo | Marino | Cinnamon | Axl | Final Strike |
    | --- | --- | --- | --- | --- | --- | --- | --- | --- |
    | 16 (3, 4) | 975 | 1,064 | 1,373 | 1,075 | 1,432 | 1,276 | 864 | 5,939 to 9,195 |
    | 24 (5) | 1,624 | 2,611 | 1,923 | 1,648 | 2,305 | 1,315 | 1,421 | 8,935 to 16,911 |
    | 38 (9) | 2,648 | 2,600 | 3,270 | 2,739 | 4,001 | 1,871 | 2,922 | 14,336 to 25,870 |
    | 60 (10) | 4,250 | 5,491 | 6,145 | 3,405 | 3,536 | 2,247 | 3,709 | 20,228 to 103,195 (groups) |
    | 60, prepared | 7,549 | 14,152 | 9,619 | 9,762 | 8,584 | 7,154 | 11,130 | |
    | 60, prepared, power at 150 % | 11,498 | 21,152 | 14,676 | 14,554 | 12,168 | 10,623 | 16,716 | |

    "Prepared" is what chapter 10 offers: a weapon from its shops (Spider:
    the Joker of the Rare Item Storage Room), three Power +5 from the
    shops of chapters 9 and 10, Hyper Mode, and a sub weapon the enemies
    are weak to, against random group 62 (three enemies with 1,000 life
    energy each; damage beyond it counts). The last row has the power set
    by the test to 150 %, the limit of what Boost Power gives. So all
    seven pass 5,000 that way, and 10,000 with raised power, Zero and Axl
    without it too. +1 and +3 are a tenth of the original's number and
    come in the same chapters. A tenth of 100,000 and 200,000 would be out
    of reach for most, so +5 and +10 are a twentieth, which is what the
    game asks of one fighter for Power +5 and Power +10. Those two are
    ingredients of Full specs +5 and +10 anyway, and Power +10 has no
    other source, so the mark is no new hurdle.
  - Left as it is: 77 End to All and 78 FS Canceller (100 and 50 Final
    Strikes), which do nothing without a Final Strike. 78 is an ingredient of
    77 and of nothing else. X's Room keeps its figure for 100 Final Strikes,
    and so the one for all figures; both need three fighters. Protect +3 is an
    ingredient of 31, 42, 45, 48, 65, 71 and 73, Protect +5 of 32, Protect +10
    of 33. Other sources: Protect +3 and Full specs +1 in the shops of
    chapters 5 to 8, Protect +5 and Full specs +3 in chapters 9 and 10, the
    three resists in shops from chapter 7, 8 and 9 on, Full specs +5 (1 %) and
    +10 (3 %) as drops, and some of them can be stolen; Protect +10 has none.
- `spider_stays`: `s_result` still takes Spider out after chapter 6
  (`pl_del(2)`). `frame()` (between two game frames) compares the option with
  the list: in a story game (`game_state::story_game`: `gamemain` started by
  the game, not by the debug stage select), `g_scenario` >= 7, not in the boss
  rush, not while he is the chosen fighter, and only while `quicksave::save_blocker()` is empty, i.e. Mega Man X
  walks freely. On and missing: `pl_add(2)`, his status block kept by the
  New Game+ hook (`keep_on_join`); pl_add takes the equipment from the
  stock, except that it does not check the weapon, so a weapon that is gone is
  replaced by the original starting one first, and life and weapon
  energy go back to what he left with (else off and on would be a free
  rest). The shop reserves one copy of weapon 77 while Spider is away.
  If both it and the weapon Spider wore are gone, `randomizer::joined`
  supplies one copy of 77 for him to wear. Off and
  present: `pl_del(2)`, but only when the player switched the row from Stays
  to Leaves in this game (`spider_switched`, forgotten when the game is
  left). Off alone does nothing, so a save with him (made at Stays, or with
  a cheat code on a console) keeps him, as in the original, and the row's
  help line says how to take him out (`spider_kept`). Nothing is marked in
  the save.

Checked 2026-12 (hidden runs): battles with 2 and 1 fighters won, lost with
retry, load and game over, escaped and reset; event battles 2, 10, 73, and 74,
after which Zero joins; the boss rush; the end of chapter 6, saves of chapters
7, 8 and 10 with Spider, off and on again (equal but for the play time), his
weapon gone, seven members in every menu page, the bosses of chapters 7 and
10, the ending, New Game+ from that save, the autosave after a battle with 2
fighters, and the save in v0.1.0; a save with Spider at the default (he
stays), Stays and then Leaves there (he goes), Leaves chosen and the game
reset with the menu still open (the save loaded next keeps him), and a shop
that refuses his starting weapon.
Chosen fighter checked 2026-12 (hidden runs): a new game through the window
with each of the seven, event battle 1 won by each, a defeat and the retry,
the results screen (EXP for the fighter alone, a level up); in the field the
story's joins and leaves in order (`--test-ngplus-join` 1, -1, 2, -1, 3, -3,
19, 4, 5, 17, 6, -2, 33) with each of the six, then a random battle: alone, up
to seven members, none twice; battles 2, 10 and 73 with Zero, Spider and
Massimo chosen; the end of chapter 1 and 6 (`Spider left the party`, he
stays) and of chapter 10 (badge, clear save); the field menu's equipment,
status and formation pages; the page and More options in three languages; the
rule switched off, saved and loaded; quick save, memory card, a record and a
save written by v0.3.0; New Game+ with everything, the levels and the
equipment; the boss rush (three fighters). With the rule off and with the
first of the party, the battles 1 and 2 are picture for picture those of
v0.3.0.
The fighter as the only member checked 2026-12 (hidden runs): every item
counted (stock and worn, from memory dumps) before and after each of the
story's joins and leaves above, for each of the seven fighters, also with the
randomizer's starting equipment, and after New Game+ from such a save: the
same totals as in the ordinary game, and what is worn is marked as worn;
status, equipment, sorting, items, shops, save slots, equipment sets, the
Challenges page and the save screen after chapter 1 in pictures; battles 2, 10
and 73 won, 2 also lost and retried, a random battle with its EXP; the rule
switched off with the menu open, then saved; quick saves and memory card saves
written by v0.5.0 loaded here (twice), and the ones from here in v0.5.0 and
v0.4.0. An ordinary game, Solo battles without a chosen fighter and two
fighters give the same save data and the same pictures as v0.5.0 over a new
game, six joins, the field menu and a random battle.

**Battle and reward cheats** (menu keys `cheat_invincible`,
`cheat_damage` (percent 100/200/400/1000 or 0 = one-hit kills),
`cheat_infinite_we`, `cheat_unlimited_hyper`, `cheat_status_immune`,
`cheat_always_escape`, `cheat_no_fm_overload`, `cheat_rewards` (percent
100/200/500/1000), `cheat_always_drop`, `cheat_always_steal`) work in two
places:

- Hooks: `game/battle/btl_cheats_manual.cpp` (declared in
  `battle_manual.h`); `work/tools/fixups.py` HOOKS entries whose first
  element is that file insert the calls, so a branch without it
  regenerates its modules unchanged. Each returns before it reads or
  writes game memory while its cheat is off. `btl_damage`:
  `v5 = cheat_damage(a1, v5, a4)` after the controller 2 debug rule (party
  target and damage > 0 with `cheat_invincible`: 0; enemy target:
  `damage * percent / 100`, at most 99999, the damage display's cap, only
  for a hit, flag 1: a call with flag 2 alone shows a combo's total, the
  sum at `+1921728 + 4 * target` that `btl_damage` built from the hits
  already scaled, so Zero's and X's armours' Action Triggers and the Final
  Strike show it as it is; before, it was scaled twice) and
  `cheat_damage_apply(a1, v5)` first in the branch that applies the damage
  (one-hit kills: an enemy's LE above the damage is set to the damage, so
  the hit takes it to 0 with the real number shown and the per-phase
  damage budgets +43704 move as usual; an enemy that cannot die,
  battle work +614554.. per slot, is then held at 1 by `btl_damage` itself
  and `b_boss_die_check` counts that as defeated, so the 27 event battles
  with such bosses still end their way). `b_pl_esc`: after the escape roll
  and the Escape Force Metal loop, `cheat_always_escape()` sets success;
  `b_pl_z_esc` has refused a battle with the no-escape flag (+614552 bit 0,
  set in every event battle) before, and the hook checks the flag again.
  `b_fm_hz_check`: `cheat_fm_hazard_level()` turns the overload level into
  0 (row 0 of the table at `0x8031CBB0` never gives a penalty) after
  `b_get_h_lv`, before the roll. `make_result`: `cheat_results()` after
  `difficulty_results()` and `b_make_task(battle_result)`, before the total
  EXP counter `0x804A380C` adds the battle's EXP: zenny `0x804A3834`, EXP
  `0x804A3838` and Force Metal Energy `0x804A383C` times the percent, each
  at most 999,999 (`b_enemy_bonus`'s cap), so the difficulty's EXP and
  zenny percent and this one multiply.
- Every drawn frame (`cheats::run()` → `run_battle`), while the battle core
  task (prio `0x24200001`) runs `battle_core`: party units 0..2 that are
  alive (`b_life_check`) get WE +42824 = 100 (`cheat_infinite_we`), Hyper
  turns +588 = the character's maximum (status +210, s16; the smallest is
  2, so one turn start never reaches 0 between two writes;
  `cheat_unlimited_hyper`), the 12 resistance words +444..+488 = 10
  (`cheat_status_immune`; `cheat_invincible` sets the instant death one,
  +464, which `b_crush_check` then reports as immune); enemy units 3..6
  that are present get drop chances +43024/+43028 and steal chances
  +43032/+43036 above 0 raised to 100 (`b_enemy_bonus` compares
  `rand % 101 <= chance`; 0 = nothing, -1 = stolen). All of these are
  battle-local: `battle_event_fin` writes back only LE, the status flags
  and the Hyper turns (the latter full with `cheat_unlimited_hyper`).
  `mmxcm.log` names each enemy's changed chances and, at the battle's end,
  how often the party fields were written.

Random numbers: the escape roll, the overload roll and the drop rolls are
drawn as in the original (the hooks sit after them, a drop roll is drawn
whatever its chance), so these cheats move no other random outcome (a
forced-seed escape run with and without `cheat_always_escape` gives the
same pictures). Exceptions: a resistance of 10 makes the game's status
checks report "immune" before they roll (`cheat_status_immune`, instant
death with `cheat_invincible`), and with `cheat_always_steal` the Item
Capture sub weapon (`pl_swep029_calc`) succeeds at its first roll, so both
draw fewer random numbers in that battle. Damage, one-hit kills and
invincibility draw nothing themselves, but change how a battle goes.

All accesses use `mem<T>` with the game's widths (the status area is
big-endian, the dispatch records native, the battle work native).
`--test-cheat-action
F:NAME[@F2],...` runs actions from `host_frame` (after `quicksave::frame`,
before `achievements::frame`), each at the first allowed frame, and logs the
state before and after (`log_state`).

The cheat lock: `cheats::active()` holds while a toggle or value is not at
its default, and for 4 drawn frames after an action that changed something
(`run_action` compares the saved work area `0x804A2060` + 0x1898 before and
after it: healing a healed party marks nothing; `note_used`, counted
down in `cheats::run()`), so `achievements::frame()` sets `g_cheatGame` and
a running boss rush sets `Run::cheated` even when the action ran while the
menu paused the game. `achievements.cpp` keeps `g_cheatGame` until a frame
without gamemain (the title: a save loaded, a new game, a quick load) with
every cheat off (not while a boss rush runs), also with `achievements=0`: the challenge
rules ask for it (`game_cheated`, `challenge::switch_on`). While `cheat_blocks()` (`g_cheatGame` or a cheat on)
holds, `check_unlocks` and `boss_rush_progress` return at once,
`story_sample` counts only play time and distance (the zenny baseline still
follows, so cheated zenny never counts later; the Force Metal sample is
skipped too), and a battle is not counted (`Battle::cheated`, `counted`
false: no win, loss, flight, enemy, boss, Action Trigger, Hyper Mode or
Final Strike). A save written meanwhile carries the cheat's effects (levels,
Force Metals obtained = Data library bits 500+id...), so it is marked
outside the game's data, as the randomizer marks its saves:
`save/cheat_saves.txt` holds `<place> <FNV-1a 64 of the saved master work
area>` per line for the places `quick`, `auto` and `card<N>`.
`achievements::card_written` (from `CARDWriteAsync`, a write of
`RockmanX CM` at `0x4000 + slot * 0x2000`, XOR 0x5A undone) and
`achievements::quick_saved` (the quick save and autosave writer) set the
place's line while `cheat_blocks()` holds or the bytes are those of a
recorded save (a copy), and remove it otherwise; nothing is written while
nothing changes (so never at the defaults), and the file only where the
achievements file is written (automated runs keep the records in memory,
`--test-achievements` writes). `achievements::save_loaded` runs from the
`set_load_data` hook (`btl_randomizer_manual.cpp`: the memory card's load,
a quick load, the boss rush's start; the rush's way back, while
`bossrush::active()`, is no game) and from New Game+'s `apply` with the
source slot: a recorded save sets `g_cheatGame` and `g_loadMark`, which
keeps it over the title frames of a quick load until `gamemain` starts;
any other save clears `g_cheatGame` unless a cheat is on. An event flag
was not used for the mark: event scripts on the disc name flags by number,
and a card save would carry a bit the original never sets. Saves made
before this record existed are not marked. A boss rush with a cheat on at
any point, or from a recorded save (`achievements::game_cheated()`), keeps
no best times and reports nothing to the achievements (`Run::cheated`).

Older versions read Action Replay / Gecko code files from `cheats/` beside
the executable (`enabled.ini`); nothing reads that folder now (the log
says so when it exists). The engine stays for `--ar` (`game_main` runs it
after `vsync()`, where Dolphin runs codes): `game/ar_codes.cpp`, Action
Replay with Dolphin's semantics (`ar_run_code`) and the Gecko code types
that need no PowerPC code (`gecko_run_code`: writes, fills, conditions,
base address and pointer codes, range checks).

The `--ar` engine's accesses go through `mem<T>`, valid only inside the console's RAM
window (0x80000000..0x817FFFFF): the battle work, a host buffer, is outside
it, so pointer codes into it change nothing. The MASTER_WORK header
(`0x804A2060..0x804A2C94`) is native memory with fields of mixed size; for
the parts whose sizes are known (the 32-bit words up to `0x804A21A8`, then
the 16/32-bit fields and option bytes of `game.h` / `field.h` up to
`0x804A21C7`, and `0x804A21CE`) every access is carried out byte by byte,
each console byte at the place the port keeps it (byte `k` of a field of
`n` bytes at `start + n - 1 - k`), so an 8-bit write to an event flag word
or a 16-bit condition on `g_scenario` act as on the console. `--ar` gets
the same: 32-bit accesses to the 32-bit words and fields are unchanged,
while a 32-bit access that spans several known 16- or 8-bit fields
(`0x804A21A8` and `0x804A21B0`: two 16-bit fields each, `0x804A21C0` and
`0x804A21C4`: four bytes each) now acts as on the console too (before,
it read and wrote the halves or bytes in swapped order; no `work/dref`
code file uses one). An 8/16-bit access to the
rest of the header (`ar_header_caveat` / `gecko_header_caveat`, found from
the code's static addresses) is carried out natively (the old code file
list marked it). The status block (`0x804A2C94`, big-endian) and DOL data keep the
console's byte order anyway.

The flawless and fast boss feats need fights at least as hard as the
original (`difficulty::fights_not_easier`: enemy life energy and damage at
100 % or more; `Battle::easier` once a frame of the battle was easier); a
boss rush with easier fights at any point (`Run::easier`) reports nothing
to the achievements either. Best times keep the stricter
`fights_original` rule (comparable times only).

## Testing

Runs are scripted: `--input FILE` replays button presses
(`FRAME BUTTON DURATION` per line), `--frames N` quits, `--shot-every N`
writes screenshots (`--shot-from N`: only from frame N on) and `--dump-audio` the sound. `--boot 1` starts in the
debug stage select and `--boot 4` in the debug battle menu. Comparing
screenshots and audio of fixed scripts before and after a change is the
regression test. `--interp-shots F0:F1:K` writes frame interpolation's
in-between pictures of frames F0..F1 with each frame's counts,
`--frame-interp RATE` turns it on in a paced automated run (the shown rate in
the log), `--interp-log FILE` writes every picture shown and every game frame,
`--test-vsync 1` or `--test-swap-block HZ:0:2` makes them wait for the display,
`--test-ff F0:F1` holds fast-forward.

Profiling (`platform/perf.h`, off unless asked for: each hook is one test of
a flag): `--perf-log FILE` writes one CSV row per game frame with its phases
(the task loop, `disp_section` / `exec_cmd` with the GX backend, the display
copy, `VIWaitForRetrace`'s alarms and sound, `host_frame`, in-between
pictures, waiting) and the GX backend's parts (state, shader lookup, uniforms,
texture checks, vertex upload, draw calls, EFB copies, Z peeks, the record and
the end of a frame of frame interpolation, the wait for its matching thread,
replays, present, overlay, swap) in
milliseconds (time stamp counter, calibrated against the performance counter),
plus counters (draws, vertices, programs, texture checks...), separately for
the game's frame and its in-between pictures. `--perf-sample FILE` samples the
main thread about once a millisecond (suspended, its frame pointer chain
walked: the executable keeps frame pointers) and writes the functions by
exclusive and inclusive samples, time in libraries and the driver by the
executable's caller, overall and per phase, resolved with the PDB beside the
executable (DbgHelp). `--perf-range F0:F1` limits both to game frames F0..F1.
The matching thread of frame interpolation is not sampled; `--perf-log` shows
the main thread's wait for it (`match_wait`).

Where a game frame's time goes with frame interpolation at 144 Hz (field,
real time, perf log, Ryzen 7 7800X3D): the draw commands with the vertex
assembly and the GX backend about 2.0 ms, the task loop 0.17, the alarms and
sound 0.23 (the matching runs beside them), the wait for the matching 0.16,
2.4 in-between pictures of 0.2 ms each; 2.6 ms of game frame work in all,
4.5 ms before the fused multiply-add instruction, the matching thread and the
indexed vertex batches (each kept the pictures, the frame interpolation counts
and the sound the same to the bit).

The original game running in Dolphin serves as the reference: the same
input scripts are replayed there as input movies (the debug boot targets set
by an Action Replay code), and the port's screenshots are matched against
Dolphin's frame dumps, allowing for different load times. Cut scenes, menus,
field areas and battles were compared this way; the port runs with
`--dvd-timing --console-boot` there, so inputs reach both games at the same
moment after a load. `--force-seed N` resets the
game's random state every frame, like an Action Replay code that writes the
seed in Dolphin, so both runs make the same random decisions. Note that
Dolphin skips CPU access to the EFB by default (Z peeks return 0, which hides
the lens flare); reference runs enable it.
