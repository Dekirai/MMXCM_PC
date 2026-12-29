// AX microcode emulation. One command list mixes 5 ms (160 samples at
// 32 kHz) into nine 32-bit buffers (main, aux A, aux B; left, right,
// surround each), runs the voice parameter blocks and writes the result
// for the audio interface. Main memory is read through mem<> (the sound heap
// keeps the console's byte order), sample data comes from ARAM.
#include "platform/dsp_ax.h"

#include "game/memory.h"
#include "platform/sdk/dolphin.h"

#include <algorithm>
#include <cstring>

namespace {

constexpr int kSamples = 160;  // per frame
constexpr int kPerMs = 32;

enum Buffer { MAIN_L, MAIN_R, MAIN_S, AUXA_L, AUXA_R, AUXA_S, AUXB_L, AUXB_R, AUXB_S, NUM_BUFFERS };
s32 g_buf[NUM_BUFFERS][kSamples];

// Parameter block word indices (PB is 0xC4 bytes of big-endian u16).
enum PbWord {
    PB_NEXT_HI = 0,
    PB_NEXT_LO = 1,
    PB_SRC_TYPE = 4,
    PB_COEF_SELECT = 5,
    PB_MIXER_CONTROL = 6,
    PB_RUNNING = 7,
    PB_IS_STREAM = 8,
    PB_MIX = 9,  // 18 words: volume/delta pairs
    PB_ITD_ON = 27,
    PB_UPDATES = 34,  // num_updates[5]
    PB_UPDATE_HI = 39,
    PB_UPDATE_LO = 40,
    PB_DPOP = 41,
    PB_VOL = 50,
    PB_VOL_DELTA = 51,
    PB_LOOPING = 55,
    PB_FORMAT = 56,
    PB_LOOP_HI = 57,
    PB_LOOP_LO = 58,
    PB_END_HI = 59,
    PB_END_LO = 60,
    PB_CUR_HI = 61,
    PB_CUR_LO = 62,
    PB_COEFS = 63,  // a[8][2]
    PB_GAIN = 79,
    PB_PRED_SCALE = 80,
    PB_YN1 = 81,
    PB_YN2 = 82,
    PB_RATIO_HI = 83,
    PB_RATIO_LO = 84,
    PB_FRAC = 85,
    PB_LAST = 86,  // last_samples[4]
    PB_LOOP_PRED_SCALE = 90,
    PB_LOOP_YN1 = 91,
    PB_LOOP_YN2 = 92,
    PB_LPF_ON = 93,
    PB_LPF_YN1 = 94,
    PB_LPF_A0 = 95,
    PB_LPF_B0 = 96,
    PB_LOOP_COUNT = 97,
    PB_WORDS = kAxPbWords
};

// Mixer: (volume word, delta word) per destination, the enable bit and the
// ramp bit in mixer_control.
struct MixTarget {
    int buffer, volWord, enable, ramp;
};
constexpr MixTarget kMix[] = {
    {MAIN_L, PB_MIX + 0, 0x0001, 0x0008},  {MAIN_R, PB_MIX + 2, 0x0002, 0x0008},
    {AUXA_L, PB_MIX + 4, 0x0010, 0x0040},  {AUXA_R, PB_MIX + 6, 0x0020, 0x0040},
    {AUXB_L, PB_MIX + 8, 0x0200, 0x0800},  {AUXB_R, PB_MIX + 10, 0x0400, 0x0800},
    {AUXB_S, PB_MIX + 12, 0x1000, 0x2000}, {MAIN_S, PB_MIX + 14, 0x0004, 0x0008},
    {AUXA_S, PB_MIX + 16, 0x0080, 0x0100},
};

u32 hilo(const u16* pb, int hi) { return (static_cast<u32>(pb[hi]) << 16) | pb[hi + 1]; }
void set_hilo(u16* pb, int hi, u32 v) {
    pb[hi] = static_cast<u16>(v >> 16);
    pb[hi + 1] = static_cast<u16>(v);
}

u8 aram8(u32 offset) { return offset < ARGetSize() ? aram_base()[offset] : 0; }

// Reads the sample at the current address and advances (the accelerator).
s16 next_sample(u16* pb) {
    if (!pb[PB_RUNNING]) return 0;
    u32 cur = hilo(pb, PB_CUR_HI);
    const u32 format = pb[PB_FORMAT];
    s32 value;
    if (format == 0) {  // ADPCM, nibble addresses
        if ((cur & 15) == 0) {
            pb[PB_PRED_SCALE] = aram8(cur >> 1);
            cur += 2;
        }
        s32 nib = aram8(cur >> 1);
        nib = (cur & 1) ? (nib & 15) : (nib >> 4);
        if (nib >= 8) nib -= 16;
        const int idx = (pb[PB_PRED_SCALE] >> 4) & 7;
        const s32 c1 = static_cast<s16>(pb[PB_COEFS + 2 * idx]), c2 = static_cast<s16>(pb[PB_COEFS + 2 * idx + 1]);
        const s32 yn1 = static_cast<s16>(pb[PB_YN1]), yn2 = static_cast<s16>(pb[PB_YN2]);
        s32 v = ((nib << (pb[PB_PRED_SCALE] & 15)) << 11) + c1 * yn1 + c2 * yn2;
        v = std::clamp((v + 1024) >> 11, -32768, 32767);
        pb[PB_YN2] = static_cast<u16>(yn1);
        pb[PB_YN1] = static_cast<u16>(v);
        value = v;
    } else if (format == 10) {  // PCM16, sample addresses
        value = static_cast<s16>((aram8(cur * 2) << 8) | aram8(cur * 2 + 1));
    } else {  // PCM8
        value = static_cast<s8>(aram8(cur)) << 8;
    }
    if (cur == hilo(pb, PB_END_HI)) {
        if (pb[PB_LOOPING]) {
            cur = hilo(pb, PB_LOOP_HI);
            if (format == 0) {
                // the loop's predictor/scale always applies (loop addresses lie
                // behind a frame header); only a stream keeps its history
                pb[PB_PRED_SCALE] = pb[PB_LOOP_PRED_SCALE];
                if (!pb[PB_IS_STREAM]) {
                    pb[PB_YN1] = pb[PB_LOOP_YN1];
                    pb[PB_YN2] = pb[PB_LOOP_YN2];
                }
            }
            ++pb[PB_LOOP_COUNT];
        } else {
            pb[PB_RUNNING] = 0;
        }
    } else {
        ++cur;
    }
    set_hilo(pb, PB_CUR_HI, cur);
    return static_cast<s16>(value);
}

// ax_set_voice_options for the next command list (none: the original mix).
constexpr int kMaxOptions = 256;
AxVoiceOption g_options[kMaxOptions];
int g_optionCount = 0;
AxTap g_taps[2];

const AxVoiceOption* find_option(u32 pbAddr) {
    for (int i = 0; i < g_optionCount; ++i)
        if (g_options[i].pb == pbAddr) return &g_options[i];
    return nullptr;
}

// A voice's volume on the main left (bus 0) or right (bus 1) bus right now: envelope times mixer.
float main_volume(const u16* pb, int bus) {
    const MixTarget& m = kMix[bus];  // MAIN_L, MAIN_R
    if (!(pb[PB_MIXER_CONTROL] & m.enable)) return 0.0f;
    return static_cast<float>(pb[PB_VOL]) / 32768.0f * (static_cast<float>(pb[m.volWord]) / 32768.0f);
}

// One millisecond of a voice into the mix buffers at `offset`; `gain` (Q15) scales its samples
// before the mixer (the port's volume options; 0x8000 leaves them as they are), `sound` plays
// instead of them (null: none).
void process_ms(u16* pb, int offset, u16 gain, AxSound* sound = nullptr) {
    s32 out[kPerMs];
    // sample rate conversion over the last four input samples
    const u32 ratio = hilo(pb, PB_RATIO_HI);
    u32 frac = pb[PB_FRAC];
    s16 h[4];
    for (int i = 0; i < 4; ++i) h[i] = static_cast<s16>(pb[PB_LAST + i]);
    for (int i = 0; i < kPerMs; ++i) {
        if (pb[PB_SRC_TYPE] == 2) {
            out[i] = h[3];
        } else {
            out[i] = h[2] + (((h[3] - h[2]) * static_cast<s32>(frac >> 1)) >> 15);
        }
        frac += ratio;
        while (frac >= 0x10000) {
            h[0] = h[1];
            h[1] = h[2];
            h[2] = h[3];
            h[3] = next_sample(pb);
            frac -= 0x10000;
        }
    }
    pb[PB_FRAC] = static_cast<u16>(frac);
    for (int i = 0; i < 4; ++i) pb[PB_LAST + i] = static_cast<u16>(h[i]);

    // a sound pack's file (the voice's own samples went on above)
    if (sound) {
        const std::vector<s16>& file = *sound->pcm;
        for (int i = 0; i < kPerMs; ++i) {
            if (sound->loop && sound->pos >= file.size()) sound->pos = 0;
            out[i] = sound->pos < file.size() ? file[sound->pos++] : 0;
        }
    }

    // volume envelope
    s32 vol = static_cast<s16>(pb[PB_VOL]) & 0xFFFF;
    const s32 delta = static_cast<s16>(pb[PB_VOL_DELTA]);
    for (int i = 0; i < kPerMs; ++i) {
        out[i] = std::clamp((out[i] * (vol & 0xFFFF)) >> 15, -32768, 32767);
        vol += delta;
    }
    pb[PB_VOL] = static_cast<u16>(vol);

    // the port's music, sound effect or voice volume
    if (gain != 0x8000)
        for (int i = 0; i < kPerMs; ++i) out[i] = (out[i] * static_cast<s32>(gain)) >> 15;

    // one-pole low pass
    if (pb[PB_LPF_ON]) {
        s32 y = static_cast<s16>(pb[PB_LPF_YN1]);
        const s32 a0 = pb[PB_LPF_A0], b0 = static_cast<s16>(pb[PB_LPF_B0]);
        for (int i = 0; i < kPerMs; ++i) out[i] = y = std::clamp((a0 * out[i] + b0 * y) >> 15, -32768, 32767);
        pb[PB_LPF_YN1] = static_cast<u16>(y);
    }

    // mixing
    const u16 ctrl = pb[PB_MIXER_CONTROL];
    for (const MixTarget& m : kMix) {
        if (!(ctrl & m.enable)) continue;
        s32 v = pb[m.volWord];
        const s32 d = (ctrl & m.ramp) ? static_cast<s16>(pb[m.volWord + 1]) : 0;
        s32* dst = &g_buf[m.buffer][offset];
        s32 last = 0;
        for (int i = 0; i < kPerMs; ++i) {
            last = std::clamp((out[i] * (v & 0xFFFF)) >> 15, -32768, 32767);
            dst[i] += last;
            v += d;
        }
        pb[m.volWord] = static_cast<u16>(v);
        // depop: the last sample mixed to this bus; PB order main/auxA/auxB
        // for L, then R, then S (MusyX's HandleDepopVoice fades it out)
        pb[PB_DPOP + (m.buffer % 3) * 3 + m.buffer / 3] = static_cast<u16>(last);
    }
}

// A sound pack's file that plays on after the game's sample (ax_end_tails).
struct Tail {
    u16 pb[PB_WORDS];  // the voice's block at its end, its volumes held
    AxSound sound;
    int studio = 0;    // the studio whose buffers it goes to (its number in the command list)
    int fade = 0;      // milliseconds until it is gone (0: it plays on)
};
std::vector<Tail> g_tails;
u16 g_tailGain = 0x8000;
int g_studio = 0;            // the studio of the command list being run ...
bool g_tailsMixed = false;   // ... and whether its tails are in

void fade_tail(Tail& t) {
    if (t.fade) return;
    t.fade = kSamples / kPerMs;
    t.pb[PB_VOL_DELTA] = static_cast<u16>(-(t.pb[PB_VOL] / kSamples));
}

// One millisecond of a tail; false once it is over.
bool tail_ms(Tail& t, int offset) {
    process_ms(t.pb, offset, g_tailGain, &t.sound);
    return !(t.fade && --t.fade == 0) && t.sound.pos < t.sound.pcm->size();
}

// The voice's own sample is over in millisecond `ms` and the file is not: it plays on.
void start_tail(u16* pb, AxSound& sound, int ms) {
    Tail t;
    std::copy(pb, pb + PB_WORDS, t.pb);
    t.pb[PB_VOL_DELTA] = 0;
    for (const MixTarget& m : kMix) t.pb[PB_MIXER_CONTROL] &= static_cast<u16>(~m.ramp);
    t.sound = std::move(sound);
    t.studio = g_studio;
    sound = AxSound{};
    // (the game fades a voice's last sample out where its samples end; here they go on)
    for (int i = 0; i < 9; ++i) pb[PB_DPOP + i] = 0;
    if (t.sound.released) fade_tail(t);
    for (++ms; ms < kSamples / kPerMs; ++ms)
        if (!tail_ms(t, ms * kPerMs)) return;
    g_tails.push_back(std::move(t));
}

// The tails of the current studio, 5 ms, before its first command that uses its buffers.
void mix_tails() {
    if (g_tailsMixed) return;
    g_tailsMixed = true;
    for (size_t i = 0; i < g_tails.size();) {
        Tail& t = g_tails[i];
        bool on = true;
        if (t.studio == g_studio)
            for (int ms = 0; on && ms < kSamples / kPerMs; ++ms) on = tail_ms(t, ms * kPerMs);
        if (on) ++i;
        else g_tails.erase(g_tails.begin() + static_cast<std::ptrdiff_t>(i));
    }
}

void process_pb_list(u32 pbAddr) {
    u16 pb[PB_WORDS];
    for (int guard = 0; pbAddr && guard < 256; ++guard) {
        for (int i = 0; i < PB_WORDS; ++i) pb[i] = mem<u16>(pbAddr + 2 * i);
        const AxVoiceOption* option = g_optionCount ? find_option(pbAddr) : nullptr;
        const u16 gain = option ? option->gain : 0x8000;
        AxTap* tap = option && option->tap >= 0 && option->tap < 2 ? &g_taps[option->tap] : nullptr;
        AxSound* sound = option && option->sound && option->sound->pcm ? option->sound : nullptr;
        u32 upd = hilo(pb, PB_UPDATE_HI);
        for (int ms = 0; ms < 5; ++ms) {
            for (u32 n = pb[PB_UPDATES + ms]; n; --n, upd += 4) {
                const u16 idx = mem<u16>(upd), value = mem<u16>(upd + 2);
                if (idx < PB_WORDS) pb[idx] = value;
            }
            if (tap && ms == 0)
                for (int bus = 0; bus < 2; ++bus) tap->start[bus] = pb[PB_RUNNING] ? main_volume(pb, bus) : 0.0f;
            if (pb[PB_RUNNING]) {
                process_ms(pb, ms * kPerMs, gain, sound);
                if (tap) tap->running = true;
                if (sound && !pb[PB_RUNNING]) {
                    if (sound->pos < sound->pcm->size()) start_tail(pb, *sound, ms);
                    sound = nullptr;
                }
            }
        }
        if (tap)
            for (int bus = 0; bus < 2; ++bus) tap->end[bus] = pb[PB_RUNNING] ? main_volume(pb, bus) : 0.0f;
        for (int i = 0; i < PB_WORDS; ++i) mem<u16>(pbAddr + 2 * i) = pb[i];
        pbAddr = hilo(pb, PB_NEXT_HI);
    }
}

void setup(u32 addr) {
    for (int b = 0; b < NUM_BUFFERS; ++b) {
        s32 v = mem<s32>(addr + 6 * b);
        const s16 d = mem<s16>(addr + 6 * b + 4);
        for (int i = 0; i < kSamples; ++i, v += d) g_buf[b][i] = v;
    }
}

void download_and_mix(u32 addr, u16 volMain, u16 volAuxA, u16 volAuxB) {
    const u16 vols[3] = {volMain, volAuxA, volAuxB};
    for (int set = 0; set < 3; ++set)
        for (int ch = 0; ch < 3; ++ch)
            for (int i = 0; i < kSamples; ++i)
                g_buf[set * 3 + ch][i] +=
                    static_cast<s32>((static_cast<s64>(mem<s32>(addr + 4 * (ch * kSamples + i))) * vols[set]) >> 15);
}

void upload(u32 addr, const int* buffers, int count) {
    for (int b = 0; b < count; ++b)
        for (int i = 0; i < kSamples; ++i) mem<s32>(addr + 4 * (b * kSamples + i)) = g_buf[buffers[b]][i];
}

void mix_aux(int aux, u32 writeAddr, u32 readAddr) {
    const int bufs[3] = {aux ? AUXB_L : AUXA_L, aux ? AUXB_R : AUXA_R, aux ? AUXB_S : AUXA_S};
    if (writeAddr) upload(writeAddr, bufs, 3);
    for (int ch = 0; ch < 3; ++ch)
        for (int i = 0; i < kSamples; ++i) g_buf[MAIN_L + ch][i] += mem<s32>(readAddr + 4 * (ch * kSamples + i));
}

void mix_auxb_lr(u32 writeAddr, u32 readAddr) {
    const int bufs[2] = {AUXB_L, AUXB_R};
    upload(writeAddr, bufs, 2);
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < kSamples; ++i) {
            const s32 s = mem<s32>(readAddr + 4 * (ch * kSamples + i));
            g_buf[AUXB_L + ch][i] = s;
            g_buf[MAIN_L + ch][i] += s;
        }
}

