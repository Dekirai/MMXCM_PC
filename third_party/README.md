# Third-party sources

Vendored unmodified; compiled only through `src/platform/audio_decoders.c`
(the decoders of music packs, `src/platform/music_pack.cpp`).

| Folder | Library | Version | License |
| --- | --- | --- | --- |
| `miniaudio/` | miniaudio by David Reid, https://github.com/mackron/miniaudio (`miniaudio.h`, `LICENSE`) | 0.11.23 | public domain (Unlicense) or MIT No Attribution, see `miniaudio/LICENSE` |
| `stb_vorbis/` | stb_vorbis by Sean Barrett, http://nothings.org/stb_vorbis/ (`stb_vorbis.c`, as shipped in miniaudio's `extras/`) | 1.22 | public domain (Unlicense) or MIT, see the end of `stb_vorbis/stb_vorbis.c` |

`scripts/package.cmd` copies both notices into `THIRD_PARTY_NOTICES.txt`.
