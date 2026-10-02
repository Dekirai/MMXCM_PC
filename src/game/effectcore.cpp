// effectcore.o: shared helpers of the effect system.
#include "game/mdlware.h"

#include <cstdlib>

// Darkens all four RGBA channels by percent.
u32 set_rgba(u32 color, s16 percent) {
    s32 k = static_cast<s16>(100 - percent);
    auto ch = [&](s32 shift) { return (static_cast<u32>(((color >> shift) & 0xFF) * k / 100) & 0xFF) << shift; };
    return ch(24) | ch(16) | ch(8) | ch(0);
}

// Fades only the alpha channel by percent.
u32 set_rgba2(u32 color, s16 percent) {
    return (static_cast<u32>((color & 0xFF) * static_cast<s16>(100 - percent) / 100) & 0xFF) | (color & 0xFFFFFF00u);
}
s32 rnd(s32 n) { return n - game_rand() % (2 * n); }
