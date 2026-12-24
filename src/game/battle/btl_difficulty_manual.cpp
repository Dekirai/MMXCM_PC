// The difficulty options (platform/difficulty.h) in the battle: port functions the translated
// battle modules call. work/tools/fixups.py inserts the calls (its HOOKS list) into b_enemy_add and
// em24_skill185 (the enemy's life energy once it is set up), btl_damage (the damage a party member
// takes) and make_result (EXP and zenny before the results screen shows and credits them). At the
// original percents (100) each returns before it reads or writes game memory. The challenge rule No EXP
// (platform/challenge.h) takes the EXP away at the same place, and a challenge run hears here what its
// battles are fought with (enemy_set_up, battle_won).
//
// Battle work (G<s32>(0x805ABDF8)): units of 43896 bytes, 0..2 the party and 3..6 the enemies;
// +336 life energy, +344 its maximum. The results of a battle: 0x804A3834 zenny, 0x804A3838 EXP
// (b_enemy_bonus adds every defeated enemy's share and caps both at 999999; battle_result credits
// them and caps the purse and the EXP of each member itself).
#include "game/battle/battle.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/challenge.h"
#include "platform/difficulty.h"
#include "platform/host.h"

#include <algorithm>

namespace {

constexpr s32 kEnemyLifeMax = 999999;  // the battle core's life energy debug print has six digits
constexpr s32 kDamageMax = 9999;       // the damage numbers have four (b_make_damage_disp)
constexpr s32 kRewardMax = 999999;     // b_enemy_bonus's cap of a battle's EXP and zenny
constexpr u32 kZenny = 0x804A3834u;
constexpr u32 kExp = 0x804A3838u;

// v * percent / 100, rounded, kept within [lo, max(v, hi)] (a value of the original above the cap
// stays as it was).
s32 scale(s32 v, int percent, s32 lo, s32 hi) {
    const s64 n = (static_cast<s64>(v) * percent + 50) / 100;
    return static_cast<s32>(std::clamp<s64>(n, lo, std::max(v, hi)));
}

}  // namespace

void difficulty_enemy_setup(u32 unit) {
    challenge::enemy_set_up();
    const int percent = difficulty::percent(difficulty::kEnemyHp);
    if (percent == 100) return;
    const s32 life = mem<s32>(unit + 336), max = mem<s32>(unit + 344);
    const s32 newLife = life > 0 ? scale(life, percent, 1, kEnemyLifeMax) : life;
    const s32 newMax = max > 0 ? scale(max, percent, 1, kEnemyLifeMax) : max;
    mem<s32>(unit + 336) = newLife;
    mem<s32>(unit + 344) = newMax;
    const s32 enemy = mem<s16>(unit + 2);
    log_info("difficulty: enemy %d (unit %u) life energy %d/%d -> %d/%d (%d %%)", enemy,
             (unit - static_cast<u32>(G<s32>(0x805ABDF8))) / 43896u, life, max, newLife, newMax, percent);
}

s32 difficulty_damage(s32 target, s32 damage) {
    if (target >= 3 || damage <= 0) return damage;  // an enemy hit, or healing
    const int percent = difficulty::percent(difficulty::kEnemyDamage);
    if (percent == 100) return damage;
    const s32 scaled = scale(damage, percent, 1, kDamageMax);
    if (host_config().automated)
        log_info("difficulty: party member %d takes %d instead of %d (%d %%)", target, scaled, damage, percent);
    return scaled;
}

void difficulty_results() {
    challenge::battle_won(mem<s32>(kExp), mem<s32>(kZenny));
    if (challenge::blocks(challenge::kNoExp) && mem<s32>(kExp)) {
        log_info("challenge: the battle's EXP %d -> 0 (no EXP)", static_cast<s32>(mem<s32>(kExp)));
        mem<s32>(kExp) = 0;  // (the results screen has a line for a battle without EXP)
    }
    const int exp = difficulty::percent(difficulty::kExp), zenny = difficulty::percent(difficulty::kZenny);
    if (exp == 100 && zenny == 100) return;
    const s32 e = mem<s32>(kExp), z = mem<s32>(kZenny);
    const s32 newExp = exp != 100 ? scale(e, exp, 0, kRewardMax) : e;
    const s32 newZenny = zenny != 100 ? scale(z, zenny, 0, kRewardMax) : z;
    mem<s32>(kExp) = newExp;
    mem<s32>(kZenny) = newZenny;
    log_info("difficulty: results EXP %d -> %d (%d %%), zenny %d -> %d (%d %%)", e, newExp, exp, z, newZenny, zenny);
}