void set_opposite_lr(u32 addr) {
    for (int i = 0; i < kSamples; ++i) {
        const s32 s = mem<s32>(addr + 4 * i);
        g_buf[MAIN_L][i] = -s;
        g_buf[MAIN_R][i] = s;
        g_buf[MAIN_S][i] = 0;
    }
}

void output(u32 surroundAddr, u32 lrAddr) {
    for (int i = 0; i < kSamples; ++i) mem<s32>(surroundAddr + 4 * i) = g_buf[MAIN_S][i];
    for (int i = 0; i < kSamples; ++i) {
        mem<s16>(lrAddr + 4 * i) = static_cast<s16>(std::clamp(g_buf[MAIN_L][i], -32768, 32767));
        mem<s16>(lrAddr + 4 * i + 2) = static_cast<s16>(std::clamp(g_buf[MAIN_R][i], -32768, 32767));
    }
}

}  // namespace

void ax_reset() {
    std::memset(g_buf, 0, sizeof(g_buf));
    g_tails.clear();
}

void ax_set_voice_options(const AxVoiceOption* options, int count) {
    g_optionCount = std::clamp(count, 0, kMaxOptions);
    std::copy(options, options + g_optionCount, g_options);
}

const AxTap& ax_tap(int tap) { return g_taps[tap & 1]; }

