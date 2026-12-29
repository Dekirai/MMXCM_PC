# Third-party sources

Compiled only through `src/platform/audio_decoders.c` (the decoders of the
player's own files: music packs, `src/platform/music_pack.cpp`, and replacement
sounds, `src/platform/sound_pack.cpp`).

| Folder | Library | Version | License |
| --- | --- | --- | --- |
| `miniaudio/` | miniaudio by David Reid, https://github.com/mackron/miniaudio (`miniaudio.h`, `LICENSE`) | 0.11.23 | public domain (Unlicense) or MIT No Attribution, see `miniaudio/LICENSE` |
| `stb_vorbis/` | stb_vorbis by Sean Barrett, http://nothings.org/stb_vorbis/ (`stb_vorbis.c`, as shipped in miniaudio's `extras/`) | 1.22 | public domain (Unlicense) or MIT, see the end of `stb_vorbis/stb_vorbis.c` |

`scripts/package.cmd` copies both notices into `THIRD_PARTY_NOTICES.txt`.

Vendored as released except for these corrections, marked `MMXCM_PC` in the
sources. Without them a damaged file could end the game or stop a decoder for
good. Take them over when a library is updated, unless the new version has them:

- `stb_vorbis.c`: the list of comments is cleared before it is filled
  (`start_decoder`; after a damaged comment `vorbis_deinit` freed random
  addresses). The memory for one file's headers is limited to 64 MB
  (`SETUP_LIMIT`), and sizes that are negative or too large for a 32-bit number
  are refused.
- `miniaudio.h`:
  - A decoder whose last step fails (a WAV file with 255 channels) is released
    once (`ma_decoder_init_memory` and its two relatives for files).
  - WAV: a "fact" chunk of less than 4 bytes no longer sends the reader through
    2^64 bytes (`ma_dr_wav_init__internal`), and a wrong predictor in an MS ADPCM
    block is not kept for the next read.
  - FLAC: a damaged frame counts as no frame, so that seeking and reading do not
    go on in it (`ma_dr_flac__next_frame_header`, `ma_dr_flac__decode_flac_frame`).
