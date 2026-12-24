// Boss rush (bossrush.cpp): the story bosses in story order, back to back, with the party of a
// saved game, started from the title screen (the Extras tab of the settings menu).
//
// The party, levels, equipment and items come from the quick save or the autosave slot
// (quicksave.h; the memory card is never read or written): the game has no table of the party a
// boss is meant to be fought with, while a saved game holds exactly what the player built. The
// rush holds the bosses of the chapters the slot's save has cleared (all of them for a cleared
// game), so it never shows a boss the save has not reached; the Extras tab's list of best times
// names a boss only once the player has met it (a rush, the slot, the story statistics).
//
// The game runs each boss as the story does: g_gameMode 8 with g_gameMode2 = 0x10000000 | event
// battle, through gamemain and make_battle, with its own result screen and its own retry after a
// loss. Between two frames, once a battle handed its next mode to gamemain (battle_in_fin), the
// next boss replaces that mode (after the game's bed recovery when "heal between battles" is on);
// after the last boss or a loss the game goes back to the title the way a game over's Continue
// does, and the game state from before the rush comes back (the master work area was copied when
// the rush started). A reset during the rush or on its way back restores it as soon as the title
// is up; nothing is restored while gamemain runs. Nothing of the rush reaches the memory card,
// the quick save slots or the story; the best times are kept in save/bossrush.json.
#pragma once

namespace bossrush {

// After the command line was read (test switches) and the best times file.
void init();
// Every frame (host_frame), between two game frames.
void frame();

// Hooks in the game code (port additions, inert unless a boss rush starts or ends).
// title_task, while the title waits or shows the Challenges window (quicksave::title_ready): a requested rush
// applies its party and the first boss; true: the title goes on into the game.
bool title_start();
// title_task's load step with g_gameMode2 -2: the rush ended; the game state from before it comes
// back and the title shows its menu again (true) instead of the memory card's load screen.
bool title_return();

bool active();  // a rush runs (from its start at the title until the title is back)

// The live timer over the game while a rush's game runs (gamemain; not after a reset on its way to
// the title) (overlay.cpp; the window only).
bool hud_visible();
void draw_hud(float dpi);

// The Extras tab's boss rush section (settings menu).
void draw_extras();

// Test switches (host.cpp pause loop): the results window's picture and its closing.
void test_paused_frame();

}  // namespace bossrush
