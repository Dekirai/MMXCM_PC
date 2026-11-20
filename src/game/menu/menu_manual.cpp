// Menu-side functions reconstructed by hand; work/tools/gen_module.py skips
// the addresses listed here.
#include "game/menu/menu.h"

#include "game/mdlware.h"
#include "game/memory.h"
#include "platform/sdk/dolphin.h"

#include <cstring>

// ------------------------------------------------------------ gbaradar.o
// The Game Boy Advance radar needs a GBA on a controller port; the PC port
// never has one, so the link side does nothing while the item list the
// field code registers is kept as in the original.

// 80096B70 gbaradar__Fv
void gbaradar() {}

// 800970E8 DoCommunicate__FP8GbaParam
s32 DoCommunicate(u8*) { return 0; }

// 80097370 DoProbe__FP8GbaParam
s32 DoProbe(u8*) { return 0; }

// 800976B8 sub_800976B8
s32 sub_800976B8() { return 0; }

// 800976D0 entry_gba_item__Fff
void entry_gba_item(f32 x, f32 z) {
    s32 n = G<s32>(0x805ABD68);
    if (n == 4) return;
    G<s32>(0x805ABD68) = n + 1;
    G<f32>(0x805313C0 + 8 * n) = x;
    G<f32>(0x805313C4 + 8 * n) = z;
}

// 80097700 init_gbaradar_status__Fv
void init_gbaradar_status() {
    G<s32>(0x804A3918) = 0;
    G<s32>(0x804A391C) = -1;
    G<s32>(0x804A3920) = 0;
    G<s32>(0x804A3924) = 0;
    G<s32>(0x804A3928) = 0;
    G<s32>(0x804A392C) = 1;
}

// 80097730 init_gbaradar__Fv
void init_gbaradar() {
    GBAInit();
    for (s32 i = 0; i < 4; ++i) {
        u8* p = &G<u8>(0x80551400 + 44 * i);
        std::memset(p, 0, 44);
        p[40] = static_cast<u8>(i);
    }
    init_gbaradar_status();
    G<s32>(0x805ABD68) = 0;
}

// 800977C0 load_gba_image__FPSc
// Boot step: loads the GBA program sent over the link cable into its buffer
// and puts the inserted disc's game code into its ROM header, with the
// header checksum to match. Nothing ever sends it here, but the read keeps
// the boot as long as on the console.
void load_gba_image(char* state) {
    u8* image = &G<u8>(0x80531400);
    if (*state == 1) {
        if (!load_sync(0)) {
            DVDDiskID* id = DVDGetCurrentDiskID();
            G<u32>(0x805ABD60) = static_cast<u32>(reinterpret_cast<std::uintptr_t>(id));
            std::memcpy(image + 0xAC, id->gameName, 4);
            // complement check over the header bytes 0xA0..0xBC
            u8 sum = static_cast<u8>(-0x19);
            for (int i = 0xA0; i <= 0xBC; ++i) sum = static_cast<u8>(sum - image[i]);
            image[0xBD] = sum;
            ++*state;
        }
    } else if (*state == 0) {
        G<s32>(0x805ABD64) = load_file("data/bin/gbaradar.bin", image);
        ++*state;
    }
}

// ---------------------------------------------------------- subwinhelp.o

// 800CCBE0 help_battle_trigger__FP9HELP_WORK
// Help page "Action Trigger": title, caption and the page frame.
s32 help_battle_trigger(u8*) {
    print_font2(24, 60, gc<char>(0x8026C030), 0, 255, 4);
    disp_mes(528, 20, name2id("subgamen"), 360, 0, 255, 4);
    print_mes2(24, 20, 24, -1, -1, name2id("subgamen"), 378, 4);
    disp_sprite(0, 0, 540, 0xFFFFFFFFu, 18, 6, nullptr);
    disp_sprite(0, 0, 539, 0xFFFFFFFFu, 17, 6, nullptr);
    return 0;
}
