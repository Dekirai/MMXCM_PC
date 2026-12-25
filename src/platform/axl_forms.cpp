// Axl's forms boss by boss (axl_forms.h).
#include "platform/axl_forms.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/battle/battle_manual.h"
#include "game/memory.h"
#include "platform/challenge.h"
#include "platform/host.h"

#include <bit>
#include <cstring>

namespace axl_forms {
namespace {

constexpr int kAxl = 6;
constexpr u32 kWord = 0x804A3280u;     // u16: the forms, a bit each; in the high byte the locked ones
constexpr u32 kNoted = 0x804A328Eu;    // u16: the ones the next results screen gives
constexpr u32 kParty = 0x804A3294u;    // u8 number of members, then their ids
constexpr u32 kEventBattles = 0x803242E8u;  // the event battles' records (story_bosses.cpp)
constexpr int kEventBattleCount = 117;

struct Boss {
    s16 enemy;
    u8 form;
    const char* name;
};
constexpr Boss kBosses[kForms] = {{22, 0x01, "Wild Jango"},   {23, 0x02, "Silver Horn"},   {25, 0x04, "Mad Nautilus"},
                                  {26, 0x08, "Mach Jentra"},  {28, 0x10, "Incentas"},      {38, 0x20, "Depth Dragoon"},
                                  {40, 0x40, "Rafflesian"},   {39, 0x80, "Ninetails"}};

bool g_test = false;  // (check)

bool on() { return g_test || (challenge::boss_forms() && challenge::solo_fighter() == kAxl); }
u32 open() { return mem<u16>(kWord) & 0xFFu & ~locked(); }

std::string names(u32 forms) {
    std::string s;
    for (const Boss& b : kBosses)
        if (forms & b.form) s += (s.empty() ? "" : ", ") + std::string(b.name);
    return s.empty() ? "none" : s;
}

}  // namespace

u32 locked() { return on() ? mem<u16>(kWord) >> 8 : 0u; }
int count() { return std::popcount(open()); }
bool none(s32 id) { return id == kAxl && on() && !open(); }

void start() {
    const u32 w = mem<u16>(kWord);
    if (on()) {
        // (a New Game+ can bring forms along, also noted ones: he learns them all again)
        mem<u16>(kWord) = static_cast<u16>((w & 0xFF) * 0x101u);
        mem<u16>(kNoted) = 0;
        if (!g_test) log_info("axl's forms: none from the start, boss by boss (locked: %s)", names(locked()).c_str());
    } else if (w >> 8) {
        all();  // (a New Game+ from the save of such a run)
    }
}

bool beaten(s32 enemy) {
    for (const Boss& b : kBosses) {
        if (b.enemy != enemy || !(locked() & b.form)) continue;
        mem<u16>(kNoted) |= b.form;
        if (!g_test) log_info("axl's forms: the battle against %s is over, the next results give his form (frame %u)", b.name, host_frame_count());
        return true;
    }
    return false;
}

void learned(s32 id, u32 forms) {
    if (id != kAxl || !on()) return;
    mem<u16>(kWord) &= static_cast<u16>(~(forms << 8));
    if (!g_test) log_info("axl's forms: learned %s; he has %s (frame %u)", names(forms).c_str(), names(open() | forms).c_str(), host_frame_count());
}

void all() {
    const u16 forms = static_cast<u16>(mem<u16>(kWord) & 0xFF);
    mem<u16>(kWord) = forms;
    mem<u16>(kNoted) &= static_cast<u16>(~forms);  // (the results screen would announce one he has)
    if (!g_test) log_info("axl's forms: as in the original game: %s", names(forms).c_str());
}

std::string check() {
    const u16 word = mem<u16>(kWord), noted = mem<u16>(kNoted);
    u8 party[8];
    std::memcpy(party, &G<u8>(kParty), sizeof(party));
    constexpr u8 kAlone[8] = {1, kAxl};
    std::memcpy(&G<u8>(kParty), kAlone, sizeof(kAlone));
    std::string wrong;
    const auto expect = [&](bool ok, const std::string& what) {
        if (!ok && wrong.empty()) wrong = "Axl's forms: " + what;
    };
    u16 original[kEventBattleCount] = {};  // the word after each battle, without the choice
    for (const bool byBoss : {false, true}) {
        g_test = byBoss;
        b_pl06_act_trg_lv_init();
        mem<u16>(kNoted) = 0;
        start();
        expect(open() == (byBoss ? 0u : 7u) && none(kAxl) == byBoss, "at the start");
        u32 due = open();
        const auto results = [&] {  // (battle_result, case 7)
            if (const u16 n = mem<u16>(kNoted)) {
                axl_forms_learned(kAxl, n);
                mem<u16>(kWord) |= n;
                mem<u16>(kNoted) = 0;
            }
        };
        for (int b = 0; b < kEventBattleCount; ++b) {
            const u32 record = mem<u32>(kEventBattles + 4u * static_cast<u32>(b));
            if (!record) continue;
            const std::string at = " at battle " + std::to_string(b);
            for (u32 e = 0; e < 4; ++e) {  // (battle_event_fin)
                const s32 enemy = mem<s16>(record + 20 + 2 * e);
                b_pl06_act_trg_lv_check(enemy);
                for (const Boss& boss : kBosses) {
                    if (boss.enemy != enemy) continue;
                    if (byBoss) expect(!(due & boss.form), std::string(boss.name) + " a second time" + at);
                    due |= boss.form;
                }
            }
            if (mem<u8>(record + 92 + 19) != 1) {  // (the victory's action: 1 has no results screen)
                results();
                expect(open() == due, "other forms than the beaten bosses'" + at);
            }
            const u16 forms = mem<u16>(kWord) & 0xFF;
            if (!byBoss) original[b] = forms;
            else expect(forms == original[b], "not the original's under the locks" + at);
        }
        results();
        expect(open() == 0xFF && !locked() && count() == kForms, "not all of them at the end");
    }
    // (the choice given up: at once what the original has, and nothing announced twice)
    b_pl06_act_trg_lv_init();
    start();
    beaten(22);
    all();
    expect(open() == 7 && !mem<u16>(kNoted), "given up");
    g_test = false;
    std::memcpy(&G<u8>(kParty), party, sizeof(party));
    mem<u16>(kWord) = word;
    mem<u16>(kNoted) = noted;
    return wrong;
}

}  // namespace axl_forms
