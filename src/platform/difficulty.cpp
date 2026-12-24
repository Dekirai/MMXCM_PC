// Difficulty presets and the percents the game code reads (difficulty.h).
#include "platform/difficulty.h"

#include "common/log.h"
#include "platform/host.h"
#include "platform/settings.h"

#include <algorithm>
#include <cstdio>
#include <string>

namespace difficulty {
namespace {

// The presets, in percent: enemy life energy, enemy damage, EXP, zenny.
// - easy: a quarter less life energy shortens the fights, half the damage forgives mistakes, and
//   one and a half times the EXP and zenny levels the party and fills the wallet faster, so the
//   lead grows as the game goes on;
// - hard: fights last half as long again and every enemy attack hits half as hard again; the
//   rewards stay the original ones, so the party does not out-level the harder enemies.
struct Preset {
    int value[4];
};
constexpr Preset kPresets[3] = {
    {{75, 50, 150, 150}},    // easy
    {{100, 100, 100, 100}},  // normal
    {{150, 150, 100, 100}},  // hard
};

constexpr int kMin[4] = {25, 25, 0, 0};
constexpr int kMax[4] = {400, 400, 500, 500};

}  // namespace

int percent(int level, Value v) {
    const HostConfig& c = host_config();
    if (level == kCustom) {
        switch (v) {
            case kEnemyHp: return c.customEnemyHp;
            case kEnemyDamage: return c.customEnemyDamage;
            case kExp: return c.customExp;
            case kZenny: return c.customZenny;
        }
        return 100;
    }
    return kPresets[std::clamp(level, 0, 2)].value[v];
}

int percent(Value v) { return percent(host_config().difficulty, v); }

bool fights_original() { return percent(kEnemyHp) == 100 && percent(kEnemyDamage) == 100; }

bool fights_not_easier() { return percent(kEnemyHp) >= 100 && percent(kEnemyDamage) >= 100; }

int reward_limit(int life, int damage) { return std::max(life, damage); }

const char* level_name(int level) {
    static const char* const names[] = {"Easy", "Normal", "Hard", "Custom"};
    return names[std::clamp(level, 0, 3)];
}

int min_percent(Value v) { return kMin[v]; }
int max_percent(Value v) { return kMax[v]; }

void test_frame(unsigned frame) {
    for (const auto& [at, value] : host_config().testDifficulty) {
        if (frame != static_cast<unsigned>(at)) continue;
        int v[4] = {};
        bool valid = true;
        if (std::sscanf(value.c_str(), "%d/%d/%d/%d", &v[0], &v[1], &v[2], &v[3]) == 4) {
            static constexpr const char* kKeys[4] = {"enemy_hp", "enemy_damage", "exp", "zenny"};
            for (int i = 0; i < 4; ++i) valid = settings::apply(kKeys[i], std::to_string(v[i])) && valid;
            valid = settings::apply("difficulty", "custom") && valid;
        } else {
            valid = settings::apply("difficulty", value);
        }
        if (valid)
            log_info("test: difficulty %s after frame %u (enemy life energy %d %%, damage %d %%, EXP %d %%, zenny %d %%)",
                     level_name(host_config().difficulty), frame, percent(kEnemyHp), percent(kEnemyDamage), percent(kExp),
                     percent(kZenny));
        else
            log_warn("test: --test-difficulty: invalid difficulty \"%s\"", value.c_str());
    }
}

}  // namespace difficulty
