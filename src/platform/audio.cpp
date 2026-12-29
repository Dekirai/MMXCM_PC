#include "platform/audio.h"

#include "common/log.h"
#include "platform/host.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <mutex>
#include <vector>

namespace {
// The GameCube's "32 kHz" DSP output: 54 MHz / 1124 * 2/3 = 32028.47 Hz (the
// sound driver's AI interrupt runs at that rate, snd_manual.cpp salStartAi).
constexpr int kRate = 32028;

struct Queue {
    bool active = false;
    u32 rate = kRate;
    float volume = 1.0f;
    double pos = 0.0;  // fractional position into the front frame
    std::deque<s16> pcm;  // interleaved stereo
};

// A GBA sound (audio::gba_*), or the preview.
struct GbaVoice {
    std::vector<float> pcm;
    double step = 0.0;  // source samples per output frame
    double pos = -1.0;  // < 0: not playing
    float gain = 0.0f;
};

std::mutex g_lock;
Queue g_queue;
GbaVoice g_gba[2];
GbaVoice g_preview;
bool g_paused = false;  // set_paused (under g_lock): only the preview is heard
std::deque<s16> g_output;  // DSP output, interleaved stereo at kRate
SDL_AudioStream* g_out = nullptr;
std::vector<float> g_mix;
float g_gain = 1.0f;   // set_gain
float g_speed = 1.0f;  // set_speed
float g_movieGain = 1.0f;  // set_movie_volume (under g_lock)
// set_speed: the game's sound waiting for the output after a frame (frames at kRate), smoothed
// over about 10 frames (< 0: not followed, the speed is 1), and the playing time it is held near
// (host.cpp measures the speed over about 0.35 s: when the PC falls behind all at once, the sound
// waiting lasts until the speed follows). More than the limit is dropped (output_push).
double g_waiting = -1.0;
constexpr double kWaitingTarget = 0.08;  // seconds
constexpr double kWaitingLimit = 0.2;
// stats (under g_lock): output frames mixed, frames the game's sound did not fill, frames dropped
u64 g_mixed = 0;
u64 g_gaps = 0;
u64 g_dropped = 0;

// --dump-movie-audio: the movie sound as the mixer scales it, a WAV at the movie's own rate.
FILE* g_movieDump = nullptr;

void close_movie_dump() {
    if (!g_movieDump) return;
    const long size = std::ftell(g_movieDump);
    const u32 riff = static_cast<u32>(size - 8), data = static_cast<u32>(size - 44);
    std::fseek(g_movieDump, 4, SEEK_SET);
    std::fwrite(&riff, 4, 1, g_movieDump);
    std::fseek(g_movieDump, 40, SEEK_SET);
    std::fwrite(&data, 4, 1, g_movieDump);
    std::fclose(g_movieDump);
    g_movieDump = nullptr;
}

void open_movie_dump(u32 rate) {
    if (g_movieDump || host_config().dumpMovieAudio.empty()) return;
    if (fopen_s(&g_movieDump, host_config().dumpMovieAudio.c_str(), "wb") || !g_movieDump) return;
    const u32 bytesPerSecond = rate * 4;
    const u8 hdr[44] = {'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 2, 0,
                        static_cast<u8>(rate), static_cast<u8>(rate >> 8), static_cast<u8>(rate >> 16), 0,
                        static_cast<u8>(bytesPerSecond), static_cast<u8>(bytesPerSecond >> 8),
                        static_cast<u8>(bytesPerSecond >> 16), 0, 4, 0, 16, 0, 'd', 'a', 't', 'a', 0, 0, 0, 0};
    std::fwrite(hdr, 1, sizeof(hdr), g_movieDump);
    std::atexit([] {
        std::lock_guard<std::mutex> guard(g_lock);
        close_movie_dump();
    });
}

// (mono on both channels, linearly interpolated)
void mix_voice(GbaVoice& v, float* out, int frames) {
    const size_t n = v.pcm.size();
    for (int i = 0; i < frames && v.pos >= 0.0; ++i) {
        const size_t k = static_cast<size_t>(v.pos);
        if (k + 1 >= n) {
            v.pos = -1.0;
            break;
        }
        const float f = static_cast<float>(v.pos - static_cast<double>(k));
        const float s = (v.pcm[k] + (v.pcm[k + 1] - v.pcm[k]) * f) * v.gain;
        out[2 * i] += s;
        out[2 * i + 1] += s;
        v.pos += v.step;
    }
}

void mix(float* out, int frames) {
    std::fill(out, out + frames * 2, 0.0f);
    std::lock_guard<std::mutex> guard(g_lock);
    mix_voice(g_preview, out, frames);
    if (g_paused) {  // (the device runs for the preview only: the game's sound waits)
        for (int i = 0; i < frames * 2; ++i) out[i] = std::clamp(out[i], -1.0f, 1.0f);
        return;
    }
    {
        const size_t n = std::min<size_t>(static_cast<size_t>(frames) * 2, g_output.size() & ~size_t(1));
        for (size_t i = 0; i < n; ++i) out[i] += g_output[i] / 32768.0f;
        g_output.erase(g_output.begin(), g_output.begin() + static_cast<std::ptrdiff_t>(n));
        g_mixed += static_cast<u64>(frames);
        g_gaps += static_cast<u64>(frames) - n / 2;
    }
    if (g_queue.active) {
        const double step = static_cast<double>(g_queue.rate) / kRate;
        const float vol = g_queue.volume * g_movieGain;
        for (int i = 0; i < frames && g_queue.pcm.size() >= 4; ++i) {
            // interpolate between the two front frames: the original fed the
            // sound to MusyX streams, i.e. through the DSP's sample rate
            // converter, instead of picking every 1.5th sample
            const float f = static_cast<float>(g_queue.pos);
            out[2 * i] += (g_queue.pcm[0] + (g_queue.pcm[2] - g_queue.pcm[0]) * f) / 32768.0f * vol;
            out[2 * i + 1] += (g_queue.pcm[1] + (g_queue.pcm[3] - g_queue.pcm[1]) * f) / 32768.0f * vol;
            g_queue.pos += step;
            while (g_queue.pos >= 1.0 && g_queue.pcm.size() >= 2) {
                g_queue.pcm.pop_front();
                g_queue.pcm.pop_front();
                g_queue.pos -= 1.0;
            }
        }
    }
    for (GbaVoice& v : g_gba) mix_voice(v, out, frames);
    for (int i = 0; i < frames * 2; ++i) out[i] = std::clamp(out[i], -1.0f, 1.0f);
}

void SDLCALL feed(void*, SDL_AudioStream* stream, int additional, int) {
    const int frames = additional / static_cast<int>(2 * sizeof(float));
    if (frames <= 0) return;
    if (static_cast<int>(g_mix.size()) < frames * 2) g_mix.resize(frames * 2);
    mix(g_mix.data(), frames);
    SDL_PutAudioStreamData(stream, g_mix.data(), frames * 2 * static_cast<int>(sizeof(float)));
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

namespace audio {

void init() {
    SDL_AudioSpec spec{SDL_AUDIO_F32, 2, kRate};
    g_out = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, feed, nullptr);
    if (!g_out) {
        log_warn("audio: no output device (%s)", SDL_GetError());
        return;
    }
    SDL_ResumeAudioStreamDevice(g_out);
    if (host_config().nullAudio) {
        SDL_AudioSpec device{};
        int frames = 0;
        SDL_GetAudioDeviceFormat(SDL_GetAudioStreamDevice(g_out), &device, &frames);
        log_info("audio: --null-audio: SDL driver %s, %d Hz, %d frames a period", SDL_GetCurrentAudioDriver(),
                 device.freq, frames);
    }
}

void shutdown() {
    if (g_out) SDL_DestroyAudioStream(g_out);
    g_out = nullptr;
}

bool active() { return g_out != nullptr; }

void set_gain(float gain) {
    // (applied on the output stream: --dump-audio records before it)
    if (!g_out || gain == g_gain) return;
    g_gain = gain;
    if (!SDL_SetAudioStreamGain(g_out, gain)) log_warn("audio: cannot set the volume: %s", SDL_GetError());
}

void set_speed(float wanted, float reached, bool atOnce) {
    if (!g_out) return;
    float ratio = 1.0f;
    double waiting = 0.0;
    if (wanted > 1.0f || g_speed > 1.0f) {
        std::lock_guard<std::mutex> guard(g_lock);
        waiting = static_cast<double>(g_output.size() / 2);
    }
    if (wanted > 1.0f) {
        g_waiting = g_waiting < 0.0 ? waiting : g_waiting + (waiting - g_waiting) * 0.1;
        // up to 5 % faster while more than 80 ms of playing waits, up to 5 % slower while less does
        // (so a start from the field rate, while the measured speed rises, and an output device
        // whose clock runs a little slow drop no blocks; never below the speed 1)
        const double target = kWaitingTarget * kRate * std::max(g_speed, 1.0f);
        const double nudge = 0.05 * std::clamp((g_waiting - target) / target, -1.0, 1.0);
        ratio = std::max(1.0f, static_cast<float>(std::clamp(reached, 1.0f, wanted) * (1.0 + nudge)));
    } else {
        g_waiting = -1.0;
        // (back at the original speed: the sound made before plays out at its own speed, down to 20 ms
        // and what the output takes until the next frame asks again)
        if (g_speed > 1.0f && !atOnce && waiting > 0.02 * kRate + g_speed * kRate / 60) return;
    }
    // (changes below 0.2 % wait: no call every frame)
    if (ratio == g_speed || (ratio != 1.0f && std::fabs(ratio - g_speed) < 0.002f)) return;
    g_speed = ratio;
    if (!SDL_SetAudioStreamFrequencyRatio(g_out, ratio)) log_warn("audio: cannot set the speed: %s", SDL_GetError());
}

Stats stats() {
    Stats s;
    s.waiting = static_cast<float>(std::max(g_waiting, 0.0));
    s.speed = g_speed;
    std::lock_guard<std::mutex> guard(g_lock);
    s.mixed = g_mixed;
    s.gaps = g_gaps;
    s.dropped = g_dropped;
    return s;
}

void set_paused(bool paused) {
    // the device stops pulling: the buffered game sound and the movie queue resume where they were
    if (!g_out) return;
    if (paused) SDL_PauseAudioStreamDevice(g_out);
    {
        std::lock_guard<std::mutex> guard(g_lock);
        g_paused = paused;
    }
    if (!paused) SDL_ResumeAudioStreamDevice(g_out);
}

void preview(const std::vector<s16>& pcm, u32 rate, float gain) {
    if (!g_out) return;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        g_preview.pcm.resize(pcm.size());
        for (size_t i = 0; i < pcm.size(); ++i) g_preview.pcm[i] = pcm[i] / 32768.0f;
        g_preview.step = static_cast<double>(rate) / kRate;
        g_preview.gain = gain;
        g_preview.pos = 0.0;
    }
    SDL_ResumeAudioStreamDevice(g_out);  // (paused: until set_paused(false) it plays this and silence)
}

void output_push(const s16* stereo, u32 frames) {
    static FILE* dump = nullptr;
    static bool dumpChecked = false;
    if (!dumpChecked) {
        dumpChecked = true;
        if (!host_config().dumpAudio.empty()) {
            fopen_s(&dump, host_config().dumpAudio.c_str(), "wb");
            if (dump) {
                // RIFF header; sizes are patched when the process ends
                const u8 hdr[44] = {'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0,
                                    1, 0, 2, 0, 0x00, 0x7D, 0, 0, 0x00, 0xF4, 0x01, 0, 4, 0, 16, 0, 'd', 'a', 't', 'a',
                                    0, 0, 0, 0};
                std::fwrite(hdr, 1, sizeof(hdr), dump);
                std::atexit([] {
                    const long size = std::ftell(dump);
                    const u32 riff = static_cast<u32>(size - 8), data = static_cast<u32>(size - 44);
                    std::fseek(dump, 4, SEEK_SET);
                    std::fwrite(&riff, 4, 1, dump);
                    std::fseek(dump, 40, SEEK_SET);
                    std::fwrite(&data, 4, 1, dump);
                    std::fclose(dump);
                });
            }
        }
    }
    if (dump) std::fwrite(stereo, sizeof(s16), 2 * frames, dump);
    std::lock_guard<std::mutex> guard(g_lock);
    if (!g_out) return;
    // more than 100 ms of playing ahead (fast-forward): drop. While the output follows a higher speed
    // (set_speed) it is kWaitingLimit, in which it plays g_speed times as many frames
    const size_t limit = g_speed > 1.0f ? static_cast<size_t>(kWaitingLimit * kRate * g_speed) : static_cast<size_t>(kRate / 10);
    if (g_output.size() / 2 > limit) {
        g_dropped += frames;
        return;
    }
    g_output.insert(g_output.end(), stereo, stereo + 2 * frames);
}

void queue_start(u32 rate, float volume) {
    std::lock_guard<std::mutex> guard(g_lock);
    g_queue = Queue{};
    g_queue.active = true;
    g_queue.rate = rate ? rate : kRate;
    g_queue.volume = volume;
    open_movie_dump(g_queue.rate);
}

void queue_push(const s16* stereo, u32 frames) {
    std::lock_guard<std::mutex> guard(g_lock);
    if (!g_queue.active) return;
    if (g_movieDump) {
        const float vol = g_queue.volume * g_movieGain;
        for (u32 i = 0; i < 2 * frames; ++i) {
            const s16 s = static_cast<s16>(std::clamp(std::lrint(stereo[i] * vol), -32768L, 32767L));
            std::fwrite(&s, sizeof(s), 1, g_movieDump);
        }
    }
    // keep at most two seconds queued (e.g. while fast-forwarding)
    if (g_queue.pcm.size() / 2 > g_queue.rate * 2) return;
    g_queue.pcm.insert(g_queue.pcm.end(), stereo, stereo + 2 * frames);
}

void queue_stop() {
    std::lock_guard<std::mutex> guard(g_lock);
    g_queue = Queue{};
}

void set_movie_volume(int percent) {
    const float v = std::clamp(percent, 0, 100) / 100.0f;
    std::lock_guard<std::mutex> guard(g_lock);
    g_movieGain = v * v;
}

void gba_sample(int voice, const s8* pcm, u32 samples, u32 rate) {
    if (voice < 0 || voice > 1) return;
    std::lock_guard<std::mutex> guard(g_lock);
    GbaVoice& v = g_gba[voice];
    v.pcm.resize(samples);
    for (u32 i = 0; i < samples; ++i) v.pcm[i] = pcm[i] / 128.0f;
    v.step = static_cast<double>(rate) / kRate;
    v.pos = -1.0;
}

void gba_play(int voice, float gain) {
    if (voice < 0 || voice > 1) return;
    std::lock_guard<std::mutex> guard(g_lock);
    g_gba[voice].pos = 0.0;
    g_gba[voice].gain = gain;
}

void gba_gain(int voice, float gain) {
    if (voice < 0 || voice > 1) return;
    std::lock_guard<std::mutex> guard(g_lock);
    g_gba[voice].gain = gain;
}

void gba_stop() {
    std::lock_guard<std::mutex> guard(g_lock);
    for (GbaVoice& v : g_gba) v.pos = -1.0;
}

}  // namespace audio
