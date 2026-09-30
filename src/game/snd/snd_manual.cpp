// Native replacement of Capcom's sound driver (CpCall_SndDriver and the Cp*
// functions of slib.a, which drove MusyX and the DSP). The game-facing part
// of slib (Stream_*, Se_*, set_*) is translated in slib.cpp and sends its
// requests here; streams play through platform/audio.
#include "game/snd/snd.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/audio.h"

#include <algorithm>

namespace {
s32 g_result = 0;
bool g_audioReady = false;
bool g_started[audio::kStreamSlots] = {};

u32 prm(u32 block, s32 offset) { return mem<u32>(block + static_cast<u32>(offset)); }

// Packed stream parameters: pan (bits 0-7), volume (8-15), span (16-23);
// 0xFF leaves a value unchanged.
void apply_stream_param(s32 slot, u32 packed, bool keepMissing) {
    static float volume[audio::kStreamSlots] = {1.0f, 1.0f, 1.0f, 1.0f};
    static float pan[audio::kStreamSlots] = {};
    const u32 p = packed & 0xFF, v = (packed >> 8) & 0xFF;
    if (!(keepMissing && v == 0xFF)) volume[slot] = std::min(1.0f, static_cast<f32>(v) / 127.0f);
    if (!(keepMissing && p == 0xFF)) pan[slot] = std::clamp((static_cast<f32>(p) - 64.0f) / 64.0f, -1.0f, 1.0f);
    audio::stream_set_volume(slot, volume[slot], pan[slot]);
}

bool slot_busy(s32 slot) {
    if (slot < 0 || slot >= audio::kStreamSlots) return false;
    if (audio::stream_playing(slot)) return true;
    return audio::stream_loaded(slot) && !g_started[slot];  // registered, not yet played
}
}  // namespace

// 8022B104 CpCall_SndDriver
s32* CpCall_SndDriver(s32 command, u32 block) {
    g_result = 0;
    switch (static_cast<u32>(command) >> 16) {
    case 0x02:  // CpInitSoundDriver
        if (!g_audioReady) {
            audio::init();
            g_audioReady = true;
        }
        break;
    case 0x06:  // CpRegisterMLS (sound effect bank)
    case 0x07:  // CpClearMLS
        break;
    case 0x08:  // CpPushMLS
        if (G<u8>(0x805A2568) < 0x80) ++G<u8>(0x805A2568);
        break;
    case 0x09:  // CpPopMLS
        if (G<u8>(0x805A2568)) --G<u8>(0x805A2568);
        else g_result = -1;
        break;
    case 0x25: {  // CpRegisterSoftDspSlot: load a stream into a slot
        const s32 slot = static_cast<s32>(prm(block, 8));
        const u32 left = prm(block, 12), right = prm(block, 16);
        if (slot >= 0 && slot < audio::kStreamSlots) {
            g_started[slot] = false;
            audio::stream_load(slot, left ? reinterpret_cast<const char*>(static_cast<uintptr_t>(left)) : nullptr,
                               right ? reinterpret_cast<const char*>(static_cast<uintptr_t>(right)) : nullptr);
        }
        break;
    }
    case 0x3B:  // CpCheckRegisterSoftDspSlot: loading finished
        g_result = 0;
        break;
    case 0x27: {  // CpPlaySoftStream
        const s32 slot = static_cast<s32>(prm(block, 8));
        if (slot >= 0 && slot < audio::kStreamSlots) {
            apply_stream_param(slot, prm(block, 12), false);
            audio::stream_play(slot);
            g_started[slot] = true;
        }
        break;
    }
    case 0x28: {  // CpStopSoftStream
        const s32 slot = static_cast<s32>(prm(block, 8));
        if (slot >= 0 && slot < audio::kStreamSlots) {
            audio::stream_stop(slot);
            g_started[slot] = false;
        }
        break;
    }
    case 0x29: {  // CpChangeVolSoftStream
        const s32 slot = static_cast<s32>(prm(block, 8));
        if (slot >= 0 && slot < audio::kStreamSlots) apply_stream_param(slot, prm(block, 12), true);
        break;
    }
    case 0x2F: {  // CpPlayControlSoftStream (2 = fade out over ms)
        const s32 slot = static_cast<s32>(prm(block, 8));
        if (slot >= 0 && slot < audio::kStreamSlots && prm(block, 12) == 2)
            audio::stream_fade_out(slot, static_cast<s32>(prm(block, 16)));
        break;
    }
    case 0x39: {  // CpSsStatus: bit per slot (0, 1, 2), -1 = all
        const s32 slot = static_cast<s32>(prm(block, 8));
        const s32 bits = (slot_busy(0) ? 1 : 0) | (slot_busy(1) ? 2 : 0) | (slot_busy(2) ? 4 : 0);
        if (slot == -1)
            g_result = bits;
        else if (slot == 0)
            g_result = bits & 1;
        else if (slot == 1)
            g_result = (bits >> 1) & 1;
        else if (slot == 2)
            g_result = (bits >> 2) & 1;
        break;
    }
    case 0x31:  // CpSetMasterVol_BGM
    case 0x32:  // CpSetMasterVol_SE
        break;
    default:  // sound effects and the rest: not yet
        break;
    }
    return &g_result;
}

// MusyX effect callbacks the game hands to the driver (reverb/chorus on the
// aux buses); the native mixer has no aux effects, so they are markers only.
void sndAuxCallbackReverbHI() {}
void sndAuxCallbackChorus() {}