void ax_end_tails(u32 slots) {
    for (Tail& t : g_tails)
        if (t.sound.slot >= 0 && t.sound.slot < 32 && (slots >> t.sound.slot & 1)) fade_tail(t);
}

int ax_tails() { return static_cast<int>(g_tails.size()); }

void ax_set_tail_gain(u16 gain) { g_tailGain = gain; }

std::vector<s16> ax_decode(const u16* pb, u32 limit, u32& rate) {
    u16 copy[PB_WORDS];
    std::copy(pb, pb + PB_WORDS, copy);
    rate = static_cast<u32>((static_cast<u64>(hilo(copy, PB_RATIO_HI)) * 32028) >> 16);
    copy[PB_RUNNING] = 1;
    const u16 loops = copy[PB_LOOP_COUNT];
    std::vector<s16> out;
    while (copy[PB_RUNNING] && copy[PB_LOOP_COUNT] == loops && out.size() < limit) out.push_back(next_sample(copy));
    return out;
}

float ax_mix_volume(const u16* pb) {
    float v = 0.0f;
    for (int bus = 0; bus < 2; ++bus)
        if (pb[PB_MIXER_CONTROL] & kMix[bus].enable) v = std::max(v, static_cast<float>(pb[kMix[bus].volWord]) / 32768.0f);
    return v;
}

