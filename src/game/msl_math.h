// The game's math library: CodeWarrior's MSL_C (PPC EABI) math functions,
// which come from fdlibm, reconstructed from main.dol so results do not
// depend on the host C library or compiler. Where the PowerPC code uses
// fused multiply-add instructions (fmadd, fmsub, fnmadd, fnmsub) the
// reconstruction uses a fused multiply-add (fused_madd: the FMA3 instruction
// or std::fma), so values match the console bit for bit.
//
// fdlibm: Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
// Developed at SunPro, a Sun Microsystems, Inc. business. Permission to use,
// copy, modify, and distribute this software is freely granted, provided
// that this notice is preserved.
#pragma once

#include "common/types.h"

#include <cmath>
#include <cstring>
#if defined(_M_IX86) || defined(_M_X64)
#include <immintrin.h>
#endif

// ------------------------------------------------------------ PowerPC helpers

// High and low 32-bit words of a double (fdlibm's __HI / __LO).
inline u32 dbl_hi(f64 x) {
    u64 b;
    std::memcpy(&b, &x, 8);
    return static_cast<u32>(b >> 32);
}
inline u32 dbl_lo(f64 x) {
    u64 b;
    std::memcpy(&b, &x, 8);
    return static_cast<u32>(b);
}
inline f64 dbl_make(u32 hi, u32 lo) {
    const u64 b = (static_cast<u64>(hi) << 32) | lo;
    f64 x;
    std::memcpy(&x, &b, 8);
    return x;
}
inline f64 dbl_with_hi(f64 x, u32 hi) { return dbl_make(hi, dbl_lo(x)); }
inline f64 dbl_with_lo(f64 x, u32 lo) { return dbl_make(dbl_hi(x), lo); }

// A NaN result as the PowerPC produces it for an op on frA = a, frB = b,
// frC = c: the first NaN operand in that order, quieted, else the default
// NaN 0x7FF80000_00000000 (x86 makes a negative one, and the fnm* forms do
// not negate NaNs).
inline bool ppc_is_nan(f64 x) { return x != x; }
inline f64 ppc_nan_result(f64 r, f64 a, f64 b, f64 c) {
    if (!ppc_is_nan(r)) return r;
    if (ppc_is_nan(a)) return dbl_make(dbl_hi(a) | 0x00080000u, dbl_lo(a));
    if (ppc_is_nan(b)) return dbl_make(dbl_hi(b) | 0x00080000u, dbl_lo(b));
    if (ppc_is_nan(c)) return dbl_make(dbl_hi(c) | 0x00080000u, dbl_lo(c));
    return dbl_make(0x7FF80000u, 0u);
}

// a*c + b with one rounding (IEEE 754 fusedMultiplyAdd). On a CPU with FMA3
// (g_cpuFma3, checked once at start-up) the instruction: the C runtime's
// std::fma is a software routine on 32-bit x86, about five times slower.
// The operation is exactly defined, so both give the same bits for every
// result that is not a NaN; the helpers below rebuild NaN results from the
// operands (ppc_nan_result). (Before g_cpuFma3 is set, during static
// initialisation, std::fma: the same bits.)
extern const bool g_cpuFma3;
inline f64 fused_madd(f64 a, f64 c, f64 b) {
#if defined(_M_IX86) || defined(_M_X64)
    if (g_cpuFma3) return _mm_cvtsd_f64(_mm_fmadd_sd(_mm_set_sd(a), _mm_set_sd(c), _mm_set_sd(b)));
#endif
    return std::fma(a, c, b);
}

// Fused multiply-add as the PowerPC computes it (one rounding):
// fmadd = a*c + b, fmsub = a*c - b, fnmadd = -(a*c + b), fnmsub = -(a*c - b).
// (The NaN test inline, the NaN rules out of the way: ppc_nan_result returns
// a result that is not a NaN unchanged.)
inline f64 ppc_fmadd(f64 a, f64 c, f64 b) {
    const f64 r = fused_madd(a, c, b);
    return ppc_is_nan(r) ? ppc_nan_result(r, a, b, c) : r;
}
inline f64 ppc_fmsub(f64 a, f64 c, f64 b) {
    const f64 r = fused_madd(a, c, -b);
    return ppc_is_nan(r) ? ppc_nan_result(r, a, b, c) : r;
}
inline f64 ppc_fnmadd(f64 a, f64 c, f64 b) {
    const f64 r = fused_madd(a, c, b);
    return ppc_is_nan(r) ? ppc_nan_result(r, a, b, c) : -r;
}
inline f64 ppc_fnmsub(f64 a, f64 c, f64 b) {
    const f64 r = fused_madd(a, c, -b);
    return ppc_is_nan(r) ? ppc_nan_result(r, a, b, c) : -r;
}

