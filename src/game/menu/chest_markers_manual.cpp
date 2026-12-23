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
// disp_minimap_3d, and the same chests get a mark that stands out: a diamond with a dark rim (the same
// "cube" model, turned by 45 degrees and larger, a little above the game's marks) in the colour of the
// chest's crystal, brightening and dimming slowly. The crystal's colour is the chest's kind (itembox
// +40; effect 43 picks its texture by it): 0 blue, 1 green, 2 pink, 4 yellow. So the markers live in the minimap's own window and placement (the
// right screen edge's tag, the minimap's fade, its zoom) and show only where the game shows its
// minimap: never in battles, cut scenes or menus.
//
// Which chests (no more than the game shows): every closed chest the game built in the area the player
// walks in, the ones its own minimap marks. The chests are found as the game's tasks, by their function
// (gimmick.cpp itembox_closed: an itembox task in the closed state +216 = 1; not by their work data,
// which make_task leaves as the slot's last task wrote it), not through the table: its 32 slots can
// fill up, and remove_minimap_tbl only clears the first 28 (the original's loop), so a chest opened
// from a late slot keeps its cyan square while its marker goes at once. The marks stop when the frame's
// draw commands reach 480 (battle_info's budget: once the 576 are used up, alloc_cmd hands out its last
// one again and again). Nothing here writes game memory; the matrices are port memory.
#include "game/menu/menu.h"
#include "game/menu/menu_manual.h"

#include "game/game.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "platform/host.h"

#include <cstdint>

namespace {

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] the list head
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kCmdCount = 0x805ABBD0u;  // gclib.cpp g_cmdCount
constexpr int kCmdBudget = 480;         // as battle_info's (btl_info_manual.cpp)
constexpr int kMaxMarks = 48;

// A diamond and its rim per chest; the draw commands keep pointers to them until the frame is drawn.
MATRIX g_mark[kMaxMarks][2];
int g_tick = 0;  // the brightness cycle (64 frames), held while the game is paused

// The marker of a chest of `kind`: its crystal's colour (stronger than the crystal's own, as the lines
// over the minimap's window darken it), with `wave` 0..31 brightened by up to a quarter towards white.
u32 crystal(s32 kind, u32 wave, u32 alpha) {
    const u32 c = kind == 0 ? 0x2890FFu : kind == 1 ? 0x80FF00u : kind == 2 ? 0xFF38D0u : 0xFFD000u;
    u32 out = 0;
    for (int shift = 16; shift >= 0; shift -= 8) {
        const u32 v = c >> shift & 0xFFu;
        out = out << 8 | (v + (0xFFu - v) * wave / 124u);
    }
    return out << 8 | alpha;
}

bool in_pool(const task_st* t) {
    const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
    return a >= kTaskPool && a < kTaskPoolEnd;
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
    const u32 rim = 0x18100000u | alpha;
    const u64 cube = name2id("cube");
    int n = 0;
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int count = 0; count < 256 && n < kMaxMarks && in_pool(t) && t->next != end; ++count, t = t->next) {
        if (!itembox_closed(t)) continue;
        if (mem<u16>(kCmdCount) + 2 > kCmdBudget) break;  // (two commands per chest)
        const f32 x = t->at<f32>(60), z = t->at<f32>(68);
        place(&g_mark[n][0], 2.8f, x, -130.0f, z);
        place(&g_mark[n][1], 2.0f, x, -160.0f, z);
        // (commands of one priority are drawn last queued first: the diamond goes in before its rim)
        disp_mdl2(&g_mark[n][1], cube, crystal(t->at<s32>(40), wave, alpha), 3, -17, 0, 0.0f, 0.0f, 0);
        disp_mdl2(&g_mark[n][0], cube, rim, 3, -17, 0, 0.0f, 0.0f, 0);
        ++n;
    }
}
