// Test-only byte-order detector (--check-be). The port keeps the DOL data, archive memory and a
// few other regions big-endian (be_region in memory.h): translated game code reaches them through
// mem<T>, which swaps there, while hand-written consumers (draw_poly, the disp_* helpers, the
// matrix library, GX) read and write the structures they are handed (POLY_DIRECT, LINE, MATRIX,
// Mtx, vertex arrays...) as native C++ data. A structure that game code wrote with mem<T> into a
// big-endian region and a native consumer then reads comes out byte-swapped (the Ulfat Factory
// heat haze, moyamoya, was such a case); the reverse (a native write read back through mem<T>)
// breaks the same way. Each instrumented consumer calls MMX_BE_CHECK with the pointer it was
// handed; with --check-be the first hit per (consumer, caller) is logged as "be-check: ..." with
// the region, the scene, the caller chain (PDB) and the first words read both ways. Off by
// default: a check is one test of g_checkBe, nothing else runs and nothing is written.
#pragma once

#include <intrin.h>

extern bool g_checkBe;
// --check-be: switches the checks on and logs a summary of all hits when the process exits.
void be_check_enable();

enum BeCheckMode : unsigned char {
    kBeRead,      // read natively: big-endian memory is a hit
    kBeWrite,     // written natively (an output): big-endian memory is a hit
    kBeAnyOrder,  // the byte order picked by is_original_data(): a hit when it disagrees with be_region
    kBeExpected,  // always read big-endian (GX texture data, original tables): native memory is a hit
    kBeMemOrder,  // read in mem<T>'s order (big-endian in a big-endian region; draw_poly's quads and
                  // lines): a hit when the sample looks the other way (a native write into
                  // big-endian memory); needs a layout
};

// consumer: a literal naming the function and the argument; bytes: the size the consumer reads
// (checked at both ends); layout: one character per 32-bit word of one element for the data
// sample, 'f' float, 'x' other ('\0'-terminated, nullptr: no sample); caller: _ReturnAddress()
// of the consumer, i.e. the code that handed it the pointer.
void be_check(const char* consumer, const void* p, unsigned bytes, const char* layout, BeCheckMode mode,
              void* caller);
// alloc_arc_memory: remembers which code took a block of archive memory (named in later hits).
void be_check_arc_alloc(const void* p, unsigned bytes, void* caller);

#define MMX_BE_CHECK_AT(consumer, p, bytes, layout, mode, caller)                                  \
    do {                                                                                           \
        if (g_checkBe) be_check(consumer, static_cast<const void*>(p), static_cast<unsigned>(bytes), \
                                layout, mode, caller);                                             \
    } while (0)
#define MMX_BE_CHECK(consumer, p, bytes, layout, mode) \
    MMX_BE_CHECK_AT(consumer, p, bytes, layout, mode, _ReturnAddress())

// layouts of the shared structures
#define MMX_BE_POLY "fffxff"      // POLY_DIRECT: x y z color u v
#define MMX_BE_LINE "fffxfffx"    // LINE: x0 y0 z0 color0 x1 y1 z1 color1
#define MMX_BE_MTX "ffffffffffff" // MATRIX / Mtx (3x4)
#define MMX_BE_MTX44 "ffffffffffffffff"
#define MMX_BE_VEC "fff"          // VECTOR3D / Vec