void ax_run_command_list(u32 addr) {
    // (the options apply to this command list only; the taps describe it)
    struct Consume {
        ~Consume() {
            g_optionCount = 0;
            g_tailGain = 0x8000;
        }
    } consume;
    g_studio = 0;
    g_tailsMixed = false;
    g_taps[0] = AxTap{};
    g_taps[1] = AxTap{};
    u32 pbAddr = 0;
    auto word = [&]() -> u16 {
        const u16 w = mem<u16>(addr);
        addr += 2;
        return w;
    };
    auto dword = [&]() -> u32 {
        const u32 hi = word();
        return (hi << 16) | word();
    };
    for (int guard = 0; addr && guard < 4096; ++guard) {
        const u16 cmd = word();
        if (cmd == 0x00) {
            ++g_studio;
            g_tailsMixed = false;
        } else if (!g_tails.empty() && ((cmd >= 0x03 && cmd <= 0x07) || cmd == 0x09 || cmd == 0x0E || cmd == 0x10)) {
            mix_tails();
        }
        switch (cmd) {
        case 0x00: setup(dword()); break;
        case 0x01: {
            const u32 a = dword();
            const u16 vm = word(), va = word(), vb = word();
            download_and_mix(a, vm, va, vb);
            break;
        }
        case 0x02: pbAddr = dword(); break;
        case 0x03: process_pb_list(pbAddr); break;
        case 0x04:
        case 0x05: {
            const u32 w = dword(), r = dword();
            mix_aux(cmd - 0x04, w, r);
            break;
        }
        case 0x06: {
            const int bufs[3] = {MAIN_L, MAIN_R, MAIN_S};
            upload(dword(), bufs, 3);
            break;
        }
        case 0x07: {  // SET_LR
            const u32 a = dword();
            for (int ch = 0; ch < 3; ++ch)
                for (int i = 0; i < kSamples; ++i)
                    g_buf[MAIN_L + ch][i] = ch < 2 ? mem<s32>(a + 4 * (ch * kSamples + i)) : 0;
            break;
        }
        case 0x08: addr += 20; break;
        case 0x09: mix_aux(1, 0, dword()); break;
        case 0x0A: addr += 4; break;
        case 0x0B:
        case 0x0C: break;
        case 0x0D: addr = dword(); break;  // continue in the next list
        case 0x0E: {
            const u32 s = dword(), lr = dword();
            output(s, lr);
            break;
        }
        case 0x0F: return;
        case 0x10: {
            const u32 w = dword(), r = dword();
            mix_auxb_lr(w, r);
            break;
        }
        case 0x11: set_opposite_lr(dword()); break;
        case 0x12: addr += 8; break;  // compressor parameters
        default: return;              // unknown command: stop
        }
    }
}
