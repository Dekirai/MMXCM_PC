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
- Never commit game data, disassembly or decompiler output. `work/` is the
  local research area (IDA databases, pseudocode exports) and is ignored.
- Build and test locally; do not add GitHub Actions workflows.
- Reconstructed game modules mirror the original object files
  (`gclib.o` -> `src/game/gclib.cpp`, ...). Keep the original function names
  (demangled) so that code can be traced back to the DOL addresses listed in
  `docs/research/SYMBOLS.md`.
- File data stays big-endian in memory and is accessed through the `be<T>`
  wrappers (`src/common/types.h`). The build is 32-bit so the original
  32-bit pointer fixups inside file data keep working.
- Read README.md and docs/ARCHITECTURE.md before extending scope.