// Single-precision ops (fadds, fsubs, fmuls, fdivs, fmadds, ...): each result
// rounded to single. Written for hand-written code, where an expression of
// floats could otherwise keep x87 intermediates at double precision (results
// that change with the compiler). Computing in double and rounding once is
// exact for + - * / (the double result is correctly rounded to single); the
// fused forms round the exact a*c+b to double and then to single, like the
// Gekko as Dolphin's interpreter models it (fma, then ForceSingle), with the
// PowerPC NaN rules of the double forms (an fnm* result that is a NaN keeps
// its sign).
inline f32 ppc_fadds(f32 a, f32 b) { return static_cast<f32>(static_cast<f64>(a) + static_cast<f64>(b)); }
inline f32 ppc_fsubs(f32 a, f32 b) { return static_cast<f32>(static_cast<f64>(a) - static_cast<f64>(b)); }
inline f32 ppc_fmuls(f32 a, f32 c) { return static_cast<f32>(static_cast<f64>(a) * static_cast<f64>(c)); }
inline f32 ppc_fdivs(f32 a, f32 b) { return static_cast<f32>(static_cast<f64>(a) / static_cast<f64>(b)); }
inline f32 ppc_fmadds(f32 a, f32 c, f32 b) { return static_cast<f32>(ppc_fmadd(a, c, b)); }
inline f32 ppc_fmsubs(f32 a, f32 c, f32 b) { return static_cast<f32>(ppc_fmsub(a, c, b)); }
inline f32 ppc_fnmadds(f32 a, f32 c, f32 b) { return static_cast<f32>(ppc_fnmadd(a, c, b)); }
inline f32 ppc_fnmsubs(f32 a, f32 c, f32 b) { return static_cast<f32>(ppc_fnmsub(a, c, b)); }

// fctiwz: truncation toward zero with the PowerPC's saturation (x86 gives
// 0x80000000 for every out-of-range value, the PowerPC 0x7FFFFFFF above).
inline s32 ppc_fctiwz(f64 x) {
    if (x != x) return static_cast<s32>(0x80000000u);
    if (x >= 2147483648.0) return 0x7FFFFFFF;
    if (x <= -2147483649.0) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(x);
}

// Gekko's reciprocal square root estimate (frsqrte): the hardware's table
// lookup, not 1/sqrt(x). Defined in msl_math.cpp.
f64 ppc_frsqrte(f64 x);

// The game's square root of a positive float (get_sqrt and its inlined
// copies): frsqrte refined by three Newton steps, times x, rounded to float.
inline f32 gekko_sqrt(f32 v) {
    const f64 x = v;
    if (!(x > 0.0)) return v;
    f64 y = ppc_frsqrte(x);
    for (int i = 0; i < 2; ++i) {
        const f64 t = y * y;
        y = 0.5 * y;
        y = y * ppc_fnmsub(x, t, 3.0);
    }
    const f64 t = y * y;
    y = 0.5 * y;
    return static_cast<f32>(x * (y * ppc_fnmsub(x, t, 3.0)));
}
// The same square root in the SDK's quaternion code (C_QUATMtx), compiled
// without fused multiply-subtract: 3 - x*t in two rounded steps.
inline f32 gekko_sqrt_sdk(f32 v) {
    const f64 x = v;
    if (!(x > 0.0)) return v;
    f64 y = ppc_frsqrte(x);
    for (int i = 0; i < 2; ++i) {
        const f64 t = x * (y * y);
        y = 0.5 * y;
        y = y * (3.0 - t);
    }
    const f64 t = x * (y * y);
    y = 0.5 * y;
    return static_cast<f32>(x * (y * (3.0 - t)));
}

// ------------------------------------------------------------ MSL math

f64 msl_sin(f64 x);
f64 msl_cos(f64 x);
f64 msl_tan(f64 x);
f64 msl_atan(f64 x);
f64 msl_atan2(f64 y, f64 x);
f64 msl_acos(f64 x);
f64 msl_pow(f64 x, f64 y);
f64 msl_fmod(f64 x, f64 y);
f64 msl_floor(f64 x);
f64 msl_frexp(f64 x, s32* exponent);
f64 msl_ldexp(f64 x, s32 n);
f64 msl_modf(f64 x, f64* integral);
f64 msl_copysign(f64 x, f64 y);
f32 msl_sinf(f32 x);
f32 msl_cosf(f32 x);
f32 msl_acosf(f32 x);

// fdlibm internals
f64 msl_ieee754_acos(f64 x);
f64 msl_ieee754_atan2(f64 y, f64 x);
f64 msl_ieee754_fmod(f64 x, f64 y);
f64 msl_ieee754_pow(f64 x, f64 y);
s32 msl_ieee754_rem_pio2(f64 x, f64* y);
s32 msl_kernel_rem_pio2(f64* x, f64* y, s32 e0, s32 nx, s32 prec, const s32* ipio2);
f64 msl_kernel_sin(f64 x, f64 y, s32 iy);
f64 msl_kernel_cos(f64 x, f64 y);
f64 msl_kernel_tan(f64 x, f64 y, s32 k);
