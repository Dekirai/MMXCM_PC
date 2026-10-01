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
#include "platform/sdk/dolphin.h"

#include <cmath>
#include <cstring>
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
    if (!g_aiRunning) os_add_timer_callback(ai_interrupt, OS_TIMER_CLOCK / 200);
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

// 80228D3C salCtrlDsp: build this frame's command list and run it
s32 salCtrlDsp(u32 dest) {
    salBuildCommandList(dest, salGetStartDelay());
    ax_run_command_list(mem<u32>(0x805AC3B8u));
    return 0;
}

// 80228DB0 salGetStartDelay
u32 salGetStartDelay() { return 0; }

// 802269E8 sndCos: polynomial cosine approximation on paired singles
f64 sndCos(f64 x) { return static_cast<f32>(std::cos(x)); }

// 80229DA8 DoCrossTalk: mixes the reverb's left and right buffers into each
// other over one 5 ms block: L' = L*b + R*a, R' = L*a + R*b
u32* DoCrossTalk(u32* left, u32* right, f64 a, f64 b) {
    const f32 fa = static_cast<f32>(a), fb = static_cast<f32>(b);
    for (int i = 0; i < 160; ++i) {
        const f32 l = static_cast<f32>(static_cast<s32>(mem<s32>(left + i)));
        const f32 r = static_cast<f32>(static_cast<s32>(mem<s32>(right + i)));
        mem<s32>(left + i) = static_cast<s32>(std::lrint(l * fb + r * fa));
        mem<s32>(right + i) = static_cast<s32>(std::lrint(l * fa + r * fb));
    }
    return left + 160;
}

// MusyX sample upload callback of CpPushMLS: the sample data of the group
// being pushed lies in main memory at the base recorded in 0x805AC464.
// 8022E284 sub_8022E284
u32 sub_8022E284(u32 offset, u32 size) {
    return mem<u32>(0x805AC464u) + offset;
}
