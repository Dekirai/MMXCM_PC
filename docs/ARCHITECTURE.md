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
  host.cpp       SDL3 window, input, frame pacing, settings, command line
  gx/            GX graphics API on OpenGL
  sdk/           Dolphin SDK subset: OS, DVD, CARD, PAD, MTX, AR/ARQ
  audio.cpp      SDL audio output
  dsp_ax.cpp     AX DSP microcode, high-level emulation
  movie.cpp      THP movie player (jpeg.cpp: THP's JPEG frames)
  disc_image.cpp first-run extraction of the user's disc image; disc_reader.h
                 reads plain, RVZ/WIA (disc_wia.cpp), GCZ and CISO images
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

## Graphics

`src/platform/gx` implements the subset of GX the game uses on OpenGL:
vertex formats and immediate vertex submission, transforms and lighting, TEV
stages (generated shaders), texture formats and TLUTs, EFB copies and
render-to-texture, fog and the final presentation (`gx_present`, scaled to
the window, 4:3 unless `stretch` is set). Internal resolution is a multiple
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

## Saves

The CARD library (`sdk/card.cpp`) stores the files of memory card slot A in
`save/cardA/` next to the executable; slot B is empty.

## Testing

Runs are scripted: `--input FILE` replays button presses
(`FRAME BUTTON DURATION` per line), `--frames N` quits, `--shot-every N`
writes screenshots (`--shot-from N`: only from frame N on) and `--dump-audio` the sound. `--boot 1` starts in the
debug stage select and `--boot 4` in the debug battle menu. Comparing
screenshots and audio of fixed scripts before and after a change is the
regression test.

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
