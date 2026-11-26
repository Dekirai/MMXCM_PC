// The virtual Game Boy Advance on a controller port, behind the SDK's SIProbe and GBA* calls
// (gba.h). It is connected only while the player has the radar switched on; then the game's own
// link code (gbaradar.o) finds it, sends it the radar program and talks to it exactly as to a GBA
// without a Game Pak on a console:
// - waiting: the GBA sits in its boot ROM's multiboot wait (JOY status 0, so the game's handshake
//   fails and it sends the program with GBAJoyBootAsync);
// - booting: GBAGetProcessStatus is busy for the transfer's time; at its end the SDK's callback is
//   called from the video interrupt (process), before the game looks at the result;
// - running: the radar program (gba_radar.cpp) answers on the JOY bus: a reset makes it offer its
//   game code (JOY status PSF1 | SEND), the GameCube reads it and writes the disc's code back, the
//   program sets PSF0 | PSF1 and from then on takes the item packets, each at once as its
//   interrupt handler does. 26 GBA frames without a transfer (or 30 resets in a row) send it back
//   into the boot ROM, as the program's hard reset does.
// The GBA runs its own 59.73 Hz frames (16.78 MHz / 280896) on the emulated clock, so the game's
// pauses, fast-forward and turbo runs move it along with the game.
#include "platform/gba.h"

#include "common/log.h"
#include "platform/host.h"
#include "platform/sdk/dolphin.h"

#include <algorithm>
#include <cstring>
#include <vector>

namespace gba {
namespace {

constexpr u64 kGbaClock = 16777216;    // Hz
constexpr u64 kFrameCycles = 280896;   // per frame (228 lines of 1232 cycles)
// The program transfer: 61244 bytes as JOY bus words with the key exchange in front; the console's
// time is not measured (the SDK's own estimate is a few seconds), --gba-boot-frames changes it.
constexpr int kDefaultBootFrames = 240;

State g_state = State::kUnplugged;
int g_chan = -1;
u32 g_trans = 0;      // JOY_TRANS: the word the GBA offers
bool g_send = false;  // JOYSTAT SEND: the GameCube has not read it yet
GBACallback g_callback = nullptr;
s32 g_bootChan = 0;
int g_bootLeft = 0, g_bootTotal = 1;
std::vector<u8> g_image;
u32 g_frames = 0;
u64 g_next = 0;  // emulated time (OS timer ticks) of the next GBA frame
bool g_log = false;

bool ours(s32 chan) { return g_state != State::kUnplugged && chan == g_chan; }

u8 status_byte() {
    if (g_state != State::kRunning) return 0;
    return static_cast<u8>(program::joy_flags() | (g_send ? GBA_JSTAT_SEND : 0));
}

void to_bios(const char* why) {
    if (g_state == State::kRunning || g_state == State::kBooting) log_info("gba: %s: back to the boot ROM", why);
    if (g_state == State::kRunning) program::stop();
    g_state = State::kWaiting;
    g_send = false;
    g_trans = 0;
    g_callback = nullptr;
}

// One GBA frame.
void gba_frame(u16 keys) {
    ++g_frames;
    switch (g_state) {
    case State::kBooting:
        if (--g_bootLeft > 0) break;
        g_state = State::kRunning;
        g_send = false;
        g_trans = 0;
        if (program::start(g_image.data(), static_cast<u32>(g_image.size())))
            log_info("gba: radar program received (%zu bytes): running", g_image.size());
        else
            log_info("gba: unknown program received (%zu bytes): procedural radar", g_image.size());
        // the SDK's transfer interrupt: the game sees the result from its next frame on
        if (GBACallback cb = g_callback) {
            g_callback = nullptr;
            cb(g_bootChan, GBA_READY);
        }
        break;
    case State::kRunning:
        if (!program::frame(keys)) to_bios("no link for 26 frames");
        break;
    default: break;
    }
}

}  // namespace

State state() { return g_state; }
int boot_percent() {
    if (g_state == State::kRunning) return 100;
    if (g_state != State::kBooting) return 0;
    return std::clamp(100 - g_bootLeft * 100 / std::max(1, g_bootTotal), 0, 99);
}
int channel() { return g_state == State::kUnplugged ? -1 : g_chan; }
u32 frame_count() { return g_frames; }
bool linked() { return g_state == State::kRunning && program::linked(); }

void link_plug(bool on, int chan) {
    g_log = host_config().gbaLog;
    if (!on) {
        if (g_state != State::kUnplugged) {
            if (g_state == State::kRunning) program::stop();
            log_info("gba: unplugged");
        }
        g_state = State::kUnplugged;
        g_chan = -1;
        g_callback = nullptr;
        return;
    }
    if (g_state != State::kUnplugged && g_chan == chan) return;
    if (g_state == State::kRunning) program::stop();
    g_state = State::kWaiting;
    g_chan = chan;
    g_send = false;
    g_trans = 0;
    g_callback = nullptr;
    g_next = 0;
    log_info("gba: Game Boy Advance on controller socket %d (no Game Pak)", chan + 1);
}

void process() {
    view_frame();  // (test switches: also without a GBA, as on a console without one)
    if (g_state == State::kUnplugged) return;
    const u64 period = static_cast<u64>(OS_TIMER_CLOCK) * kFrameCycles / kGbaClock;
    const u64 now = os_emu_time();
    if (g_next == 0 || now > g_next + 8 * period) g_next = now;  // (a start, or a jump of the clock)
    const u16 k = keys();
    while (now >= g_next) {
        gba_frame(k);
        g_next += period;
    }
}

}  // namespace gba

