/* The implementation of the music pack decoders (audio_decoders.h): stb_vorbis's declarations
   first, so miniaudio builds its Vorbis backend on it, then miniaudio, then stb_vorbis itself (the
   way miniaudio's documentation combines them). */
#define STB_VORBIS_HEADER_ONLY
#include "stb_vorbis.c"

#define MINIAUDIO_IMPLEMENTATION
#include "platform/audio_decoders.h"

#undef STB_VORBIS_HEADER_ONLY
#include "stb_vorbis.c"
