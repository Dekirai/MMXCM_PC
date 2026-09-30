// scl_efc.o: static area models listed in the area info (glow, water,
// scrolling surfaces) and other stage effects.
#include "game/field.h"
#include "game/mdlware.h"
#include "game/subsystems.h"

namespace {
MMX_BSS(MATRIX, g_sclMdlMatrix, 0x8051DC00);
MMX_BSS(MATRIX, g_sclMdlMatrix2, 0x8051DC30);
}  // namespace

// MDL_INFO list (BE, 8 bytes each): model name, display kind.
void disp_scl_mdl(u8* info, s16 count) {
    if (g_pauseCount == 3) return;
    MATRIX* m = &g_sclMdlMatrix;
    unit_matrix(m);
    for (s32 i = 0; i < count; ++i, info += 8) {
        u64 id = name2id(gc_str(rd32(info)));
        switch (rds32(info + 4)) {
        case 0: disp_mdl(m, id, 0, 0, 0); break;
        case 1: disp_mdl(m, id, 1, 0, 0); break;
        case 2: disp_mdl(m, id, 0, 1, 0); break;
        case 3: disp_mdl(m, id, 0, 0, -2); break;
        case 4: disp_mdl2(m, id, 0xFFFFFFFFu, 4, 20, 1, 0.0f, 0.0f, 0); break;
        case 5: disp_mdl2(m, id, 0xFFFFFFFFu, 4, 20, 2, 0.0f, 0.0f, 0); break;
        case 6: disp_mdl2(m, id, 0xFFFFFFFFu, 3, 20, 0, 0.0f, 0.0f, 0); break;
        case 7: disp_mdl2(m, id, 0x00FF64FFu, 3, 20, 0, 0.0f, 0.0f, 0); break;
        case 8:
            if (!(g_gameFrames & 1))
                disp_mdl2(m, id, 0xFFFFFFFFu, 4, 20, 0, 0.0f, 0.0f, static_cast<s16>((g_gameFrames >> 1) & 3));
            break;
        case 9: {  // slowly scrolling texture
            f64 v = 0.002 * static_cast<f64>(g_gameFrames);
            disp_mdl2(m, id, 0xFFFFFFFFu, 4, 18, 0, 0.0f, static_cast<f32>(v - static_cast<f64>(static_cast<s32>(v))), 0);
            break;
        }
        default: break;
        }
    }
}

// Shadow-casting variant used by some cut scenes.
void disp_scl_mdl2(u8* info, s16 count) {
    if (g_pauseCount == 3) return;
    MATRIX* m = &g_sclMdlMatrix2;
    unit_matrix(m);
    for (s32 i = 0; i < count; ++i, info += 8)
        if (rds32(info + 4) == 2) disp_mdl(m, name2id(gc_str(rd32(info))), 0, 1, 0);
}