using gba::g_bootChan;
using gba::g_bootLeft;
using gba::g_bootTotal;
using gba::g_callback;
using gba::g_image;
using gba::g_send;
using gba::g_state;
using gba::g_trans;
using gba::State;

// ---------------------------------------------------------------- SDK

u32 SIProbe(s32 chan) {
    if (gba::ours(chan)) return SI_GBA;
    // player 1's socket always has a controller; the others when the player has one there
    if (chan == 0 || host_pad_connected(chan)) return SI_GC_CONTROLLER;
    return SI_ERROR_NO_RESPONSE;
}

void GBAInit() {}

s32 GBAGetStatus(s32 chan, u8* status) {
    if (status) *status = 0;
    if (!gba::ours(chan)) return GBA_NOT_READY;
    if (g_state == State::kBooting) return GBA_BUSY;
    if (status) *status = gba::status_byte();
    return GBA_READY;
}

s32 GBAGetProcessStatus(s32 chan, u8* percent) {
    if (percent) *percent = 0;
    if (!gba::ours(chan)) return GBA_NOT_READY;
    if (g_state == State::kBooting) {
        if (percent) *percent = static_cast<u8>(gba::boot_percent());
        return GBA_BUSY;
    }
    return GBA_READY;
}

// The reset command (0xFF): in the boot ROM nothing answers on the JOY registers (status 0); the
// running program offers its game code.
s32 GBAReset(s32 chan, u8* status) {
    if (status) *status = 0;
    if (!gba::ours(chan)) return GBA_NOT_READY;
    if (g_state == State::kBooting) return GBA_BUSY;
    if (g_state == State::kRunning) {
        g_trans = gba::program::joy_reset();
        g_send = true;
        if (gba::program::hard_reset_due()) gba::to_bios("30 link resets");
    }
    if (status) *status = gba::status_byte();
    if (gba::g_log) log_info("gba: reset, status %02X", gba::status_byte());
    return GBA_READY;
}

s32 GBARead(s32 chan, u8* dst, u8* status) {
    if (status) *status = 0;
    if (!gba::ours(chan)) return GBA_NOT_READY;
    if (g_state == State::kBooting) return GBA_BUSY;
    const u32 w = g_trans;
    for (int i = 0; i < 4; ++i) dst[i] = static_cast<u8>(w >> (8 * i));  // JOY_TRANS, low byte first
    if (g_state == State::kRunning && g_send) {
        g_send = false;
        gba::program::joy_sent();
    }
    if (status) *status = gba::status_byte();
    if (gba::g_log) log_info("gba: read %02X %02X %02X %02X, status %02X", dst[0], dst[1], dst[2], dst[3], gba::status_byte());
    return GBA_READY;
}

s32 GBAWrite(s32 chan, u8* src, u8* status) {
    if (status) *status = 0;
    if (!gba::ours(chan)) return GBA_NOT_READY;
    if (g_state == State::kBooting) return GBA_BUSY;
    // (the reply carries the status with RECV set: the GBA takes the word in its interrupt)
    if (status) *status = static_cast<u8>(gba::status_byte() | (g_state == State::kRunning ? GBA_JSTAT_RECV : 0));
    if (g_state == State::kRunning) {
        const u32 w = static_cast<u32>(src[0]) | static_cast<u32>(src[1]) << 8 | static_cast<u32>(src[2]) << 16 |
                      static_cast<u32>(src[3]) << 24;  // JOY_RECV
        gba::program::joy_received(w);
        if (gba::g_log) log_info("gba: write %02X %02X %02X %02X, status %02X", src[0], src[1], src[2], src[3], gba::status_byte());
    }
    return GBA_READY;
}

// Sends a program to a GBA in its boot ROM: checked as the SDK does (channel, size, palette and
// the game code in the header), then received for the transfer's time.
s32 GBAJoyBootAsync(s32 chan, s32 paletteColor, s32 paletteSpeed, u8* programp, u32 length, u8* status,
                    GBACallback callback) {
    if (status) *status = 0;
    if (chan < 0 || chan > 3 || !programp || length == 0 || length > 0x40000 || paletteSpeed < -4 ||
        paletteSpeed > 4 || paletteColor < 0 || paletteColor > 6 || !programp[0xAC] || !programp[0xAD] ||
        !programp[0xAE] || !programp[0xAF])
        return GBA_JOYBOOT_ERR_INVALID;
    if (!gba::ours(chan)) return GBA_NOT_READY;
    if (g_state == State::kBooting) return GBA_BUSY;
    if (g_state != State::kWaiting) return GBA_NOT_READY;  // a running program does not take another
    g_image.assign(programp, programp + length);
    g_state = State::kBooting;
    g_bootTotal = host_config().gbaBootFrames > 0 ? host_config().gbaBootFrames : gba::kDefaultBootFrames;
    g_bootLeft = g_bootTotal;
    g_callback = callback;
    g_bootChan = chan;
    log_info("gba: receiving the program (%u bytes, game code %c%c%c%c)", length, programp[0xAC], programp[0xAD],
             programp[0xAE], programp[0xAF]);
    return GBA_READY;
}
