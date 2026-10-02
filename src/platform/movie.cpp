// THP movie player. The original library decodes on threads into textures
// and streams the sound through MusyX; here the frame shown is derived from
// the frames the game has drawn (59.94 Hz), frames are decoded on demand and
// the sound is fed to the mixer's PCM queue.
#include "platform/movie.h"

#include "common/log.h"
#include "platform/audio.h"
#include "platform/gx/gx_present.h"
#include "platform/host.h"
#include "platform/jpeg.h"
#include "platform/sdk/dolphin.h"

#include <cstring>
#include <fstream>
#include <vector>

namespace {

u32 be32(const u8* p) { return (static_cast<u32>(p[0]) << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }
u16 be16(const u8* p) { return static_cast<u16>((p[0] << 8) | p[1]); }

struct Movie {
    std::ifstream file;
    bool open = false;
    // header
    f32 fps = 29.97f;
    u32 numFrames = 0, firstFrameSize = 0, movieDataOffset = 0;
    u32 width = 0, height = 0;
    u32 numComponents = 0;
    bool hasAudio = false;
    u32 audioChannels = 0, audioRate = 0, audioTracks = 0;
    // playback
    MovieState state = MOVIE_STOP;
    bool loop = false;
    u32 track = 0;
    u32 frameIndex = 0;     // frame in `frame` (valid when haveFrame)
    bool haveFrame = false;
    u32 nextOffset = 0, nextSize = 0;
    std::vector<u8> frame;  // raw data of the current frame
    u32 drawnFrames = 0;    // game frames since the start
    u32 startFrame = 0;
    std::vector<u8> rgba;
    s32 decodedIndex = -1;
    bool videoValid = false;
};
Movie g_movie;
s32 g_openState = 0;  // 0 idle, 2 open finished

bool read_at(u32 offset, u32 size, std::vector<u8>& out) {
    out.resize(size);
    g_movie.file.clear();
    g_movie.file.seekg(offset);
    g_movie.file.read(reinterpret_cast<char*>(out.data()), size);
    return static_cast<u32>(g_movie.file.gcount()) == size;
}

bool parse_header() {
    std::vector<u8> h;
    if (!read_at(0, 0x30, h) || std::memcmp(h.data(), "THP", 4) != 0) return false;
    u32 fpsBits = be32(&h[0x10]);
    std::memcpy(&g_movie.fps, &fpsBits, 4);
    g_movie.numFrames = be32(&h[0x14]);
    g_movie.firstFrameSize = be32(&h[0x18]);
    const u32 compInfo = be32(&h[0x20]);
    g_movie.movieDataOffset = be32(&h[0x28]);
    std::vector<u8> c;
    if (!read_at(compInfo, 0x60, c)) return false;
    g_movie.numComponents = be32(&c[0]);
    u32 p = 20;
    for (u32 i = 0; i < g_movie.numComponents && i < 16; ++i) {
        if (c[4 + i] == 0) {  // video
            g_movie.width = be32(&c[p]);
            g_movie.height = be32(&c[p + 4]);
            p += 12;  // THP 1.1 adds a field type word
        } else if (c[4 + i] == 1) {  // audio
            g_movie.hasAudio = true;
            g_movie.audioChannels = be32(&c[p]);
            g_movie.audioRate = be32(&c[p + 4]);
            g_movie.audioTracks = be32(&c[p + 12]);
            p += 16;
        }
    }
    return g_movie.width && g_movie.height && g_movie.numFrames;
}

void rewind_frames() {
    g_movie.nextOffset = g_movie.movieDataOffset;
    g_movie.nextSize = g_movie.firstFrameSize;
    g_movie.frameIndex = 0;
    g_movie.haveFrame = false;
    g_movie.decodedIndex = -1;
}

// Reads the next frame into g_movie.frame and queues its sound.
bool advance_frame() {
    if (g_movie.haveFrame && g_movie.frameIndex + 1 >= g_movie.numFrames) {
        if (!g_movie.loop) return false;
        rewind_frames();
    }
    if (!read_at(g_movie.nextOffset, g_movie.nextSize, g_movie.frame)) return false;
    if (g_movie.haveFrame) ++g_movie.frameIndex;
    g_movie.haveFrame = true;
    g_movie.nextOffset += g_movie.nextSize;
    g_movie.nextSize = be32(&g_movie.frame[0]);

    if (g_movie.hasAudio && g_movie.audioTracks) {
        const u32 videoSize = be32(&g_movie.frame[8]);
        u32 off = 8 + 4 * g_movie.numComponents + videoSize;
        for (u32 t = 0; t < g_movie.track && t + 1 < g_movie.audioTracks; ++t) off += be32(&g_movie.frame[12 + 4 * t]);
        if (off + 80 <= g_movie.frame.size()) {
            const u8* a = &g_movie.frame[off];
            const u32 chanSize = be32(a), samples = be32(a + 4);
            s16 coef[2][16];
            for (int ch = 0; ch < 2; ++ch)
                for (int i = 0; i < 16; ++i) coef[ch][i] = static_cast<s16>(be16(a + 8 + 32 * ch + 2 * i));
            const s16 hist[2][2] = {{static_cast<s16>(be16(a + 72)), static_cast<s16>(be16(a + 74))},
                                    {static_cast<s16>(be16(a + 76)), static_cast<s16>(be16(a + 78))}};
            const u32 chans = g_movie.audioChannels >= 2 ? 2 : 1;
            if (samples && off + 80 + chans * chanSize <= g_movie.frame.size()) {
                std::vector<s16> pcm[2];
                for (u32 ch = 0; ch < chans; ++ch) {
                    pcm[ch].resize(samples);
                    dsp_decode(a + 80 + ch * chanSize, samples, coef[ch], hist[ch][0], hist[ch][1], pcm[ch].data());
                }
                std::vector<s16> stereo(2 * samples);
                for (u32 i = 0; i < samples; ++i) {
                    stereo[2 * i] = pcm[0][i];
                    stereo[2 * i + 1] = pcm[chans - 1][i];
                }
                audio::queue_push(stereo.data(), samples);
            }
        }
    }
    return true;
}

}  // namespace

s32 movie_init() {
    g_movie.state = MOVIE_STOP;
    return 1;
}

s32 movie_open(const char* discPath) {
    movie_close();
    g_movie.file.open(host_disc_path(discPath), std::ios::binary);
    if (!g_movie.file || !parse_header()) {
        log_warn("movie: cannot open %s", discPath);
        g_movie.file.close();
        g_movie.open = false;
        g_movie.state = MOVIE_ERROR;
    } else {
        g_movie.open = true;
    }
    g_openState = 2;
    return 1;
}

s32 movie_open_check() {
    if (g_openState != 2) return 0;
    g_openState = 0;
    return 1;
}

s32 movie_get_video_info(u32* width, u32* height) {
    *width = g_movie.open ? g_movie.width : 640;
    *height = g_movie.open ? g_movie.height : 448;
    return 1;
}

u32 movie_get_audio_info() {
    if (!g_movie.open || g_movie.audioTracks <= 1) return 0;
    return static_cast<u32>(OSGetTick() % g_movie.audioTracks);
}

s32 movie_get_need_memory() { return 0x100; }

s32 movie_set_buffer(u8*) { return 1; }

s32 movie_kick(s32 offset, s32 loop, s32 audioTrack, s32 volume) {
    if (!g_movie.open) {
        g_movie.state = MOVIE_PLAYED;
        return 0;
    }
    g_movie.loop = loop != 0;
    g_movie.track = static_cast<u32>(audioTrack);
    rewind_frames();
    for (s32 i = 0; i < offset && advance_frame(); ++i) {
    }
    g_movie.drawnFrames = 0;
    g_movie.startFrame = g_movie.haveFrame ? g_movie.frameIndex + 1 : 0;
    if (g_movie.hasAudio) {
        // The original plays the sound as two MusyX streams (sndStreamMixParameterEx with
        // volume & 0xFF, pan 0 and 127); hwSetVolume/salCalcVolume map the volume through
        // MusyX's curve, a big-endian f32 table in the DOL data at 0x803D1698.
        const u32 v = (static_cast<u32>(volume) & 0xFF) > 127 ? 127u : (static_cast<u32>(volume) & 0xFF);
        const u32 bits = be32(reinterpret_cast<const u8*>(static_cast<std::uintptr_t>(0x803D1698u + 4u * v)));
        f32 gain = 0.0f;
        std::memcpy(&gain, &bits, sizeof(gain));
        audio::queue_start(g_movie.audioRate, gain);
    }
    g_movie.state = MOVIE_PLAY;
    return 1;
}

s32 movie_get_status() { return g_movie.state; }

s32 movie_stop() {
    audio::queue_stop();
    if (g_movie.state != MOVIE_ERROR) g_movie.state = MOVIE_STOP;
    return 1;
}

s32 movie_close() {
    audio::queue_stop();
    if (g_movie.file.is_open()) g_movie.file.close();
    g_movie.open = false;
    g_movie.haveFrame = false;
    g_movie.decodedIndex = -1;
    g_movie.videoValid = false;
    if (g_movie.state != MOVIE_ERROR) g_movie.state = MOVIE_STOP;
    return 1;
}

s32 movie_write(void*, s32 x, s32 y, s32 w, s32 h) {
    if (!g_movie.open) return -1;
    if (g_movie.state == MOVIE_PLAY) {
        // frame due after this many 59.94 Hz fields
        const u32 due = g_movie.startFrame +
                        static_cast<u32>(static_cast<f64>(g_movie.drawnFrames) * g_movie.fps * 1001.0 / 60000.0);
        ++g_movie.drawnFrames;
        while (!g_movie.haveFrame || g_movie.frameIndex < due) {
            if (!advance_frame()) {
                g_movie.state = MOVIE_PLAYED;
                log_info("movie: finished (%u frames in %u draws)", g_movie.frameIndex + 1, g_movie.drawnFrames);
                break;
            }
        }
    }
    if (!g_movie.haveFrame) return -1;
    if (g_movie.decodedIndex != static_cast<s32>(g_movie.frameIndex)) {
        const u32 videoSize = be32(&g_movie.frame[8]);
        const u32 off = 8 + 4 * g_movie.numComponents;
        int fw = 0, fh = 0;
        g_movie.videoValid = off + videoSize <= g_movie.frame.size() &&
                             jpeg_decode(&g_movie.frame[off], videoSize, g_movie.rgba, fw, fh, true) &&
                             fw == static_cast<int>(g_movie.width) && fh == static_cast<int>(g_movie.height);
        g_movie.decodedIndex = static_cast<s32>(g_movie.frameIndex);
    }
    if (g_movie.videoValid)
        gx_draw_rgba(g_movie.rgba.data(), static_cast<int>(g_movie.width), static_cast<int>(g_movie.height), x, y, w,
                     h);
    return static_cast<s32>(g_movie.frameIndex);
}

void movie_draw_done() {}
