#include "platform/audio.h"

#include "common/log.h"
#include "platform/host.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <deque>
#include <fstream>
#include <memory>
#include <mutex>
#include <vector>

namespace {
constexpr int kRate = 32000;  // the GameCube DSP output rate
constexpr int kVoices = 48;

u16 be16(const u8* p) { return static_cast<u16>((p[0] << 8) | p[1]); }
u32 be32(const u8* p) { return (static_cast<u32>(p[0]) << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }

u32 nibble_to_sample(u32 nibble) { return (nibble / 16) * 14 + (nibble % 16 >= 2 ? nibble % 16 - 2 : 0); }

struct Channel {
    std::vector<s16> pcm;
};

struct Stream {
    std::vector<Channel> ch;  // 1 or 2
    DspInfo info;
    bool loaded = false;
    bool playing = false;
    double pos = 0.0;
    float volume = 1.0f, pan = 0.0f;
    float fade = 1.0f, fadeStep = 0.0f;
};

struct Voice {
    bool active = false;
    const s16* pcm = nullptr;
    u32 samples = 0;
    u32 rate = kRate;
    bool loop = false;
    u32 loopStart = 0;
    double pos = 0.0;
    float volume = 1.0f, pan = 0.0f, pitch = 1.0f;
};

struct Queue {
    bool active = false;
    u32 rate = kRate;
    float volume = 1.0f;
    double pos = 0.0;  // fractional position into the front frame
    std::deque<s16> pcm;  // interleaved stereo
};

std::mutex g_lock;
Queue g_queue;
Stream g_streams[audio::kStreamSlots];
Voice g_voices[kVoices];
float g_musicVol = 1.0f, g_seVol = 1.0f;
SDL_AudioStream* g_out = nullptr;
std::vector<float> g_mix;

void gains(float volume, float pan, float* l, float* r) {
    const float p = std::clamp(pan, -1.0f, 1.0f);
    *l = volume * (p > 0.0f ? 1.0f - p : 1.0f);
    *r = volume * (p < 0.0f ? 1.0f + p : 1.0f);
}

void mix(float* out, int frames) {
    std::fill(out, out + frames * 2, 0.0f);
    std::lock_guard<std::mutex> guard(g_lock);
    for (Stream& s : g_streams) {
        if (!s.playing || s.ch.empty()) continue;
        const double step = static_cast<double>(s.info.sampleRate) / kRate;
        const u32 n = static_cast<u32>(s.ch[0].pcm.size());
        for (int i = 0; i < frames; ++i) {
            u32 idx = static_cast<u32>(s.pos);
            if (idx >= n || (s.info.loop && idx > s.info.loopEnd)) {
                if (!s.info.loop) {
                    s.playing = false;
                    break;
                }
                s.pos = s.info.loopStart + (s.pos - (s.info.loopEnd + 1));
                idx = static_cast<u32>(s.pos);
                if (idx >= n) idx = s.info.loopStart;
            }
            float l, r;
            gains(s.volume * s.fade * g_musicVol, s.pan, &l, &r);
            const float a = s.ch[0].pcm[idx] / 32768.0f;
            const float b = s.ch.size() > 1 ? s.ch[1].pcm[std::min<u32>(idx, static_cast<u32>(s.ch[1].pcm.size()) - 1)] /
                                                  32768.0f
                                            : a;
            out[2 * i] += a * l;
            out[2 * i + 1] += b * r;
            s.pos += step;
            if (s.fadeStep != 0.0f) {
                s.fade -= s.fadeStep;
                if (s.fade <= 0.0f) {
                    s.fade = 0.0f;
                    s.fadeStep = 0.0f;
                    s.playing = false;
                    break;
                }
            }
        }
    }
    if (g_queue.active) {
        const double step = static_cast<double>(g_queue.rate) / kRate;
        const float vol = g_queue.volume * g_musicVol;
        for (int i = 0; i < frames && g_queue.pcm.size() >= 2; ++i) {
            out[2 * i] += g_queue.pcm[0] / 32768.0f * vol;
            out[2 * i + 1] += g_queue.pcm[1] / 32768.0f * vol;
            g_queue.pos += step;
            while (g_queue.pos >= 1.0 && g_queue.pcm.size() >= 2) {
                g_queue.pcm.pop_front();
                g_queue.pcm.pop_front();
                g_queue.pos -= 1.0;
            }
        }
    }
    for (Voice& v : g_voices) {
        if (!v.active) continue;
        const double step = static_cast<double>(v.rate) / kRate * v.pitch;
        float l, r;
        gains(v.volume * g_seVol, v.pan, &l, &r);
        for (int i = 0; i < frames; ++i) {
            u32 idx = static_cast<u32>(v.pos);
            if (idx >= v.samples) {
                if (!v.loop || v.loopStart >= v.samples) {
                    v.active = false;
                    break;
                }
                v.pos = v.loopStart + (v.pos - v.samples);
                idx = static_cast<u32>(v.pos);
            }
            const float a = v.pcm[idx] / 32768.0f;
            out[2 * i] += a * l;
            out[2 * i + 1] += a * r;
            v.pos += step;
        }
    }
    for (int i = 0; i < frames * 2; ++i) out[i] = std::clamp(out[i], -1.0f, 1.0f);
}

void SDLCALL feed(void*, SDL_AudioStream* stream, int additional, int) {
    const int frames = additional / static_cast<int>(2 * sizeof(float));
    if (frames <= 0) return;
    if (static_cast<int>(g_mix.size()) < frames * 2) g_mix.resize(frames * 2);
    mix(g_mix.data(), frames);
    SDL_PutAudioStreamData(stream, g_mix.data(), frames * 2 * static_cast<int>(sizeof(float)));
}

bool read_disc_file(const char* name, std::vector<u8>* out) {
    auto path = host_disc_path(name);
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    out->assign(std::istreambuf_iterator<char>(in), {});
    return true;
}
}  // namespace

void dsp_decode(const u8* frames, u32 numSamples, const s16 coef[16], s16 hist1, s16 hist2, s16* out) {
    s32 h1 = hist1, h2 = hist2;
    u32 done = 0;
    while (done < numSamples) {
        const u8 header = *frames++;
        const s32 scale = 1 << (header & 0xF);
        const s32 c1 = coef[2 * (header >> 4)], c2 = coef[2 * (header >> 4) + 1];
        for (int i = 0; i < 14 && done < numSamples; ++i) {
            const u8 byte = frames[i / 2];
            s32 nib = (i & 1) ? (byte & 0xF) : (byte >> 4);
            if (nib >= 8) nib -= 16;
            s32 s = ((nib * scale) << 11) + c1 * h1 + c2 * h2 + 1024;
            s >>= 11;
            s = std::clamp(s, -32768, 32767);
            out[done++] = static_cast<s16>(s);
            h2 = h1;
            h1 = s;
        }
        frames += 7;
    }
}

bool dsp_decode_file(const u8* file, size_t size, DspInfo* info, s16** pcmOut) {
    if (size < 0x60) return false;
    info->numSamples = be32(file);
    info->sampleRate = be32(file + 8);
    info->loop = be16(file + 12) != 0;
    info->loopStart = nibble_to_sample(be32(file + 16));
    info->loopEnd = nibble_to_sample(be32(file + 20));
    if (info->numSamples == 0 || info->sampleRate == 0) return false;
    // Some files end inside their last frame: decode what is there.
    const u32 availFrames = static_cast<u32>((size - 0x60 + 7) / 8);
    if (info->numSamples > availFrames * 14) info->numSamples = availFrames * 14;
    std::vector<u8> padded;
    if (0x60 + static_cast<size_t>((info->numSamples + 13) / 14) * 8 > size) {
        padded.assign(file, file + size);
        padded.resize(0x60 + static_cast<size_t>((info->numSamples + 13) / 14) * 8, 0);
        file = padded.data();
    }
    s16 coef[16];
    for (int i = 0; i < 16; ++i) coef[i] = static_cast<s16>(be16(file + 0x1C + 2 * i));
    *pcmOut = new s16[info->numSamples];
    dsp_decode(file + 0x60, info->numSamples, coef, static_cast<s16>(be16(file + 0x40)),
               static_cast<s16>(be16(file + 0x42)), *pcmOut);
    if (info->loopEnd >= info->numSamples) info->loopEnd = info->numSamples - 1;
    return true;
}

namespace audio {

void init() {
    SDL_AudioSpec spec{SDL_AUDIO_F32, 2, kRate};
    g_out = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, feed, nullptr);
    if (!g_out) {
        log_warn("audio: no output device (%s)", SDL_GetError());
        return;
    }
    SDL_ResumeAudioStreamDevice(g_out);
}

void shutdown() {
    if (g_out) SDL_DestroyAudioStream(g_out);
    g_out = nullptr;
}

bool stream_load(int slot, const char* nameL, const char* nameR) {
    if (slot < 0 || slot >= kStreamSlots) return false;
    Stream fresh;
    for (const char* name : {nameL, nameR}) {
        if (!name) continue;
        std::vector<u8> file;
        if (!read_disc_file(name, &file)) {
            log_warn("audio: missing stream %s", name);
            return false;
        }
        s16* pcm = nullptr;
        DspInfo info;
        if (!dsp_decode_file(file.data(), file.size(), &info, &pcm)) {
            log_warn("audio: bad DSP file %s", name);
            return false;
        }
        Channel c;
        c.pcm.assign(pcm, pcm + info.numSamples);
        delete[] pcm;
        fresh.ch.push_back(std::move(c));
        if (fresh.ch.size() == 1) fresh.info = info;
    }
    fresh.loaded = !fresh.ch.empty();
    std::lock_guard<std::mutex> guard(g_lock);
    g_streams[slot] = std::move(fresh);
    return g_streams[slot].loaded;
}

void stream_play(int slot) {
    std::lock_guard<std::mutex> guard(g_lock);
    Stream& s = g_streams[slot];
    if (!s.loaded) return;
    s.pos = 0.0;
    s.fade = 1.0f;
    s.fadeStep = 0.0f;
    s.playing = true;
}

void stream_stop(int slot) {
    std::lock_guard<std::mutex> guard(g_lock);
    g_streams[slot] = Stream{};
}

void stream_set_volume(int slot, float volume, float pan) {
    std::lock_guard<std::mutex> guard(g_lock);
    g_streams[slot].volume = volume;
    g_streams[slot].pan = pan;
}

void stream_fade_out(int slot, int ms) {
    std::lock_guard<std::mutex> guard(g_lock);
    Stream& s = g_streams[slot];
    if (!s.playing) return;
    s.fadeStep = ms > 0 ? 1.0f / (kRate * ms / 1000.0f) : 1.0f;
}

bool stream_loaded(int slot) {
    std::lock_guard<std::mutex> guard(g_lock);
    return g_streams[slot].loaded;
}

bool stream_playing(int slot) {
    std::lock_guard<std::mutex> guard(g_lock);
    return g_streams[slot].playing;
}

int voice_play(const s16* pcm, u32 samples, u32 rate, bool loop, u32 loopStart, float volume, float pan, float pitch) {
    std::lock_guard<std::mutex> guard(g_lock);
    for (int i = 0; i < kVoices; ++i) {
        Voice& v = g_voices[i];
        if (v.active) continue;
        v = Voice{true, pcm, samples, rate, loop, loopStart, 0.0, volume, pan, pitch};
        return i;
    }
    return -1;
}

void voice_stop(int voice) {
    if (voice < 0 || voice >= kVoices) return;
    std::lock_guard<std::mutex> guard(g_lock);
    g_voices[voice].active = false;
}

void voice_set(int voice, float volume, float pan, float pitch) {
    if (voice < 0 || voice >= kVoices) return;
    std::lock_guard<std::mutex> guard(g_lock);
    g_voices[voice].volume = volume;
    g_voices[voice].pan = pan;
    g_voices[voice].pitch = pitch;
}

bool voice_playing(int voice) {
    if (voice < 0 || voice >= kVoices) return false;
    std::lock_guard<std::mutex> guard(g_lock);
    return g_voices[voice].active;
}

void queue_start(u32 rate, float volume) {
    std::lock_guard<std::mutex> guard(g_lock);
    g_queue = Queue{};
    g_queue.active = true;
    g_queue.rate = rate ? rate : kRate;
    g_queue.volume = volume;
}

void queue_push(const s16* stereo, u32 frames) {
    std::lock_guard<std::mutex> guard(g_lock);
    if (!g_queue.active) return;
    // keep at most two seconds queued (e.g. while fast-forwarding)
    if (g_queue.pcm.size() / 2 > g_queue.rate * 2) return;
    g_queue.pcm.insert(g_queue.pcm.end(), stereo, stereo + 2 * frames);
}

void queue_stop() {
    std::lock_guard<std::mutex> guard(g_lock);
    g_queue = Queue{};
}

u32 queue_buffered() {
    std::lock_guard<std::mutex> guard(g_lock);
    return static_cast<u32>(g_queue.pcm.size() / 2);
}

void set_master(float music, float effects) {
    std::lock_guard<std::mutex> guard(g_lock);
    g_musicVol = music;
    g_seVol = effects;
}

}  // namespace audio
