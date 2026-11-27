/* The audio file decoders of music packs (music_pack.cpp): miniaudio's ma_decoder (WAV, FLAC and
   MP3: its built-in dr_wav, dr_flac and dr_mp3) with stb_vorbis for Ogg Vorbis, both public
   domain / MIT-0 and vendored in third_party/. Only the decoders are compiled (audio_decoders.c):
   no device, engine or resource manager. Every user includes miniaudio through this header so the
   configuration is the same everywhere. */
#pragma once

#define MA_NO_DEVICE_IO
#define MA_NO_THREADING
#define MA_NO_ENGINE
#define MA_NO_NODE_GRAPH
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_GENERATION
#define MA_NO_ENCODING

#include "miniaudio.h"
