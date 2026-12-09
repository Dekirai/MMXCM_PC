// Controller feedback beyond the game's rumble motor, on player 1's controller:
// - the light bar of DualSense and DualShock 4 controllers (pad_lightbar): the colour of the
//   character in action (in battle the party member whose turn it is or was last, in the field the
//   leader), gold while that character is in Hyper Mode, flashing red at low life energy;
// - the adaptive triggers of the DualSense (pad_adaptive_triggers): the triggers bound to L, R and Z
//   resist or click where the game uses them, and pulse at a few moments;
// - the trigger motors of Xbox One / Series controllers (pad_trigger_rumble): short pulses at the
//   same moments, scaled by rumble_strength (off while rumble is off).
// Every other controller family gets nothing. The game state is only read (no game function is
// called, nothing is written), so the game runs exactly as without it. Automated runs send nothing
// unless --test-pad-feedback, and then only to the virtual --test-pad controllers (which log what
// they receive).
#pragma once

#include "common/types.h"

#include <array>

namespace pad_feedback {

// Once per game frame, after the frame ran (host.cpp). `focused`: a window of the game has the
// keyboard focus (without it the triggers relax and the trigger motors stop).
void frame(bool focused);
// The game pauses (settings menu, pause key, in the background) or continues: while paused the
// triggers relax and the trigger motors stop; the light bar stays.
void pause(bool paused);
// Before SDL quits: the triggers relax, the light bar gets SDL's colour back, the trigger motors
// stop (and SDL gets the time to send that).
void shutdown();

// ---- the DualSense output report (USB report 0x02 after its id; Bluetooth report 0x31 after its
// two header bytes), as SDL_SendGamepadEffect takes it: 47 bytes, of which this file sets only the
// valid flags (byte 0: 0x04 right trigger effect, 0x08 left trigger effect) and the two trigger
// effects (bytes 10..20 right, 21..31 left). The effect modes are the controller's documented ones:
// a trigger's travel is split into ten zones (0 released .. 9 fully pulled).
using TriggerEffect = std::array<u8, 11>;
constexpr int kReportSize = 47;
constexpr int kReportRight = 10, kReportLeft = 21;
constexpr u8 kValidRight = 0x04, kValidLeft = 0x08;
TriggerEffect effect_off();  // mode 0x05: no resistance
// Mode 0x21: resistance of `strength` (1..8) from `zone` (0..9) to the end.
TriggerEffect effect_feedback(int zone, int strength);
// Mode 0x25: resistance from zone `start` (2..7) that gives way with a click at zone `end`
// (start + 1..8), `strength` 1..8: a gun's trigger.
TriggerEffect effect_weapon(int start, int end, int strength);
// Mode 0x26: the trigger vibrates from `zone` (0..9) on, amplitude 1..8, `frequency` in Hz (1..255).
TriggerEffect effect_vibration(int zone, int amplitude, int frequency);
std::array<u8, kReportSize> trigger_report(const TriggerEffect& right, const TriggerEffect& left);

}  // namespace pad_feedback
