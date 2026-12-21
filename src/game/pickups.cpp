// port: the game's pickups (pickups.h). The tables are the game's own, in main.dol:
// - the area table at 0x802BDD08 (field.h area_info, 32 areas per stage), part type 2: 20-byte boxes
//   {s32 kind, f32 x, f32 z, s32 item, s16 flag} that make_itembox builds when the area is entered
//   (gamemain.cpp make_part). Kinds 0, 1, 2 and 4 are chests (itembox), kind 3 a hidden item that
//   only the GBA Treasure Radar shows (gba_itembox), -1 an empty slot. A pickup counts as opened
//   when its flag is set (itembox / gba_itembox: flag_on(+16) when the item is taken; make_itembox
//   builds an opened chest for a set flag and no hidden item at all).
// - the four box tables script 123 (script02_080, the floor triggers of stage 2 areas 1 and 2)
//   builds in the Special Sealed Area (0x802DC214 without flag 749, 0x802DC2DC with it, 10 each)
//   and in Shaft 999F (0x802DC3A4 with flag 747, 15; 0x802DBE2C without it, 4): those areas' own
//   lists are empty. While flag 747 is set the area banner names every area of stage 2 as area 1
//   (disp_stage_name), so the 15 boxes of the flag-747 Shaft count for the Special Sealed Area.
// Not in the list: the boxes script04 writes into its table 0x802FA540 (the Rare Item Storage Room's
// rewards, one flag for several boxes, built from g_areaTimer) and items handed over in events.
#include "game/pickups.h"

#include "common/dol.h"
#include "game/memory.h"

namespace {

constexpr u32 kAreaTable = 0x802BDD08u;  // u32 area info per (32 * stage + area)
constexpr s16 kStages = 10;              // stages 1..10 (0 and 11 hold no pickups)

struct ScriptTable {
    s16 area;  // of stage 2
    u32 address;
    int count;
};
constexpr ScriptTable kScriptTables[] = {
    {1, 0x802DC214u, 10}, {1, 0x802DC2DCu, 10}, {1, 0x802DC3A4u, 15}, {2, 0x802DBE2Cu, 4}};

bool readable(u32 addr, u32 size) { return dol::contains(addr) && dol::contains(addr + size - 1); }

void add_box(std::vector<Pickup>& list, s16 stage, s16 area, u32 box) {
    const s32 kind = mem<s32>(box);
    if (kind != -1) list.push_back({stage, area, mem<s16>(box + 16), kind == 3, box});
}

std::vector<Pickup> build() {
    std::vector<Pickup> all;
    for (s16 stage = 1; stage <= kStages; ++stage)
        for (s16 area = 0; area < 32; ++area) {
            const u32 info = mem<u32>(kAreaTable + 4u * static_cast<u32>(32 * stage + area));
            if (readable(info, 48)) {
                const u32 parts = mem<u32>(info + 40);
                const s16 count = mem<s16>(info + 44);
                for (s16 p = 0; p < count && p < 64 && readable(parts + 12u * static_cast<u32>(p), 12); ++p) {
                    const u32 part = parts + 12u * static_cast<u32>(p);
                    if (mem<s32>(part) != 2) continue;
                    const u32 list = mem<u32>(part + 4);
                    const s16 n = mem<s16>(part + 8);
                    for (s16 k = 0; k < n && k < 64 && readable(list + 20u * static_cast<u32>(k), 20); ++k)
                        add_box(all, stage, area, list + 20u * static_cast<u32>(k));
                }
            }
            for (const ScriptTable& t : kScriptTables)
                if (stage == 2 && t.area == area && readable(t.address, 20u * static_cast<u32>(t.count)))
                    for (int k = 0; k < t.count; ++k) add_box(all, stage, area, t.address + 20u * static_cast<u32>(k));
        }
    return all;
}

}  // namespace

const std::vector<Pickup>& pickups() {
    static const std::vector<Pickup> all = build();
    return all;
}
