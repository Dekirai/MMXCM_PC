// Native MusyX hardware layer. On the GameCube the audio interface (AI)
// raises a DMA interrupt every 5 ms; MusyX then builds an AX command list and
// mails it to the DSP, which mixes the next 5 ms into a DMA buffer. Here the
// interrupt is a timer of the emulated system clock and the command list is
// executed by the AX emulation right away.
#include "game/snd/snd.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/audio.h"
#include "platform/dsp_ax.h"
#include "platform/host.h"
#include "platform/music_pack.h"
#include "platform/music_shuffle.h"
#include "platform/sdk/dolphin.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <iterator>
#include <map>

std::uintptr_t g_beSndBase = 0;
std::uintptr_t g_beSndSize = 0;

namespace {
constexpr u32 kSndHeapSize = 8u << 20;
u8* g_sndHeap = nullptr;
std::map<u32, u32> g_sndFree;  // offset -> size
std::map<u32, u32> g_sndUsed;
}  // namespace

u8* snd_heap_alloc(s32, u32 size) {
    if (!g_sndHeap) {
        g_sndHeap = static_cast<u8*>(OSAllocFromHeap(0, kSndHeapSize));
        g_sndFree[0] = kSndHeapSize;
        g_beSndBase = reinterpret_cast<std::uintptr_t>(g_sndHeap);
        g_beSndSize = kSndHeapSize;
    }
    size = (size + 31) & ~31u;
    if (!size) size = 32;
    for (auto it = g_sndFree.begin(); it != g_sndFree.end(); ++it) {
        if (it->second < size) continue;
        const u32 off = it->first, len = it->second;
        g_sndFree.erase(it);
        if (len > size) g_sndFree[off + size] = len - size;
        g_sndUsed[off] = size;
        std::memset(g_sndHeap + off, 0, size);
        return g_sndHeap + off;
    }
    OSPanic("snd_manual.cpp", __LINE__, "sound heap exhausted (%u bytes)", size);
    return nullptr;
}

void snd_heap_free(s32, void* ptr) {
    if (!ptr || !g_sndHeap) return;
    const u32 off = static_cast<u32>(static_cast<u8*>(ptr) - g_sndHeap);
    auto used = g_sndUsed.find(off);
    if (used == g_sndUsed.end()) return;
    u32 start = off, len = used->second;
    g_sndUsed.erase(used);
    auto next = g_sndFree.find(start + len);
    if (next != g_sndFree.end()) {
        len += next->second;
        g_sndFree.erase(next);
    }
    auto prev = g_sndFree.lower_bound(start);
    if (prev != g_sndFree.begin()) {
        --prev;
        if (prev->first + prev->second == start) {
            start = prev->first;
            len += prev->second;
            g_sndFree.erase(prev);
        }
    }
    g_sndFree[start] = len;
}

namespace {
constexpr u32 kFrameBytes = 640;  // 160 stereo s16 samples = 5 ms at 32 kHz
u8 g_aiBuffers[4][kFrameBytes];
u32 g_aiIndex = 1;
u32 g_aiCallback = 0;
bool g_aiRunning = false;
bool g_inCallback = false;

void ai_interrupt() { salCallback(); }
}  // namespace

// 80228ACC salInitAi
s32 salInitAi(CodeAddr callback, s32, u32* outputRate) {
    std::memset(g_aiBuffers, 0, sizeof(g_aiBuffers));
    g_aiIndex = 1;
    g_aiCallback = callback.v;
    mem<u32>(0x80587BECu) = 32;  // samples per millisecond: enables the synth
    mem<u32>(outputRate) = 32000;
    return 1;
}

