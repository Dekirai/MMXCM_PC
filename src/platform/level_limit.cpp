// The level limit of a New Game+ (level_limit.h).
#include "platform/level_limit.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/game.h"
#include "game/memory.h"
#include "platform/host.h"
#include "platform/new_game_plus.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

namespace level_limit {

namespace {

constexpr u32 kTable = 0x803282D8u;  // 99 rows of 20 bytes per character
constexpr u32 kRowSize = 20, kCharacterSize = kRowSize * static_cast<u32>(kOriginal);
constexpr int kCharacters = 7;
constexpr u32 kStepExp = 65535;  // of a step above level 99, as of the original's from level 50 on
constexpr int kLife = 2, kPower = 4, kArmor = 5, kShield = 6, kSpeed = 7, kErosion = 9;  // s16 indices of a row
constexpr u32 kStatus = 0x804A2CA8u, kStatusSize = 212;  // a status block per character: +0 level, +4 id, +8 EXP
constexpr s16 kClearedFlag = 1926;                       // s_result: set at the ending

struct Row {
    u32 exp;
    s16 gain[8];  // (index 2..9 of the row's s16)
};
static_assert(sizeof(Row) == kRowSize);

u32 original_row(int id, int step) {
    return kTable + kCharacterSize * static_cast<u32>(id) + kRowSize * static_cast<u32>(step);
}

s16 original_gain(int id, int step, int index) { return mem<s16>(original_row(id, step) + 2u * static_cast<u32>(index)); }

// Step 99 (to level 100) and on: twenty steps of the character's own over and over, taken so that the
// last digit of the level stays the same.
void make_row(Row& r, int id, int step) {
    const int middle = 40 + (step - 90) % 20;           // to levels 41..60: 99 -> 49, 110 -> 40
    const int late = 79 + (step - kOriginal) % 20;      // to levels 80..99: 99 -> 79
    r.exp = kStepExp;
    const auto set = [&](int index, int from) { r.gain[index - 2] = original_gain(id, from, index); };
    r.gain[3 - 2] = r.gain[8 - 2] = 0;
    set(kLife, middle + 10);
    set(kPower, middle);
    set(kArmor, middle);
    set(kShield, middle);
    set(kSpeed, late);
    set(kErosion, late);
}

u32 block(int id) { return kStatus + kStatusSize * static_cast<u32>(id); }

// A cleared New Game+ with a character above level 99. The count of cleared games and the flag alone do not
// tell it from a first game whose last boss was beaten twice; the level does: no first game gives it.
bool cleared_above_original() {
    if (g_word21BC < 2 || !check_flag(kClearedFlag)) return false;
    for (int id = 0; id < kCharacters; ++id)
        if (mem<s32>(block(id)) > kOriginal && mem<s32>(block(id) + 4) == id) return true;
    return false;
}

}  // namespace

bool available() { return ngplus::current_cycle() >= 2 || cleared_above_original(); }

s32 now() { return host_config().ngplusLevelLimit > kOriginal && available() ? kRaised : kOriginal; }

bool reached(s32 level) { return level >= now(); }

u32 row(s32 id, s32 level) {
    static Row made[kCharacters][kRaised - kOriginal];
    const int who = std::clamp(id, 0, kCharacters - 1);
    const int step = std::clamp(level, 0, kRaised - 1);
    if (step < kOriginal) return original_row(who, step);
    Row& r = made[who][step - kOriginal];
    make_row(r, who, step);
    return static_cast<u32>(reinterpret_cast<uintptr_t>(&r));
}

s32 exp_total(s32 id, s32 level) {
    u32 sum = 0;
    for (s32 i = 0; i < std::min(level, kRaised); ++i) sum += i < kOriginal ? mem<u32>(row(id, i)) : kStepExp;
    return static_cast<s32>(sum);
}

s32 exp_to_next(s32 id, s32 level, s32 exp) { return reached(level) ? 0 : std::max(0, exp_total(id, level + 1) - exp); }

s32 exp_gauge(s32 id, s32 level, s32 exp) {
    if (reached(level)) return 0;
    const s32 step = mem<s32>(row(id, level));
    return step > 0 ? static_cast<s32>(std::clamp<s64>(160ll * (exp - exp_total(id, level)) / step, 0, 160)) : 0;
}

// ---------------------------------------------------------------- the self-test

namespace {

constexpr u32 kMaster = 0x804A2060u, kMasterSize = 0x1898;
constexpr u32 kStartTable = 0x80327C38u;  // pl_add: a status block with the starting values per character
constexpr u32 kErosionBorne = 200;        // in a status block
constexpr s32 kExpMax = 9999999;
const char* const kNames[kCharacters] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

struct Stats {
    s32 level, exp, life, power, armor, shield, speed, erosion;
    bool operator==(const Stats&) const = default;
};

Stats stats_of(int id) {
    const u32 b = block(id);
    return {mem<s32>(b),      mem<s32>(b + 8),  mem<s32>(b + 20), mem<s32>(b + 32),
            mem<s32>(b + 36), mem<s32>(b + 40), mem<s32>(b + 44), mem<s32>(b + kErosionBorne)};
}

void start_block(int id) {
    std::memcpy(&G<u8>(block(id)), &G<u8>(kStartTable + kStatusSize * static_cast<u32>(id)), kStatusSize);
}

}  // namespace

void write_table(const char* path) {
    std::ofstream out(path, std::ios::trunc);
    int failed = 0, checks = 0;
    const auto line = [&](const char* format, ...) {
        char b[256];
        va_list args;
        va_start(args, format);
        std::vsnprintf(b, sizeof(b), format, args);
        va_end(args);
        out << b << "\n";
    };
    const auto check = [&](bool ok, const char* what, int id, int level) {
        ++checks;
        if (ok) return;
        ++failed;
        line("FAILED: %s (%s, level %d)", what, id >= 0 ? kNames[id] : "-", level);
    };
    std::vector<u8> master(&G<u8>(kMaster), &G<u8>(kMaster) + kMasterSize);
    HostConfig& cfg = host_config();
    const int option = cfg.ngplusLevelLimit;

    // the limit in force: the option, the cycle (the count of cleared games), flag 1926 of a cleared game
    // and there a character above level 99
    const auto game = [&](int limit, s32 clears, bool cleared) {
        cfg.ngplusLevelLimit = limit;
        g_word21BC = clears;
        if (cleared) flag_on(kClearedFlag);
        else flag_off(kClearedFlag);
    };
    for (int id = 0; id < kCharacters; ++id) start_block(id);
    for (int limit : {99, 150})
        for (s32 clears = 0; clears < 4; ++clears)
            for (bool cleared : {false, true})
                for (int above = -1; above < kCharacters; ++above) {  // (this character at level 100, the others below)
                    game(limit, clears, cleared);
                    if (above >= 0) mem<s32>(block(above)) = kOriginal + 1;
                    const bool higher = limit == 150 && (cleared ? clears > 1 && above >= 0 : clears > 0);
                    check(now() == (higher ? kRaised : kOriginal), "the limit in force", above, limit);
                    if (above >= 0) mem<s32>(block(above)) = kOriginal;
                }

    line("New Game+ level limit: the steps and stats of every character (starting values, no equipment)");
    for (int id = 0; id < kCharacters; ++id) {
        start_block(id);
        Stats s = stats_of(id);
        line("");
        line("%s", kNames[id]);
        line("level     step      EXP | gains life power armor shield speed erosion | stats life power armor shield speed erosion");
        game(150, 1, false);
        const s32 startLevel = s.level;
        s32 lastTotal = -1;
        for (s32 level = 1; level <= kRaised; ++level) {
            const u32 r = row(id, level - 1);
            const auto gain = [&](int index) { return static_cast<int>(mem<s16>(r + 2u * static_cast<u32>(index))); };
            if (level - 1 < kOriginal) check(r == original_row(id, level - 1), "not the game's row", id, level);
            const s32 total = exp_total(id, level);
            check(total >= lastTotal && total <= kExpMax, "the EXP total", id, level);
            check(level == 1 || total == lastTotal + mem<s32>(r), "the EXP total is not the sum", id, level);
            lastTotal = total;
            for (int index : {kLife, kPower, kArmor, kShield, kSpeed, kErosion}) check(gain(index) >= 0, "a loss", id, level);
            if (level > startLevel) {
                pl_lvup(id, level);
                const Stats n = stats_of(id);
                check(n.level == level && n.life == s.life + gain(kLife) && n.power == s.power + gain(kPower) &&
                          n.armor == s.armor + gain(kArmor) && n.shield == s.shield + gain(kShield) &&
                          n.speed == s.speed + gain(kSpeed) && n.erosion == s.erosion + gain(kErosion),
                      "a level-up does not add the step", id, level);
                s = n;
            }
            check(s.life < 9999 && s.power < 999 && s.armor < 999 && s.shield < 999 && s.speed < 200 && s.erosion < 100,
                  "at one of the game's limits", id, level);
            line("%5d %8d %8d | %10d %5d %5d %6d %5d %7d | %10d %5d %5d %6d %5d %7d", level, static_cast<int>(mem<s32>(r)),
                 static_cast<int>(total), gain(kLife), gain(kPower), gain(kArmor), gain(kShield), gain(kSpeed), gain(kErosion),
                 static_cast<int>(s.life), static_cast<int>(s.power), static_cast<int>(s.armor), static_cast<int>(s.shield),
                 static_cast<int>(s.speed), static_cast<int>(s.erosion));
        }
        // the game's own loop (a joining character, the cheat) from the start in one go
        const auto loop = [&](s32 exp) {
            start_block(id);
            mem<s32>(block(id) + 8) = exp;
            pl_status_set(id);
            return stats_of(id);
        };
        s.exp = exp_total(id, kRaised);
        check(loop(s.exp) == s, "pl_status_set and single level-ups differ", id, kRaised);
        check(loop(s.exp - 1).level == kRaised - 1, "one EXP less is not one level less", id, kRaised);
        check(loop(kExpMax).level == kRaised, "the most EXP is not the limit", id, kRaised);
        check(exp_to_next(id, kRaised, kExpMax) == 0 && exp_gauge(id, kRaised, kExpMax) == 0, "EXP to the next level at the limit", id, kRaised);
        check(exp_to_next(id, 99, kExpMax) == 0 && exp_gauge(id, 99, kExpMax) == 160, "surplus EXP at 99", id, 99);
        check(exp_to_next(id, 99, exp_total(id, 99)) == static_cast<s32>(kStepExp), "EXP to level 100", id, 99);
        game(99, 1, false);
        check(loop(kExpMax).level == kOriginal, "above 99 with the option off", id, 99);
        check(exp_to_next(id, 99, kExpMax) == 0 && exp_gauge(id, 99, kExpMax) == 0, "the end at 99", id, 99);
        check(exp_to_next(id, 120, kExpMax) == 0 && exp_gauge(id, 120, kExpMax) == 0, "a level above the limit", id, 120);
        game(150, 0, false);
        check(loop(kExpMax).level == kOriginal, "above 99 in a first game", id, 99);
        // damaged saves: any level gives a row of the table, and a level above the limit is left alone
        game(150, 1, false);
        for (s32 bad : {-2147483647 - 1, -5, 0, 150, 151, 255, 9999, 2147483647}) {
            const u32 r = row(id, bad);
            check(r == row(id, bad < 0 ? 0 : std::min<s32>(bad, kRaised - 1)), "a damaged level's row", id, bad);
            check(exp_total(id, bad) >= 0 && exp_total(id, bad) <= exp_total(id, kRaised), "a damaged level's EXP", id, bad);
            if (bad < kRaised) continue;
            start_block(id);
            mem<s32>(block(id)) = bad;
            const Stats before = stats_of(id);
            pl_status_set(id);
            check(before == stats_of(id), "a damaged level gained", id, bad);
        }
    }
    line("");
    line("%d checks, %d failed", checks, failed);
    cfg.ngplusLevelLimit = option;
    std::memcpy(&G<u8>(kMaster), master.data(), master.size());
    log_info("test: level table written to %s: %d checks, %d failed", path, checks, failed);
}

}  // namespace level_limit
