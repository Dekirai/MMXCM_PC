# Working on MMXCM_PC

MMXCM_PC is a native PC port of **Mega Man X Command Mission** (GameCube,
PAL release `GXRP08`). The game logic is reconstructed as authored C++ from
the original `main.dol` (analysed with IDA; names come from the game's own
`rkrpg_1.fst` symbol table) and runs on top of a native platform layer:
SDL3 for window/input/audio and an OpenGL implementation of the GameCube GX
graphics API. No emulator, no recompiled PowerPC code and no original
executable bytes are part of this repository. Users supply their own
extracted copy of the game.

Rules:

- Keep all source code, identifiers, comments, documentation, commit
  messages and application text in English.
- Never commit game data, disassembly, IDA databases or raw decompiler
  exports. The reconstructed modules in `src/game` (with their `// ADDRESS`
  headers) are the only form in which the game's code is committed. `work/`
  is the local research area (IDA databases, pseudocode exports, the
  translator) and is ignored.
- Build and test locally; do not add GitHub Actions workflows.
- Reconstructed game modules mirror the original object files
  (`gclib.o` -> `src/game/gclib.cpp`, ...). Keep the original function names
  (demangled) and the `// ADDRESS mangled_name` comment directly above each
  definition: it traces the code back to `main.dol` and feeds the table of
  function addresses (`src/game/func_table.cpp`).
- DOL data and file data stay big-endian in memory. Access memory by address
  through `mem<T>` / `at<T>` (`src/game/memory.h`), which pick the byte order
  per address, or the `be<T>` wrappers (`src/common/types.h`) for file
  structures. The build is 32-bit so the original 32-bit pointers inside
  game data keep working.
- Generated modules are rewritten by the local translator; fix translation
  problems in the translator, and keep hand-written code in `*_manual.cpp`.
- Read docs/MANUAL.md, docs/DEVELOPING.md and docs/ARCHITECTURE.md before
  extending scope.
- README.md and scripts/package/README.txt stay short and are written for
  players: a new feature gets one short line there, or none. Its details go to
  docs/MANUAL.md (what a player looks up: no addresses, measurements, internals
  or history), technical things to docs/ARCHITECTURE.md, and building, command
  line and test switches to docs/DEVELOPING.md.
