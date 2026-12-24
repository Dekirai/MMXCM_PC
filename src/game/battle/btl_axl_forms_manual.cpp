// Axl's forms boss by boss, the game's side (platform/axl_forms.h). work/tools/fixups.py inserts the calls into the
// translated functions (its HOOKS list); outside such a run every one of them changes nothing.
//
// pl06_act_trg and pl06_act_trg_disp take a locked form for one he does not have: "????" in the list, and stopping at
// it is the game's own miss. battle_result unlocks what it adds to the forms and shows its own message. The field
// menu's page of skills (subwin_status2_menu) lists the forms he has.
//
// Without any form the Action Trigger would only ever miss, so it is not available: the navigator has it grey
// (disp_navi, btl_cockpit_manual.cpp) and R gives the buzzer (b_player_turn), both as with too little Weapon Energy.
// A line below the navigator says why for a moment, and so does the page of skills.
#include "game/battle/battle.h"

#include "common/log.h"
#include "game/engine.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/axl_forms.h"
#include "platform/host.h"

namespace {

constexpr s32 kAxl = 6;
constexpr s32 kFirstFormRow = 1;  // the page of skills: DNA Change, then the forms from the lowest bit on
constexpr u32 kNoteFrames = 180;  // how long the line stays
constexpr s16 kNoteX1 = 616, kNoteY = 104, kNoteH = 38, kNoteW = 276;  // (clear of its badge)
constexpr s16 kPrioBack = 8, kPrioFront = 7;  // (as auto battle's badge)
constexpr u32 kBackColor = 0x00081CC0u;

const PortText kNoForm{{"Axl has no form yet.", "Axl n'a encore aucune forme.", "Axl hat noch keine Form."}, kNoteW - 16};
const PortText kHowTo{{"Eight bosses give him one each.", "Huit boss lui en donnent une.", "Acht Bosse geben ihm je eine."},
                      kNoteW - 16};

u32 g_refusedAt = 0;  // (the frame + 1 of the last refusal, 0: none)

}  // namespace

u32 axl_forms_locked() { return axl_forms::locked(); }

void axl_forms_learned(s32 id, u32 forms) { axl_forms::learned(id, forms); }

bool axl_trigger_none(u32 unit) { return axl_forms::none(mem<s16>(unit + 2)); }

bool axl_trigger_refused(const u8* unit) {
    if (!axl_forms::none(at<s16>(unit, 2))) return false;
    g_refusedAt = host_frame_count() + 1;
    log_info("axl's forms: the Action Trigger is refused, he has none yet (frame %u)", host_frame_count());
    return true;
}

void axl_trigger_note_draw(u32 cockpitFlags) {
    if (!g_refusedAt) return;
    // (with the navigator: a command ends it too)
    if (!(cockpitFlags & 2) || host_frame_count() - (g_refusedAt - 1) > kNoteFrames) {
        g_refusedAt = 0;
        return;
    }
    const s32 edge = hud_edge(kHudRight);
    disp_panel(kNoteX1 - kNoteW, kNoteY, kNoteX1, kNoteY + kNoteH, kBackColor, 18, kPrioBack);
    disp_port_text(kNoteX1 - kNoteW / 2, kNoteY + 2, kNoForm, 1, kPrioFront, 16, TextAlign::kCenter);
    disp_port_text(kNoteX1 - kNoteW / 2, kNoteY + 19, kHowTo, 0, kPrioFront, 16, TextAlign::kCenter);
    hud_edge(edge);
}

bool axl_form_hidden(s32 id, s32 row) {
    return id == kAxl && row >= kFirstFormRow && ((axl_forms::locked() >> (row - kFirstFormRow)) & 1u);
}

void axl_forms_status_note(s32 id, s16 x, s16 y) {
    if (!axl_forms::none(id)) return;
    constexpr s16 kRow = 27, kSmall = 4;  // (a row of the list each, the small font in its middle)
    disp_port_text(x, static_cast<s16>(y + kSmall), kNoForm, 0, 4, 16);
    disp_port_text(x, static_cast<s16>(y + kRow + kSmall), kHowTo, 0, 4, 16);
}
