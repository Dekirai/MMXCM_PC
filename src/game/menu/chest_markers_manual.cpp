// port: chest markers on the field minimap (setting chest_markers; a row of the Extras page "Hints and
// markers", pause_ext_manual.cpp).
//
// The game's minimap already marks the unopened chests of the area it shows, faintly: make_itembox
// (gimmick.cpp) enters each closed chest into the minimap's table (the itembox task's MINIMAP_TBL at
// +152: type 0, orientation -1, x and z at +160 / +164), and disp_minimap_3d draws it as the "cube"
// model at scale 1, flat, in the cyan of an open door (a square of 2 or 3 pixels); opening the chest
// (itembox mode 1) takes it out of the table. Hidden items (gba_itembox, the GBA Treasure Radar's) get
// no mark: the radar is the game's way to find them.
//
// With the setting on, the minimap task (minimap_manual.cpp) calls chest_markers_draw right after
// disp_minimap_3d, and the same chests get a mark that stands out: a gold diamond with a dark rim (the
// same "cube" model, turned by 45 degrees and larger, a little above the game's marks), its gold
// brightening and dimming slowly. So the markers live in the minimap's own window and placement (the
// right screen edge's tag, the minimap's fade, its zoom) and show only where the game shows its
// minimap: never in battles, cut scenes or menus.
//
// Which chests (no more than the game shows): every closed chest the game built in the area the player
// walks in, the ones its own minimap marks. The chests are found as the game's tasks (prio 0x24260000,
// told apart from doors and stoppers by the MINIMAP_TBL fields make_itembox writes and the closed
// state +216 = 1), not through the table: its 32 slots can fill up, and remove_minimap_tbl only clears
// the first 28 (the original's loop), so a chest opened from a late slot keeps its cyan square while
// its marker goes at once. Nothing here writes game memory; the matrices are port memory.
#include "game/menu/menu.h"
#include "game/menu/menu_manual.h"

#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "platform/host.h"

#include <cstdint>

namespace {

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] the list head
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kChestPrio = 0x24260000u;  // make_itembox's (doors and stoppers share it)
constexpr int kMaxMarks = 48;

// A diamond and its rim per chest; the draw commands keep pointers to them until the frame is drawn.
MATRIX g_mark[kMaxMarks][2];
int g_tick = 0;  // the gold's brightness cycle (64 frames), held while the game is paused

bool in_pool(const task_st* t) {
    const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
    return a >= kTaskPool && a < kTaskPoolEnd;
}

// A closed chest: what make_itembox wrote for one (the minimap entry's type 0 and orientation -1, its
// x and z copied from the task's position, a kind 0, 1, 2 or 4) and itembox's closed flag.
bool closed_chest(const task_st* t) {
    if (t->prio != kChestPrio) return false;
    const s32 kind = t->at<s32>(40);
    if (kind != 0 && kind != 1 && kind != 2 && kind != 4) return false;
    if (t->at<s32>(216) != 1) return false;
    if (t->at<s16>(154) != -1 || t->at<s16>(156) != 0) return false;
    return t->at<f32>(160) == t->at<f32>(60) && t->at<f32>(164) == t->at<f32>(68);
}

// (the game's marks lie at y -100 over the map at 0, seen from above at -30000 or -39000: the markers
// lie a little higher, so they cover the chest's cyan square and the view cone)
void place(MATRIX* m, f32 scale, f32 x, f32 y, f32 z) {
    unit_matrix(m);
    scale_matrix(scale, 0.0f, scale, m);
    rot_y_matrix(0x2000, m);  // 45 degrees: a diamond
    trans_matrix(x, y, z, m);
}

}  // namespace

void chest_markers_draw(u8* work) {
    if (!host_config().chestMarkers) return;
    const u32 alpha = static_cast<u32>(at<s16>(work, 8)) & 0xFFu;  // the minimap's fade (0..255)
    if (!g_pauseCount) g_tick = (g_tick + 1) & 63;
    const u32 wave = static_cast<u32>(g_tick < 32 ? g_tick : 63 - g_tick);  // 0..31..0
    const u32 gold = 0xFF000000u | ((0xA8u + wave * 2u) << 16) | ((wave * 2u) << 8) | alpha;
    const u32 rim = 0x18100000u | alpha;
    const u64 cube = name2id("cube");
    int n = 0;
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int count = 0; count < 256 && n < kMaxMarks && in_pool(t) && t->next != end; ++count, t = t->next) {
        if (!closed_chest(t)) continue;
        const f32 x = t->at<f32>(60), z = t->at<f32>(68);
        place(&g_mark[n][0], 2.8f, x, -130.0f, z);
        place(&g_mark[n][1], 2.0f, x, -160.0f, z);
        // (commands of one priority are drawn last queued first: the diamond goes in before its rim)
        disp_mdl2(&g_mark[n][1], cube, gold, 3, -17, 0, 0.0f, 0.0f, 0);
        disp_mdl2(&g_mark[n][0], cube, rim, 3, -17, 0, 0.0f, 0.0f, 0);
        ++n;
    }
}
