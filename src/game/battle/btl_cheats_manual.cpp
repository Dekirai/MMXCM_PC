// The Cheats tab's battle and reward cheats (platform/cheats.h) at the places the translated battle
// code decides them: work/tools/fixups.py inserts the calls (its HOOKS list) into btl_damage (the
// damage of a hit: invincible party, damage to enemies, one-hit kills), b_pl_esc (the escape roll),
// b_fm_hz_check (the Force Metal overload penalty at the start of a battle) and make_result (EXP,
// zenny and Force Metal Energy before the results screen shows and credits them). With every cheat
// off each returns before it reads or writes game memory, so the game runs as the original.
//
// Random numbers: the escape and overload rolls are still drawn (the hooks sit after them), so a
// cheat does not move the random numbers of anything that follows. The cheats written every frame
// (platform/cheats.cpp run()) cover the rest; their exceptions are listed there.
//
// Battle work (G<s32>(0x805ABDF8), native): units of 43896 bytes, 0..2 the party and 3..6 the
// enemies; +336 life energy. +614552 the event battle's flags (bit 0: no escape). +1921728 + 4 *
// unit: a combo's damage per target, which btl_damage sums while +1921720 is set.
#include "game/battle/battle.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/host.h"

#include <algorithm>

namespace {

constexpr u32 kBattleWork = 0x805ABDF8u;
constexpr u32 kUnitSize = 43896u;
constexpr s32 kDamageMax = 99999;   // b_make_damage_disp shows at most 99999 (and btl_damage keeps it)
constexpr s32 kRewardMax = 999999;  // b_enemy_bonus's cap of a battle's EXP, zenny and Force Metal Energy
constexpr u32 kZenny = 0x804A3834u;
constexpr u32 kExp = 0x804A3838u;
constexpr u32 kFmEnergy = 0x804A383Cu;

u32 unit(s32 i) { return static_cast<u32>(G<s32>(kBattleWork)) + kUnitSize * static_cast<u32>(i); }

s32 scale(s32 v, int percent, s32 cap) {
    const s64 n = static_cast<s64>(v) * percent / 100;
    return static_cast<s32>(std::clamp<s64>(n, v, std::max(v, cap)));
}

}  // namespace

s32 cheat_damage(s32 target, s32 damage, s32 flags) {
    if (damage <= 0) return damage;  // (healing, or nothing)
    const HostConfig& c = host_config();
    if (target < 3) {
        if (!c.cheatInvincible) return damage;
        if (c.automated && (flags & 1))
            log_info("cheats: party member %d (unit %d) takes 0 instead of %d (invincible)", static_cast<int>(mem<s16>(unit(target) + 2)),
                     target, damage);
        return 0;
    }
    const int percent = c.cheatPartyDamage;
    if (percent == 100 || percent == 0) return damage;  // (0: one-hit kills, cheat_damage_apply)
    // Only a hit (flag 1: the damage is applied) is scaled. A call with flag 2 alone shows the total
    // of a combo (the Action Triggers of Zero and X's armours, a Final Strike): the sum at +1921728
    // + 4 * target, to which btl_damage added each hit after this function scaled it.
    if (!(flags & 1)) {
        if (c.automated)
            log_info("cheats: enemy %d (unit %d) combo total %d shown as it is (its hits were scaled; frame %u)",
                     static_cast<int>(mem<s16>(unit(target) + 2)), target, damage, host_frame_count());
        return damage;
    }
    const s32 scaled = scale(damage, percent, kDamageMax);
    if (c.automated)
        log_info("cheats: enemy %d (unit %d) hit %d -> %d (damage %d %%, frame %u)",
                 static_cast<int>(mem<s16>(unit(target) + 2)), target, damage, scaled, percent, host_frame_count());
    return scaled;
}

void cheat_damage_apply(s32 target, s32 damage) {
    if (host_config().cheatPartyDamage != 0 || target < 3 || damage <= 0) return;
    // the enemy keeps exactly the damage as life energy, so the hit takes it to 0 with the real
    // number shown; an enemy that must not die (+614554.. per slot) is then held at 1 by btl_damage
    // itself, which the event battle's "boss defeated" counts
    const u32 u = unit(target);
    const s32 life = mem<s32>(u + 336);
    if (life > damage) {
        mem<s32>(u + 336) = damage;
        if (host_config().automated)
            log_info("cheats: enemy %d (unit %d) life energy %d -> %d before a hit of %d (one-hit kills)",
                     static_cast<int>(mem<s16>(u + 2)), target, life, damage, damage);
    }
}

bool cheat_always_escape() {
    if (!host_config().cheatAlwaysEscape) return false;
    // b_pl_z_esc already refused a battle that cannot be escaped (event battles: flag bit 0)
    if (mem<u16>(static_cast<u32>(G<s32>(kBattleWork)) + 614552u) & 1) return false;
    log_info("cheats: the escape succeeds (escape always works)");
    return true;
}

s32 cheat_fm_hazard_level(s32 level) {
    if (!host_config().cheatNoFmOverload || level == 0) return level;
    log_info("cheats: Force Metal overload level %d -> 0 (no overload penalty)", level);
    return 0;  // (row 0 of the table at 0x8031CBB0 never gives a penalty; the roll is still drawn)
}

void cheat_results() {
    const int percent = host_config().cheatRewards;
    if (percent == 100) return;
    const s32 e = mem<s32>(kExp), z = mem<s32>(kZenny), f = mem<s32>(kFmEnergy);
    const s32 ne = scale(e, percent, kRewardMax), nz = scale(z, percent, kRewardMax), nf = scale(f, percent, kRewardMax);
    mem<s32>(kExp) = ne;
    mem<s32>(kZenny) = nz;
    mem<s32>(kFmEnergy) = nf;
    log_info("cheats: results EXP %d -> %d, zenny %d -> %d, Force Metal Energy %d -> %d (%d %%)", e, ne, z, nz, f, nf,
             percent);
}
