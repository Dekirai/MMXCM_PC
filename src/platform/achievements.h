// Achievements and play statistics (achievements.cpp): a local, read-only observer of the running
// game. Once per frame it reads what the game shows (the task list, the battle work, the status
// block, the event flags) and counts what happened: play time, battles and their outcome, enemies
// and bosses defeated, Action Triggers, Hyper Modes, Final Strikes, Axl's DNA changes, levels,
// zenny, the hidden treasures of the GBA radar, distance walked. Nothing is written to game memory
// and no game function with a side effect is called, so the game runs exactly as without it.
//
// The achievements unlock from these counters and from the story progress of the saves played;
// an unlocked achievement never locks again (loading an older save changes nothing). Everything is
// kept in save/achievements.json beside the executable (written through a temporary file).
// Automated runs track in memory only and never write the file or show a popup, unless
// --test-achievements asks for both.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace achievements {

// After the command line and settings are read: loads save/achievements.json.
void init();
// Every game frame (host_frame): samples the game state, unlocks, queues popups.
void frame();
// Host shutdown: writes the file once more.
void shutdown();

// The settings menu changed achievements / achievement_popups.
void apply_settings();

// The unlock popup over the game (overlay.cpp): true while one is shown.
bool popup_visible();
void draw_popup(float dpi);

// The Extras tab's achievement list and statistics (settings menu).
void draw_achievements();
void draw_statistics();
// --test-extras: where the story bosses' rows of the list drawn last start (window coordinates,
// ImGui::GetCursorPosY), for the page to scroll there.
float boss_rows_y();
float force_metal_rows_y();  // (the same for the first Force Metal achievement)
// Reset button of the Extras tab: every achievement locks and every statistic starts at zero.
void reset_all();

// The boss rush (bossrush.cpp) suspends the story statistics while it runs (its battles use a
// saved game's party, not the story) and reports its own feats.
void set_boss_rush_active(bool active);
struct RushResult {
    int bosses = 0;        // bosses defeated in this run
    int listSize = 0;      // bosses of the run's list
    bool finished = false;  // every boss of the list defeated
    bool full = false;      // the list held every story boss
    bool healed = false;    // the run healed between battles
    int retries = 0;        // the game's own retries used
    uint32_t frames = 0;    // total battle time
};
void boss_rush_progress(const RushResult& r);
// The story has shown the boss of this event battle as far as the statistics know: it was defeated
// in the story, or a game played got past `chapter` (or was cleared). The boss rush's list names a
// boss only then (or once a rush or the chosen save got there).
bool story_boss_seen(int battle, int chapter);

// --test-achievements: the achievement ids unlocked so far (test log).
std::string unlocked_list();

}  // namespace achievements
