// The challenge rule Ironman (platform/challenge.h) at a defeat, and True Ironman on the memory card screen:
// work/tools/fixups.py inserts the calls (its HOOKS list, applied only where this file exists).
//
// - battle_event_die is where the game ends a battle it counts as lost (the party down; every random
//   battle and 116 of the 117 event battles: event battle 88 goes on with the story instead). Its first
//   frame ends the rule (challenge::battle_lost).
// - b_die_task draws the choice that follows: 0 Retry, 1 Load, 2 the title. For the battle that ended
//   Ironman Retry is grey and A on it plays the buzzer (the game's own refusal); the help line of Retry,
//   where the cursor starts, says what happened instead. Load and the title work as ever: the saves of the run load without the rule.
//   With True Ironman that battle ended the run (challenge::run_over): Load is refused the same way, the cursor starts
//   on the title, and the lines are there whatever it is on.
// - The saves of such a run are locked. On the memory card screen (mc_selection, opened by the title's Load and by the
//   Load after a defeat) A on one is refused as on an empty slot, and the text box says why; disp_mc marks it in the
//   list, where a cleared game's sign is, also when saving: its place can be saved over as any other.
#include "game/battle/battle.h"

#include "common/log.h"
#include "game/port_text.h"
#include "game/sound.h"
#include "platform/challenge.h"

namespace {

constexpr s32 kRetry = 0, kLoad = 1, kTitle = 2;  // b_die_task's choices

const PortText kLost[2] = {
    {{"Ironman is lost: no Retry after this defeat.", "Ironman est perdu : pas de nouvel essai.",
      "Ironman ist verloren: kein neuer Versuch."},
     592},
    {{"Your saves go on without this rule.", "Vos sauvegardes continuent sans cette règle.",
      "Deine Spielstände laufen ohne die Regel weiter."},
     592},
};
const PortText kOver[2] = {
    {{"True Ironman: this run is over.", "Ironman véritable : cette partie est finie.",
      "Echter Ironman: Dieser Durchgang ist vorbei."},
     592},
    {{"Its saves can no longer be loaded.", "Ses sauvegardes ne se chargent plus.",
      "Seine Spielstände lassen sich nicht mehr laden."},
     592},
};
// (the memory card screen: the text box, the mark beside a slot's row)
const PortText kLocked[2] = {
    {{challenge::kRunOverText, "Cette partie est finie (Ironman véritable).", "Dieser Durchgang ist vorbei (echter Ironman)."}, 536},
    {{"This file can no longer be loaded.", "Ce fichier ne se charge plus.", "Diese Datei lässt sich nicht mehr laden."}, 536},
};
const PortText kMark{{"Over", "Finie", "Ende"}, 40};

// The choice is not offered after this defeat.
bool blocked(s32 choice) { return choice == kRetry ? challenge::retry_blocked() : choice == kLoad && challenge::run_over(); }

}  // namespace

void challenge_battle_lost() { challenge::battle_lost(); }

s32 challenge_die_choice() { return challenge::run_over() ? kTitle : kRetry; }

u32 challenge_retry_color(s32 choice) { return blocked(choice) ? 0x808080FFu : 0xFFFFFFFFu; }

bool challenge_retry_refused(s32 choice) {
    if (!blocked(choice)) return false;
    Se_On(0, 3, 0);  // the buzzer, as the game's own refusals
    log_info("challenge: %s refused (%s)", choice == kLoad ? "Load" : "Retry", challenge::run_over() ? "True Ironman" : "ironman");
    return true;
}

bool challenge_retry_note(s32 choice) {
    const bool over = challenge::run_over();
    if (!over && !blocked(choice)) return false;
    for (int i = 0; i < 2; ++i) disp_port_text(24, static_cast<s16>(24 + 28 * i), (over ? kOver : kLost)[i], i ? 0 : 2, 2);
    return true;
}

bool challenge_card_refused(s32 slot) {
    if (!challenge::card_locked(slot)) return false;
    log_info("challenge: memory card slot %d not loaded: %s", static_cast<int>(slot) + 1, challenge::kRunOverText);
    return true;
}

bool challenge_card_note(s32 slot) {
    if (!challenge::card_locked(slot)) return false;
    const s16 x = port_language() ? 56 : 104;  // (disp_mc's)
    for (int i = 0; i < 2; ++i) disp_port_text(x, static_cast<s16>(344 + 28 * i), kLocked[i], i ? 0 : 2);
    return true;
}

bool challenge_card_mark(s32 slot, s16 y) {
    if (!challenge::card_locked(slot)) return false;
    disp_port_text(324, static_cast<s16>(y + 3), kMark, 2, 4, 16);
    return true;
}
