// The Extras tab of the settings menu: the achievements with their tracking options, the play
// statistics, the enemy lexicon, the boss rush, New Game+ and the randomizer (achievements.h,
// lexicon.h, bossrush.h, new_game_plus.h, randomizer.h). Watching the game never changes it; only the
// boss rush's and New Game+'s Start buttons do, from the title screen, and the randomizer's options,
// at the next new game.
#include "platform/achievements.h"
#include "platform/bossrush.h"
#include "platform/lexicon.h"
#include "platform/new_game_plus.h"
#include "platform/overlay.h"
#include "platform/randomizer.h"
#include "platform/settings.h"

#include <imgui.h>

namespace settings_tabs {

void scroll_extras(int section);  // (below; overlay.h)

namespace {

int g_scrollTo = -1;  // --open-settings / --test-extras: 0 statistics, 1 boss rush, 2 the list's end,
                      // 3 the story bosses' achievements, 4 the Force Metal achievements, 5 the top,
                      // 6 the enemy lexicon, 7 the lexicon's details, 8 New Game+, 9 the randomizer
int g_scrollFrames = 0;

void anchor(int section, float ratio = 0.0f) {
    if (g_scrollTo != section || g_scrollFrames <= 0) return;
    ImGui::SetScrollHereY(ratio);
    if (--g_scrollFrames == 0) g_scrollTo = -1;
}

}  // namespace

void draw_extras() {
    // (an anchor follows its section's title: SetScrollHereY scrolls to the item before it)
    if (g_scrollTo == 5 && g_scrollFrames > 0) {
        ImGui::SetScrollY(0.0f);
        if (--g_scrollFrames == 0) g_scrollTo = -1;
    }
    // (what the player may look for here: the field menu's Extras, a book of its own, and the sections
    // at the end of this page)
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("The field menu (Y) has an Extras entry of its own: ten save slots, the checklist, challenges and "
                        "badges, equipment sets, more options and records.");
    ImGui::PopTextWrapPos();
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("On this page:");
    static const struct {
        const char* name;
        int section;
    } kJumps[] = {{"Boss rush", 1}, {"New Game+", 8}, {"Randomizer", 9}};
    for (const auto& j : kJumps) {
        ImGui::SameLine();
        ImGui::PushID(j.section);  // (the section titles have the same words)
        if (ImGui::SmallButton(j.name)) scroll_extras(j.section);
        ImGui::PopID();
    }
    ImGui::SeparatorText("Achievements");
    achievements::draw_achievements();
    if ((g_scrollTo == 3 || g_scrollTo == 4) && g_scrollFrames > 0) {
        const float y = g_scrollTo == 3 ? achievements::boss_rows_y() : achievements::force_metal_rows_y();
        ImGui::SetScrollFromPosY(y - ImGui::GetScrollY(), 0.0f);
        if (--g_scrollFrames == 0) g_scrollTo = -1;
    }
    ImGui::SeparatorText("Statistics");
    anchor(0);
    anchor(2, 1.0f);
    achievements::draw_statistics();
    ImGui::SeparatorText("Enemy lexicon");
    anchor(6);
    lexicon::draw();
    if (g_scrollTo == 7 && g_scrollFrames > 0) {
        ImGui::SetScrollFromPosY(lexicon::details_y() - ImGui::GetScrollY(), 0.0f);
        if (--g_scrollFrames == 0) g_scrollTo = -1;
    }
    ImGui::SeparatorText("Boss rush");
    anchor(1);
    bossrush::draw_extras();
    ImGui::SeparatorText("New Game+");
    anchor(8);
    ngplus::draw_extras();
    ImGui::SeparatorText("Randomizer");
    anchor(9);
    randomizer::draw_extras();
}

void reset_extras() {
    for (const char* key : {"achievements", "achievement_popups", "lexicon_names", "boss_rush_party", "boss_rush_heal",
                            "ngplus_enemies", "ngplus_level_limit"})
        settings::reset(key);
    achievements::apply_settings();
    randomizer::reset_settings();
}

void scroll_extras(int section) {
    g_scrollTo = section;
    g_scrollFrames = 4;
}

}  // namespace settings_tabs
