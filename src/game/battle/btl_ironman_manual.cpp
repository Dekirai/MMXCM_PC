// The challenge rule Ironman (platform/challenge.h) at a defeat: work/tools/fixups.py inserts the calls
// (its HOOKS list, applied only where this file exists).
//
// - battle_event_die is where the game ends a battle it counts as lost (the party down; every random
//   battle and 116 of the 117 event battles: event battle 88 goes on with the story instead). Its first
//   frame ends the rule (challenge::battle_lost).
// - b_die_task draws the choice that follows: 0 Retry, 1 Load, 2 the title. For the battle that ended
//   Ironman Retry is grey and A on it plays the buzzer (the game's own refusal); the help line of Retry,
//   where the cursor starts, says what happened instead. Load and the title work as ever: the saves of the run load without the rule.
#include "game/battle/battle.h"

#include "common/log.h"
#include "game/port_text.h"
#include "game/sound.h"
#include "platform/challenge.h"

namespace {

const PortText kLost[2] = {
    {{"Ironman is lost: no Retry after this defeat.", "Ironman est perdu : pas de nouvel essai.",
      "Ironman ist verloren: kein neuer Versuch."},
     592},
    {{"Your saves go on without this rule.", "Vos sauvegardes continuent sans cette règle.",
      "Deine Spielstände laufen ohne die Regel weiter."},
     592},
};

}  // namespace

void challenge_battle_lost() { challenge::battle_lost(); }

u32 challenge_retry_color(s32 choice) { return choice == 0 && challenge::retry_blocked() ? 0x808080FFu : 0xFFFFFFFFu; }

bool challenge_retry_refused(s32 choice) {
    if (choice != 0 || !challenge::retry_blocked()) return false;
    Se_On(0, 3, 0);  // the buzzer, as the game's own refusals
    log_info("challenge: Retry refused (ironman)");
    return true;
}

bool challenge_retry_note(s32 choice) {
    if (choice != 0 || !challenge::retry_blocked()) return false;
    for (int i = 0; i < 2; ++i) disp_port_text(24, static_cast<s16>(24 + 28 * i), kLost[i], i ? 0 : 2, 2);
    return true;
}
