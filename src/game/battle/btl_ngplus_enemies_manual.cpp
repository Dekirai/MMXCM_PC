// Stronger enemies in New Game+ (platform/ngplus_enemies.h) in the battle: port functions the translated
// battle modules call. work/tools/fixups.py inserts the calls (its HOOKS list): ngplus_enemy_setup into
// b_enemy_add and em24_skill185 (Epsilon's change into another enemy), once the enemy's record is copied
// into its unit and before the difficulty scales the life energy, and ngplus_enemy_called into
// b_enemy_add2, where an enemy in the battle calls another one, and into em15_skill143 (Hippopressor's next
// missile), the one caller of b_enemy_add itself. With the option off, in a first or a cleared game and in a
// boss rush the setup returns before it writes game memory.
//
// A story boss at another place (platform/story_bosses.h) gets that place's values here first, so a New Game+
// raises those.
//
// Everything the battle shows and works out from the unit follows: the damage, the level differences
// (attack base damage, status effects, one-hit kills, the chance to run), the analyzer, the battle info,
// EXP and zenny of the results (b_enemy_bonus). The speed and with it the order of the turns stay.
#include "game/battle/battle.h"
#include "game/battle/battle_manual.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/lexicon.h"
#include "platform/ngplus_enemies.h"
#include "platform/story_bosses.h"

namespace {

constexpr u32 kUnitSize = 43896u;
// a battle unit: the enemy's record from +324 on, and the damage left this turn until it is interrupted
constexpr u32 kLevel = 324, kExp = 332, kLife = 336, kLifeMax = 344, kPower = 356, kArmor = 360, kShield = 364;
constexpr u32 kBase = 392, kGuard = 412, kZenny = 500, kGuardLeft = 43704;

int g_caller = -1;  // the unit that calls the enemy b_enemy_add sets up next

u32 unit_of(int i) { return static_cast<u32>(G<s32>(0x805ABDF8)) + kUnitSize * static_cast<u32>(i); }

}  // namespace

void ngplus_enemy_called(s32 caller) { g_caller = caller >= 3 && caller < 7 ? caller : -1; }

void ngplus_enemy_setup(u32 unit) {
    story_bosses::enemy_setup(unit);
    const int caller = g_caller;
    g_caller = -1;
    if (ngplus_enemies::mode() == ngplus_enemies::kOff) return;
    const int id = mem<s16>(unit + 2);
    lexicon::Loot info;
    lexicon::loot(id, info);  // (whether it is a boss)
    ngplus_enemies::Stats own;
    own.level = mem<s32>(unit + kLevel);
    own.exp = mem<s32>(unit + kExp);
    own.life = mem<s32>(unit + kLifeMax);
    own.power = mem<s32>(unit + kPower);
    own.armor = mem<s32>(unit + kArmor);
    own.shield = mem<s32>(unit + kShield);
    own.base = mem<s32>(unit + kBase);
    own.guard = mem<s32>(unit + kGuard);
    own.zenny = mem<s32>(unit + kZenny);
    const ngplus_enemies::Game game = ngplus_enemies::game();
    ngplus_enemies::Stats to;
    lexicon::Loot by;
    if (caller >= 0 && unit_of(caller) != unit && lexicon::loot(mem<s16>(unit_of(caller) + 2), by)) {
        // an enemy called into the battle is raised by as much as the one that called it (a boss' bits
        // and missiles stay the small fry they are beside it)
        const int from = story_bosses::level(mem<s16>(unit_of(caller) + 2), by.level);
        to = ngplus_enemies::grow(id, own, info.boss, from, mem<s32>(unit_of(caller) + kLevel), game);
    } else {
        to = ngplus_enemies::raised(id, own, info.boss);
    }
    if (to.level == own.level) return;
    if (mem<s32>(unit + kGuardLeft) == own.guard) mem<s32>(unit + kGuardLeft) = to.guard;
    mem<s32>(unit + kLevel) = to.level;
    mem<s32>(unit + kExp) = to.exp;
    mem<s32>(unit + kLife) = mem<s32>(unit + kLifeMax) = to.life;
    mem<s32>(unit + kPower) = to.power;
    mem<s32>(unit + kArmor) = to.armor;
    mem<s32>(unit + kShield) = to.shield;
    mem<s32>(unit + kBase) = to.base;
    mem<s32>(unit + kGuard) = to.guard;
    mem<s32>(unit + kZenny) = to.zenny;
    log_info("new game+: enemies by %s (cycle %d, party level %d, fighters %d, limit %d): enemy %d (unit %u) level %d -> %d, life energy %d -> %d, "
             "power %d -> %d, armor %d -> %d, shield %d -> %d, base damage %d -> %d, EXP %d -> %d, zenny %d -> %d",
             ngplus_enemies::mode_name(ngplus_enemies::mode()), game.cycle, game.party, game.fighters, game.limit, id,
             (unit - unit_of(0)) / kUnitSize, own.level, to.level, own.life, to.life, own.power, to.power, own.armor,
             to.armor, own.shield, to.shield, own.base, to.base, own.exp, to.exp, own.zenny, to.zenny);
}