// 80228B94 salStartAi
s32 salStartAi() {
    // one 160-sample DMA block at the console's real "32 kHz" rate, 54 MHz / 1124 * 2/3 =
    // 32028.47 Hz (200.178 Hz, 202320 timer ticks; Dolphin's dspdump.wav says 32028 Hz)
    if (!g_aiRunning) os_add_timer_callback(ai_interrupt, static_cast<OSTime>(u64{OS_TIMER_CLOCK} * 160 * 1124 * 3 / (2 * 54000000ull)));
    g_aiRunning = true;
    return 1;
}

// 80228BB4 salExitAi
s32 salExitAi() {
    g_aiRunning = false;
    os_remove_timer_callback(ai_interrupt);
    return 1;
}

// 80228BE8 salAiGetDest
u32 salAiGetDest() { return addr(g_aiBuffers[(g_aiIndex + 2) & 3]); }

// 8022898C salCallback: the AI DMA interrupt
void salCallback() {
    g_aiIndex = (g_aiIndex + 1) & 3;
    // the buffer the DMA starts now was mixed two interrupts ago
    audio::output_push(reinterpret_cast<const s16*>(g_aiBuffers[g_aiIndex]), kFrameBytes / 4);
    if (!g_aiRunning || g_inCallback || !g_aiCallback) return;
    g_inCallback = true;
    call_fn<void>(g_aiCallback);
    g_inCallback = false;
}

// 80228A44 dspResumeCallback
void dspResumeCallback() {}

// 80228AA8 dspDoneCallback
void dspDoneCallback() {}

// 80228A34 sub_80228A34 (DSP task init callback)
void sub_80228A34() {}

// 80228C18 salInitDsp
s32 salInitDsp(s32) {
    ax_reset();
    return 1;
}

// 80228CEC salExitDsp
s32 salExitDsp() { return 1; }

namespace {
// ---- The port's sound options at the voice level: music_volume, sfx_volume, voice_volume and
// music packs (host.h, music_pack.h). The game plays its music only as stereo streams (slib
// Stream_*_Stereo, the BGM table at 0x803D48F0), the spoken lines as mono streams (Stream_*_Mono)
// and everything else as MusyX sound effects (sndFXStartEx; it plays no MusyX sequences). A stream
// (sndStreamAllocEx: streamInfo, 64 entries of 104 bytes; +4 its id, +12 its state) records the
// voice it plays on (+76, from voiceBlock) and its user data (+80): the sound library's stream
// slot, which a stereo stream links to its partner (smgrAllocateStereo: +8 in the left slot, +12
// in the right one; getFree clears both). Only game memory is read here: the game runs as without
// the options.
constexpr u32 kStreamInfo = 0x80588F90u;
constexpr u32 kStreamInfoSize = 104;
constexpr int kStreamCount = 64;
constexpr u32 kDspVoices = 0x805AC3D0u;  // DSPvoice array (248 bytes each, +0 the voice's PB)
constexpr u32 kDspVoiceSize = 248;
constexpr u32 kVoiceCount = 0x805AC402u;  // u8
constexpr u32 kBgmSong = 0x805AC4FAu;     // s16: the BGM table entry of the stereo stream (-1: none)

u16 volume_q15(int percent) {
    const float v = static_cast<float>(std::clamp(percent, 0, 100)) / 100.0f;
    return static_cast<u16>(std::lround(v * v * 32768.0f));  // (squared, like the master volume)
}

// (the DSPvoice array lies in the sound heap, host memory outside the GameCube RAM window)
bool pointer(u32 a) { return a != 0 && a != 0xFFFFFFFFu; }

// The options of this command list (ax_set_voice_options). True when a music pack plays the BGM
// stream's song instead (its voices are then muted and tapped, `instance` names the stream).
// `sounds`: files of the sound pack play (sound_pack_manual.cpp).
bool set_voice_options(s16& song, u32& instance, bool sounds) {
    const HostConfig& c = host_config();
    song = static_cast<s16>(music_shuffle::heard(mem<s16>(kBgmSong)));  // (the file of the song that is heard)
    instance = 0;
    const bool replace = music_pack::replaces(song);
    if (!replace && !sounds && c.musicVolume == 100 && c.sfxVolume == 100 && c.voiceVolume == 100) return false;
    const u32 voices = mem<u32>(kDspVoices);
    const int count = mem<u8>(kVoiceCount);
    if (!pointer(voices) || !count) return false;
    enum Kind : u8 { kEffect, kMusic, kVoice };
    Kind kind[256] = {};
    s8 tap[256];
    std::fill(std::begin(tap), std::end(tap), static_cast<s8>(-1));
    for (int i = 0; i < kStreamCount; ++i) {
        const u32 s = kStreamInfo + kStreamInfoSize * static_cast<u32>(i);
        if (!mem<u8>(s + 12)) continue;  // a free entry
        const u32 voice = mem<u32>(s + 76);
        if (voice >= static_cast<u32>(count)) continue;  // -1: no voice (not playing)
        const u32 slot = mem<u32>(s + 80);
        const bool left = pointer(slot) && mem<u32>(slot + 8) != 0;
        const bool right = pointer(slot) && mem<u32>(slot + 12) != 0;
        kind[voice] = left || right ? kMusic : kVoice;
        if (left || right) tap[voice] = left ? 0 : 1;
        if (left) instance = mem<u32>(s + 4) + 1;  // (stream ids skip -1: never 0)
    }
    const u16 gains[3] = {volume_q15(c.sfxVolume), replace ? u16{0} : volume_q15(c.musicVolume),
                          volume_q15(c.voiceVolume)};
    AxVoiceOption options[256];
    int n = 0;
    for (int v = 0; v < count; ++v) {
        const s8 t = replace && kind[v] == kMusic ? tap[v] : static_cast<s8>(-1);
        AxSound* sound = kind[v] == kEffect ? sound_of_voice(v) : nullptr;
        if (gains[kind[v]] == 0x8000 && t < 0 && !sound) continue;
        options[n++] = {mem<u32>(voices + kDspVoiceSize * static_cast<u32>(v)), gains[kind[v]], t, sound};
    }
    ax_set_voice_options(options, n);
    ax_set_tail_gain(gains[kEffect]);
    return replace;
}
}  // namespace

