// The game side of the replacement sound effects (platform/sound_pack.h): which sound starts on
// which DSP voice, the file each voice plays, and the end of a file with its sound slot. Only game
// memory is read here.
//
// The sound library plays an effect in one of its slots (table at *0x805A2A60, 36 bytes each: +4 the
// MusyX voice id, +8 bit 0 in use, +26 the bank); the effect's data names the slot, and a new sound
// in a slot stops the one before (CpSetSWVoiceKeyOff). MusyX gives it a DSP voice (array at
// *0x805AC3D0, 248 bytes each: +0 the parameter block, +112 u16 the sample, +132 its length, +140
// the loop's length, +165 the envelope's phase, 4 the release; +240 1: it starts with the next
// command list; +241: it is being stopped).
#include "game/snd/snd.h"
#include "platform/dsp_ax.h"
#include "platform/sound_pack.h"

namespace {
constexpr u32 kDspVoices = 0x805AC3D0u;
constexpr u32 kDspVoiceSize = 248;
constexpr u32 kVoiceCount = 0x805AC402u;  // u8
constexpr u32 kSlots = 0x805A2A60u;
constexpr u32 kSlotSize = 36;
constexpr u32 kSlotCount = 0x805A2552u;  // u8

struct Voice {
    AxSound sound;
    bool starts = false;
};
Voice g_voices[256];

bool pointer(u32 a) { return a != 0 && a != 0xFFFFFFFFu; }

// The sound slot of a DSP voice, -1: none (a stream's voice).
int slot_of(int voice) {
    const u32 slots = mem<u32>(kSlots);
    const int count = mem<u8>(kSlotCount);
    if (!pointer(slots)) return -1;
    for (int i = 0; i < count; ++i) {
        const u32 s = slots + kSlotSize * static_cast<u32>(i);
        if (!(mem<u32>(s + 8) & 1)) continue;
        const s32 id = vidGetInternalId(mem<u32>(s + 4));
        if (id != -1 && (id & 0xFF) == voice) return i;
    }
    return -1;
}
}  // namespace

// Before the command list is built: the voices that start with it.
void sound_voices_starting() {
    const u32 voices = mem<u32>(kDspVoices);
    const int count = pointer(voices) ? mem<u8>(kVoiceCount) : 0;
    for (int v = 0; v < count; ++v)
        g_voices[v].starts = mem<u8>(voices + kDspVoiceSize * static_cast<u32>(v) + 240) == 1;
}

// After it was built (the parameter blocks are ready): their sounds.
bool sound_voices_started() {
    const u32 voices = mem<u32>(kDspVoices);
    const int count = pointer(voices) ? mem<u8>(kVoiceCount) : 0;
    bool any = ax_tails() > 0;
    for (int v = 0; v < count; ++v) {
        Voice& voice = g_voices[v];
        const u32 d = voices + kDspVoiceSize * static_cast<u32>(v);
        if (voice.starts) {
            voice.starts = false;
            voice.sound = AxSound{};
            const int slot = slot_of(v);
            if (slot >= 0) {
                const u32 pbAddr = mem<u32>(d);
                u16 pb[kAxPbWords];
                for (int i = 0; i < kAxPbWords; ++i) pb[i] = mem<u16>(pbAddr + 2 * static_cast<u32>(i));
                const int bank = mem<u8>(mem<u32>(kSlots) + kSlotSize * static_cast<u32>(slot) + 26);
                const bool loops = mem<u32>(d + 140) != 0;
                voice.sound.pcm = sound_pack::start(1000 * bank + mem<u16>(d + 112), pb, mem<u32>(d + 132), loops);
                voice.sound.loop = loops;
                voice.sound.slot = slot;
            }
        }
        if (!voice.sound.pcm) continue;
        voice.sound.released = mem<u8>(d + 165) == 4 || mem<u8>(d + 241) != 0;
        any = true;
    }
    return any;
}

AxSound* sound_of_voice(int voice) { return g_voices[voice].sound.pcm ? &g_voices[voice].sound : nullptr; }

void sound_key_off(s32 slots) { ax_end_tails(static_cast<u32>(slots)); }