// 80228D3C salCtrlDsp: build this frame's command list and run it
s32 salCtrlDsp(u32 dest) {
    sound_voices_starting();
    salBuildCommandList(dest, salGetStartDelay());
    s16 song = -1;
    u32 instance = 0;
    const bool replace = set_voice_options(song, instance, sound_voices_started());
    ax_run_command_list(mem<u32>(0x805AC3B8u));
    if (replace) {
        // the music pack's file into the output block (interleaved stereo PCM16, as the AI plays it)
        s16 block[2 * 160];
        for (int i = 0; i < 2 * 160; ++i) block[i] = mem<s16>(dest + 2 * static_cast<u32>(i));
        const float v = static_cast<float>(std::clamp(host_config().musicVolume, 0, 100)) / 100.0f;
        music_pack::mix(song, instance, ax_tap(0), ax_tap(1), v * v, block, 160);
        for (int i = 0; i < 2 * 160; ++i) mem<s16>(dest + 2 * static_cast<u32>(i)) = block[i];
    } else {
        music_pack::idle();
    }
    return 0;
}

// 80228DB0 salGetStartDelay
u32 salGetStartDelay() { return 0; }

// 802269E8 sndCos: cos(x) as sin(x + pi/2): |angle| reduced to a quarter
// turn, then an odd polynomial up to y^11 (table at 8027466C). Paired-single
// code; only lane 0 reaches the result, each step one single-precision op.
f64 sndCos(f64 x) {
    constexpr f32 kS3 = std::bit_cast<f32>(0xBE2AAAABu), kS5 = std::bit_cast<f32>(0x3C088887u),
                  kS7 = std::bit_cast<f32>(0xB9500C03u), kS9 = std::bit_cast<f32>(0x3638B94Fu),
                  kTwoOverPi = std::bit_cast<f32>(0x3F22F983u), kHalfPi = std::bit_cast<f32>(0x3FC90FDBu),
                  kS11 = std::bit_cast<f32>(0x32CD4CA8u);
    const f32 a = ppc_fadds(static_cast<f32>(x), kHalfPi);  // ps_sum0; callers pass a single
    const f32 q = ppc_fmuls(std::fabs(a), kTwoOverPi);
    const s32 n = ppc_fctiwz(q);
    f32 y = ppc_fmuls(ppc_fsubs(q, static_cast<f32>(n)), kHalfPi);  // ps_muls1
    if (n & 1) y = ppc_fsubs(y, kHalfPi);
    const f32 y2 = ppc_fmuls(y, y);
    if (((static_cast<u32>(n) >> 1) ^ static_cast<u32>(n)) & 1) y = -y;  // ps_neg
    const f32 y4 = ppc_fmuls(y2, y2);
    // lanes: f8 = (S3 y, S5 y), f9 = (S7 y^7, S9 y^7), f10 = S11 y^9
    const f32 p3 = ppc_fmuls(kS3, y), p5 = ppc_fmuls(kS5, y);
    const f32 p7 = ppc_fmuls(ppc_fmuls(ppc_fmuls(kS7, y), y4), y2);
    const f32 p9 = ppc_fmuls(ppc_fmuls(ppc_fmuls(kS9, y), y4), y2);
    const f32 p11 = ppc_fmuls(ppc_fmuls(ppc_fmuls(y, kS11), y4), y4);
    f32 r = ppc_fmadds(p3, y2, y);  // fmadds
    r = ppc_fmadds(y4, p5, r);      // ps_madds1
    r = ppc_fadds(r, p7);
    r = ppc_fmadds(y2, p9, r);      // ps_madds1
    r = ppc_fmadds(p11, y2, r);     // fmadds
    if (a < 0.0f) r = -r;           // fcmpo against the table's 0.0, ps_neg
    return r;
}

// 80229DA8 DoCrossTalk: mixes the reverb's left and right buffers into each
// other over one 5 ms block: L' = L*b + R*a, R' = L*a + R*b (ps_mul per
// lane, ps_sum0 adds the lanes, fctiw rounds to nearest)
u32* DoCrossTalk(u32* left, u32* right, f64 a, f64 b) {
    const f32 fa = static_cast<f32>(a), fb = static_cast<f32>(b);
    for (int i = 0; i < 160; ++i) {
        const f32 l = static_cast<f32>(static_cast<s32>(mem<s32>(left + i)));
        const f32 r = static_cast<f32>(static_cast<s32>(mem<s32>(right + i)));
        mem<s32>(left + i) = static_cast<s32>(std::lrint(ppc_fadds(ppc_fmuls(l, fb), ppc_fmuls(r, fa))));
        mem<s32>(right + i) = static_cast<s32>(std::lrint(ppc_fadds(ppc_fmuls(l, fa), ppc_fmuls(r, fb))));
    }
    return left + 160;
}

// MusyX sample upload callback of CpPushMLS: the sample data of the group
// being pushed lies in main memory at the base recorded in 0x805AC464.
// 8022E284 sub_8022E284
u32 sub_8022E284(u32 offset, u32 size) {
    return mem<u32>(0x805AC464u) + offset;
}

// 80227E80 aramSyncTransferQueue
// Waits until MusyX's ARAM upload queue is empty; sndPushGroup calls it
// (through hwSyncSampleMem) after queueing a group's samples. The port's ARQ
// copies at once, so the queue is empty here already; with dvd_timing the
// CPU spends the DMA time the console's busy loop takes.
u8* aramSyncTransferQueue() {
    arq_wait_idle();
    while (mem<u8>(gc<u8>(0x8059FC81))) {
    }
    return gc<u8>(0x8059FA00);
}
