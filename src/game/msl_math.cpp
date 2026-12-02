// MSL_C.PPCEABI math (fdlibm) reconstructed from main.dol, and Gekko's
// frsqrte; see game/msl_math.h. Verified bit for bit against the original
// machine code (work/tools/ppc_eval.py runs it) on random and special inputs.
#include "game/msl_math.h"

#include <cstdint>
#include <cstring>
#include <limits>
#if defined(_M_IX86) || defined(_M_X64)
#include <intrin.h>
#endif

// ------------------------------------------------------------ fused_madd

namespace {

// FMA3 and the AVX register state saved by the OS (the instruction is
// VEX-encoded).
bool cpu_has_fma3() {
#if defined(_M_IX86) || defined(_M_X64)
    int r[4];
    __cpuid(r, 0);
    if (r[0] < 1) return false;
    __cpuid(r, 1);
    const bool fma = (r[2] >> 12) & 1, osxsave = (r[2] >> 27) & 1, avx = (r[2] >> 28) & 1;
    if (!fma || !osxsave || !avx) return false;
    return (_xgetbv(0) & 6) == 6;  // XMM and YMM state
#else
    return false;
#endif
}

}  // namespace

const bool g_cpuFma3 = cpu_has_fma3();

// ---------------------------------------------------------------- frsqrte

// Reciprocal square root estimate as the Gekko computes it: a piecewise
// linear table over 32 segments of (exponent parity, top mantissa bits).
// The segment values were measured on hardware (published by the Dolphin
// project).
f64 ppc_frsqrte(f64 x) {
    struct Segment {
        s32 base, step;
    };
    static const Segment kSegments[32] = {
        {0x1a7e800, -0x568}, {0x17cb800, -0x4f3}, {0x1552800, -0x48d}, {0x130c000, -0x435},
        {0x10f2000, -0x3e7}, {0x0eff000, -0x3a2}, {0x0d2e000, -0x365}, {0x0b7c000, -0x32e},
        {0x09e5000, -0x2fc}, {0x0867000, -0x2d0}, {0x06ff000, -0x2a8}, {0x05ab800, -0x283},
        {0x046a000, -0x261}, {0x0339800, -0x243}, {0x0218800, -0x226}, {0x0105800, -0x20b},
        {0x3ffa000, -0x7a4}, {0x3c29000, -0x700}, {0x38aa000, -0x670}, {0x3572000, -0x5f2},
        {0x3279000, -0x584}, {0x2fb7000, -0x524}, {0x2d26000, -0x4cc}, {0x2ac0000, -0x47e},
        {0x2881000, -0x43a}, {0x2665000, -0x3fa}, {0x2468000, -0x3c2}, {0x2287000, -0x38e},
        {0x20c1000, -0x35e}, {0x1f12000, -0x332}, {0x1d79000, -0x30a}, {0x1bf4000, -0x2e6},
    };
    u64 bits;
    std::memcpy(&bits, &x, 8);
    const u64 kMantissa = (1ull << 52) - 1;
    const u64 sign = bits & (1ull << 63);
    s64 exponent = static_cast<s64>(bits & (0x7FFull << 52));
    s64 mantissa = static_cast<s64>(bits & kMantissa);
    if (exponent == 0 && mantissa == 0)
        return sign ? -std::numeric_limits<f64>::infinity() : std::numeric_limits<f64>::infinity();
    if (exponent == static_cast<s64>(0x7FFull << 52)) {
        if (mantissa == 0) return sign ? std::numeric_limits<f64>::quiet_NaN() : 0.0;
        return dbl_make(dbl_hi(x) | 0x00080000u, dbl_lo(x));  // quiet the NaN
    }
    if (sign) return std::numeric_limits<f64>::quiet_NaN();
    if (exponent == 0) {
        // denormals: normalise the mantissa first
        do {
            exponent -= 1ll << 52;
            mantissa <<= 1;
        } while (!(mantissa & (1ll << 52)));
        mantissa &= static_cast<s64>(kMantissa);
        exponent += 1ll << 52;
    }
    const s64 parity = exponent & (1ll << 52);
    exponent = ((0x3FFll << 52) - ((exponent - (0x3FEll << 52)) / 2)) & static_cast<s64>(0x7FFull << 52);
    const s32 i = static_cast<s32>((parity | mantissa) >> 37);
    const Segment& s = kSegments[i / 2048];
    const u64 out = sign | static_cast<u64>(exponent) | (static_cast<u64>(static_cast<s64>(s.base + s.step * (i % 2048))) << 26);
    f64 r;
    std::memcpy(&r, &out, 8);
    return r;
}

// ---------------------------------------------------------------- trig

// sin, cos, tan and their fdlibm kernels, reconstructed from main.dol.


// fctiwz: truncate toward zero with PowerPC saturation.
static s32 trig_fctiwz(f64 x) {
    if (x != x)
        return std::numeric_limits<s32>::min();
    if (x >= 2147483648.0)
        return std::numeric_limits<s32>::max();
    if (x < -2147483648.0)
        return std::numeric_limits<s32>::min();
    return static_cast<s32>(x);
}

// fsub x, x for Inf or NaN x with the PowerPC result: a NaN comes back
// quieted, Inf - Inf gives the default NaN 0x7FF8000000000000 (x86 would
// give 0xFFF8000000000000).
static f64 trig_inf_nan(f64 x) {
    if (x != x)
        return dbl_with_hi(x, dbl_hi(x) | 0x00080000u);
    return dbl_make(0x7FF80000, 0x00000000);
}

// 80205D18 __kernel_cos
f64 msl_kernel_cos(f64 x, f64 y) {
    const f64 one = dbl_make(0x3FF00000, 0x00000000);  /*805B6F28*/
    const f64 C1 = dbl_make(0x3FA55555, 0x5555554C);   /*805B6F30*/
    const f64 C2 = dbl_make(0xBF56C16C, 0x16C15177);   /*805B6F38*/
    const f64 C3 = dbl_make(0x3EFA01A0, 0x19CB1590);   /*805B6F40*/
    const f64 C4 = dbl_make(0xBE927E4F, 0x809C52AD);   /*805B6F48*/
    const f64 C5 = dbl_make(0x3E21EE9E, 0xBDB4B1C4);   /*805B6F50*/
    const f64 C6 = dbl_make(0xBDA8FAE9, 0xBE8838D4);   /*805B6F58*/
    const f64 half = dbl_make(0x3FE00000, 0x00000000); /*805B6F60*/
    const f64 q28125 = dbl_make(0x3FD20000, 0x00000000); /*805B6F68*/ // 0.28125

    const s32 ix = static_cast<s32>(dbl_hi(x) & 0x7FFFFFFFu);
    if (ix < 0x3E400000) {  // |x| < 2^-27
        if (trig_fctiwz(x) == 0)
            return one;
    }
    const f64 z = x * x;
    f64 p = ppc_fmadd(C6, z, C5);
    p = ppc_fmadd(z, p, C4);
    p = ppc_fmadd(z, p, C3);
    p = ppc_fmadd(z, p, C2);
    p = ppc_fmadd(z, p, C1);
    const f64 r = z * p;
    if (ix < 0x3FD33333) {  // |x| < 0.3
        f64 t = x * y;
        t = ppc_fmsub(z, r, t);
        t = ppc_fmsub(half, z, t);
        return one - t;
    }
    f64 qx;
    if (ix > 0x3FE90000)  // |x| > 0.78125
        qx = q28125;
    else
        qx = dbl_make(static_cast<u32>(ix - 0x00200000), 0);  // x/4
    f64 t = x * y;
    const f64 hz = ppc_fmsub(half, z, qx);
    t = ppc_fmsub(z, r, t);
    const f64 a = one - qx;
    t = hz - t;
    return a - t;
}

// 80206C60 __kernel_sin
f64 msl_kernel_sin(f64 x, f64 y, s32 iy) {
    const f64 S1 = dbl_make(0xBFC55555, 0x55555549);   /*805B6FD8*/
    const f64 S2 = dbl_make(0x3F811111, 0x1110F8A6);   /*805B6FB0*/
    const f64 S3 = dbl_make(0xBF2A01A0, 0x19C161D5);   /*805B6FB8*/
    const f64 S4 = dbl_make(0x3EC71DE3, 0x57B1FE7D);   /*805B6FC0*/
    const f64 S5 = dbl_make(0xBE5AE5E6, 0x8A2B9CEB);   /*805B6FC8*/
    const f64 S6 = dbl_make(0x3DE5D93A, 0x5ACFD57C);   /*805B6FD0*/
    const f64 half = dbl_make(0x3FE00000, 0x00000000); /*805B6FE0*/

    const s32 ix = static_cast<s32>(dbl_hi(x) & 0x7FFFFFFFu);
    if (ix < 0x3E400000) {  // |x| < 2^-27
        if (trig_fctiwz(x) == 0)
            return x;
    }
    const f64 z = x * x;
    f64 r = ppc_fmadd(S6, z, S5);
    const f64 v = z * x;
    r = ppc_fmadd(z, r, S4);
    r = ppc_fmadd(z, r, S3);
    r = ppc_fmadd(z, r, S2);
    if (iy == 0) {
        const f64 t = ppc_fmadd(z, r, S1);
        return ppc_fmadd(v, t, x);
    }
    f64 t = v * r;
    t = ppc_fmsub(half, y, t);
    t = ppc_fmsub(z, t, y);
    t = ppc_fnmsub(S1, v, t);
    return x - t;
}

// 80206D00 __kernel_tan
f64 msl_kernel_tan(f64 x, f64 y, s32 iy) {
    static const f64 T[13] = {
        /*80274418*/ dbl_make(0x3FD55555, 0x55555563),
        /*80274420*/ dbl_make(0x3FC11111, 0x1110FE7A),
        /*80274428*/ dbl_make(0x3FABA1BA, 0x1BB341FE),
        /*80274430*/ dbl_make(0x3F9664F4, 0x8406D637),
        /*80274438*/ dbl_make(0x3F8226E3, 0xE96E8493),
        /*80274440*/ dbl_make(0x3F6D6D22, 0xC9560328),
        /*80274448*/ dbl_make(0x3F57DBC8, 0xFEE08315),
        /*80274450*/ dbl_make(0x3F4344D8, 0xF2F26501),
        /*80274458*/ dbl_make(0x3F3026F7, 0x1A8D1068),
        /*80274460*/ dbl_make(0x3F147E88, 0xA03792A6),
        /*80274468*/ dbl_make(0x3F12B80F, 0x32F0A7E9),
        /*80274470*/ dbl_make(0xBEF375CB, 0xDB605373),
        /*80274478*/ dbl_make(0x3EFB2A70, 0x74BF7AD4),
    };
    const f64 one = dbl_make(0x3FF00000, 0x00000000);    /*805B6FE8*/
    const f64 neg_one = dbl_make(0xBFF00000, 0x00000000); /*805B6FF0*/
    const f64 pio4 = dbl_make(0x3FE921FB, 0x54442D18);   /*805B6FF8*/
    const f64 pio4lo = dbl_make(0x3C81A626, 0x33145C07); /*805B7000*/
    const f64 zero = dbl_make(0x00000000, 0x00000000);   /*805B7008*/
    const f64 two = dbl_make(0x40000000, 0x00000000);    /*805B7010*/
    const f64 magic = dbl_make(0x43300000, 0x80000000);  /*805B7018*/ // int->double bias

    const s32 hx = static_cast<s32>(dbl_hi(x));
    const s32 ix = static_cast<s32>(static_cast<u32>(hx) & 0x7FFFFFFFu);
    if (ix < 0x3E300000) {  // |x| < 2^-28
        if (trig_fctiwz(x) == 0) {
            const u32 low = dbl_lo(x);
            if (((static_cast<u32>(iy) + 1u) | (static_cast<u32>(ix) | low)) == 0)
                return one / std::fabs(x);
            if (iy == 1)
                return x;
            return neg_one / x;
        }
    }
    if (ix >= 0x3FE59428) {  // |x| >= 0.6744
        if (hx < 0) {
            y = -y;
            x = -x;
        }
        const f64 w = pio4lo - y;
        y = zero;
        const f64 z = pio4 - x;
        x = z + w;
    }
    const f64 z = x * x;
    const f64 w = z * z;
    const f64 s = z * x;
    f64 ve = ppc_fmadd(w, T[12], T[10]);
    f64 vo = ppc_fmadd(w, T[11], T[9]);
    ve = ppc_fmadd(w, ve, T[8]);
    vo = ppc_fmadd(w, vo, T[7]);
    ve = ppc_fmadd(w, ve, T[6]);
    vo = ppc_fmadd(w, vo, T[5]);
    ve = ppc_fmadd(w, ve, T[4]);
    vo = ppc_fmadd(w, vo, T[3]);
    ve = ppc_fmadd(w, ve, T[2]);
    vo = ppc_fmadd(w, vo, T[1]);
    ve = z * ve;  // v
    f64 r = vo + ve;
    r = ppc_fmadd(s, r, y);
    r = ppc_fmadd(z, r, y);
    r = ppc_fmadd(T[0], s, r);
    const f64 wsum = x + r;
    if (ix >= 0x3FE59428) {
        const f64 v = dbl_make(0x43300000, static_cast<u32>(iy) ^ 0x80000000u) - magic;
        const s32 sgn = 1 - static_cast<s32>((static_cast<u32>(hx) >> 30) & 2u);
        const f64 ww = wsum * wsum;
        const f64 d = wsum + v;
        const f64 fs = dbl_make(0x43300000, static_cast<u32>(sgn) ^ 0x80000000u) - magic;
        f64 t = ww / d;
        t = t - r;
        t = x - t;
        t = ppc_fnmsub(two, t, v);
        return fs * t;
    }
    if (iy == 1)
        return wsum;
    // -1/(x+r) computed with the high halves split off
    const f64 a = neg_one / wsum;
    const f64 zh = dbl_with_lo(wsum, 0);
    f64 v = zh - x;
    const f64 th = dbl_with_lo(a, 0);
    v = r - v;
    f64 t = ppc_fmadd(th, zh, one);
    t = ppc_fmadd(th, v, t);
    return ppc_fmadd(a, t, th);
}

// 80207154 cos
f64 msl_cos(f64 x) {
    const f64 zero = dbl_make(0x00000000, 0x00000000); /*805B7048*/
    const s32 ix = static_cast<s32>(dbl_hi(x) & 0x7FFFFFFFu);
    if (ix <= 0x3FE921FB)  // |x| ~< pi/4
        return msl_kernel_cos(x, zero);
    if (ix >= 0x7FF00000)  // Inf or NaN
        return trig_inf_nan(x);  // fsub x, x
    f64 y[2];
    const s32 n = msl_ieee754_rem_pio2(x, y) & 3;
    switch (n) {
    case 0:
        return msl_kernel_cos(y[0], y[1]);
    case 1:
        return -msl_kernel_sin(y[0], y[1], 1);
    case 2:
        return -msl_kernel_cos(y[0], y[1]);
    default:
        return msl_kernel_sin(y[0], y[1], 1);
    }
}

// 802076BC sin
f64 msl_sin(f64 x) {
    const f64 zero = dbl_make(0x00000000, 0x00000000); /*805B7090*/
    const s32 ix = static_cast<s32>(dbl_hi(x) & 0x7FFFFFFFu);
    if (ix <= 0x3FE921FB)  // |x| ~< pi/4
        return msl_kernel_sin(x, zero, 0);
    if (ix >= 0x7FF00000)  // Inf or NaN
        return trig_inf_nan(x);  // fsub x, x
    f64 y[2];
    const s32 n = msl_ieee754_rem_pio2(x, y) & 3;
    switch (n) {
    case 0:
        return msl_kernel_sin(y[0], y[1], 1);
    case 1:
        return msl_kernel_cos(y[0], y[1]);
    case 2:
        return -msl_kernel_sin(y[0], y[1], 1);
    default:
        return -msl_kernel_cos(y[0], y[1]);
    }
}

// 80207794 tan
f64 msl_tan(f64 x) {
    const f64 zero = dbl_make(0x00000000, 0x00000000); /*805B7098*/
    const s32 ix = static_cast<s32>(dbl_hi(x) & 0x7FFFFFFFu);
    if (ix <= 0x3FE921FB)  // |x| ~< pi/4
        return msl_kernel_tan(x, zero, 1);
    if (ix >= 0x7FF00000)  // Inf or NaN
        return trig_inf_nan(x);  // fsub x, x
    f64 y[2];
    const s32 n = msl_ieee754_rem_pio2(x, y);
    return msl_kernel_tan(y[0], y[1], 1 - static_cast<s32>((static_cast<u32>(n) << 1) & 2u));
}

// 8020788C sinf
f32 msl_sinf(f32 x) { return static_cast<f32>(msl_sin(static_cast<f64>(x))); }

// 802078B0 cosf
f32 msl_cosf(f32 x) { return static_cast<f32>(msl_cos(static_cast<f64>(x))); }

// ---------------------------------------------------------------- pio2

// MSL_C argument reduction for sin/cos/tan: __ieee754_rem_pio2 and
// __kernel_rem_pio2, reconstructed from main.dol (80205978, 80205E0C).


// fctiwz: truncate toward zero to s32 with PowerPC saturation.
static inline s32 pio2_fctiwz(f64 v) {
    if (v != v) return std::numeric_limits<s32>::min();
    if (v >= 2147483648.0) return std::numeric_limits<s32>::max();
    if (v < -2147483648.0) return std::numeric_limits<s32>::min();
    return static_cast<s32>(v);
}

// CodeWarrior's s32 -> f64: {0x43300000, i ^ 0x80000000} - (2^52 + 2^31), exact.
static inline f64 pio2_s32_to_f64(s32 i, f64 magic) {
    return dbl_make(0x43300000u, static_cast<u32>(i) ^ 0x80000000u) - magic;
}

// fabs as a sign-bit clear.
static inline f64 pio2_fabs(f64 x) { return dbl_with_hi(x, dbl_hi(x) & 0x7FFFFFFFu); }

// 80274240 two_over_pi: 24-bit chunks of 2/pi (passed to __kernel_rem_pio2).
static const s32 kTwoOverPi[66] = {
    0xA2F983, 0x6E4E44, 0x1529FC, 0x2757D1, 0xF534DD, 0xC0DB62,
    0x95993C, 0x439041, 0xFE5163, 0xABDEBB, 0xC561B7, 0x246E3A,
    0x424DD2, 0xE00649, 0x2EEA09, 0xD1921C, 0xFE1DEB, 0x1CB129,
    0xA73EE8, 0x8235F5, 0x2EBB44, 0x84E99C, 0x7026B4, 0x5F7E41,
    0x3991D6, 0x398353, 0x39F49C, 0x845F8B, 0xBDF928, 0x3B1FF8,
    0x97FFDE, 0x05980F, 0xEF2F11, 0x8B5A0A, 0x6D1F6D, 0x367ECF,
    0x27CB09, 0xB74F46, 0x3F669E, 0x5FEA2D, 0x7527BA, 0xC7EBE5,
    0xF17B3D, 0x0739F7, 0x8A5292, 0xEA6BFB, 0x5FB11F, 0x8D5D08,
    0x560330, 0x46FC7B, 0x6BABF0, 0xCFBC20, 0x9AF436, 0x1DA9E3,
    0x91615E, 0xE61B08, 0x659985, 0x5F14A0, 0x68408D, 0xFFD880,
    0x4D7327, 0x310606, 0x1556CA, 0x73A8C9, 0x60E27B, 0xC08C6B,
};

// 80274348 npio2_hw: high words of n*pi/2, n = 1..32.
static const s32 kNpio2Hw[32] = {
    0x3FF921FB, 0x400921FB, 0x4012D97C, 0x401921FB,
    0x401F6A7A, 0x4022D97C, 0x4025FDBB, 0x402921FB,
    0x402C463A, 0x402F6A7A, 0x4031475C, 0x4032D97C,
    0x40346B9C, 0x4035FDBB, 0x40378FDB, 0x403921FB,
    0x403AB41B, 0x403C463A, 0x403DD85A, 0x403F6A7A,
    0x40407E4C, 0x4041475C, 0x4042106C, 0x4042D97C,
    0x4043A28C, 0x40446B9C, 0x404534AC, 0x4045FDBB,
    0x4046C6CB, 0x40478FDB, 0x404858EB, 0x404921FB,
};

// 802743C8 init_jk: initial number of terms per precision.
static const s32 kInitJk[4] = {2, 3, 4, 6};

// 802743D8 PIo2: pi/2 split into 24-bit pieces.
static const f64 kPIo2[8] = {
    0x1.921fb4p+0,   /*802743D8*/
    0x1.4442dp-24,   /*802743E0*/
    0x1.846988p-48,  /*802743E8*/
    0x1.8cc516p-72,  /*802743F0*/
    0x1.01b838p-96,  /*802743F8*/
    0x1.a25204p-120, /*80274400*/
    0x1.382228p-145, /*80274408*/
    0x1.9f31dp-169,  /*80274410*/
};

// 80205978 __ieee754_rem_pio2
s32 msl_ieee754_rem_pio2(f64 x, f64* y) {
    constexpr f64 zero = 0x0p+0;                    /*805B6ED0*/
    constexpr f64 pio2_1 = 0x1.921fb544p+0;         /*805B6ED8*/
    constexpr f64 pio2_1t = 0x1.0b4611a626331p-34;  /*805B6EE0*/
    constexpr f64 pio2_2 = 0x1.0b4611a6p-34;        /*805B6EE8*/
    constexpr f64 pio2_2t = 0x1.3198a2e037073p-69;  /*805B6EF0*/
    constexpr f64 half = 0x1p-1;                    /*805B6EF8*/
    constexpr f64 invpio2 = 0x1.45f306dc9c883p-1;   /*805B6F00*/
    constexpr f64 pio2_3 = 0x1.3198a2ep-69;         /*805B6F08*/
    constexpr f64 pio2_3t = 0x1.b839a252049c1p-104; /*805B6F10*/
    constexpr f64 two24 = 0x1p+24;                  /*805B6F18*/
    constexpr f64 magic = 0x1.000008p+52;           /*805B6F20*/

    const s32 hx = static_cast<s32>(dbl_hi(x));
    const s32 ix = hx & 0x7FFFFFFF;

    // |x| <= pi/4: no reduction
    if (ix <= 0x3FE921FB) {
        y[0] = x;
        y[1] = zero;
        return 0;
    }

    // |x| < 3pi/4: special case n = +-1
    if (ix < 0x4002D97C) {
        if (hx > 0) {
            f64 z = x - pio2_1;
            if (ix != 0x3FF921FB) {
                y[0] = z - pio2_1t;
                y[1] = (z - y[0]) - pio2_1t;
            } else {  // near pi/2: use 33+33+53 bit pi
                z = z - pio2_2;
                y[0] = z - pio2_2t;
                y[1] = (z - y[0]) - pio2_2t;
            }
            return 1;
        }
        f64 z = pio2_1 + x;
        if (ix != 0x3FF921FB) {
            y[0] = pio2_1t + z;
            y[1] = pio2_1t + (z - y[0]);
        } else {
            z = z + pio2_2;
            y[0] = pio2_2t + z;
            y[1] = pio2_2t + (z - y[0]);
        }
        return -1;
    }

    // |x| <= 2^19 * pi/2: medium size
    if (ix <= 0x413921FB) {
        const f64 t = pio2_fabs(x);
        const s32 n = pio2_fctiwz(ppc_fmadd(invpio2, t, half));
        const f64 fn = pio2_s32_to_f64(n, magic);
        f64 r = ppc_fnmsub(pio2_1, fn, t);  // t - fn*pio2_1, one rounding
        f64 w = pio2_1t * fn;               // 1st round good to 85 bits
        if (n < 32 && ix != kNpio2Hw[n - 1]) {  // n >= 2 here
            y[0] = r - w;
        } else {
            const s32 j = ix >> 20;
            y[0] = r - w;
            s32 i = j - static_cast<s32>((dbl_hi(y[0]) >> 20) & 0x7FF);
            if (i > 16) {  // 2nd iteration, good to 118 bits
                f64 tt = r;
                w = pio2_2 * fn;
                r = tt - w;
                w = ppc_fmsub(pio2_2t, fn, (tt - r) - w);
                y[0] = r - w;
                i = j - static_cast<s32>((dbl_hi(y[0]) >> 20) & 0x7FF);
                if (i > 49) {  // 3rd iteration, 151 bits
                    tt = r;
                    w = pio2_3 * fn;
                    r = tt - w;
                    w = ppc_fmsub(pio2_3t, fn, (tt - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        }
        return n;
    }

    // inf or NaN: fsub x, x. A NaN comes back quieted; Inf - Inf gives the
    // PowerPC default NaN 0x7FF8000000000000 (x86 SSE gives 0xFFF8...).
    if (ix >= 0x7FF00000) {
        const f64 nan = (ix == 0x7FF00000 && dbl_lo(x) == 0) ? dbl_make(0x7FF80000u, 0u)
                                                              : dbl_with_hi(x, dbl_hi(x) | 0x00080000u);
        y[1] = nan;
        y[0] = nan;
        return 0;
    }

    // large: split |x| into three 24-bit chunks, e0 = ilogb(z) - 23
    const s32 e0 = (ix >> 20) - 1046;
    f64 z = dbl_make(static_cast<u32>(ix) - (static_cast<u32>(e0) << 20), dbl_lo(x));
    f64 tx[3];
    for (s32 i = 0; i < 2; i++) {
        tx[i] = pio2_s32_to_f64(pio2_fctiwz(z), magic);
        z = two24 * (z - tx[i]);
    }
    tx[2] = z;
    s32 nx = 3;
    while (zero == tx[nx - 1]) nx--;  // skip zero terms
    const s32 n = msl_kernel_rem_pio2(tx, y, e0, nx, 2, kTwoOverPi);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}

// 80205E0C __kernel_rem_pio2
// The compiler unrolled the fmadd/sum/or loops (x8, x4, x2); the rolled
// loops below run the same operations in the same order. Verified bit for
// bit against the original (ppc_eval) for prec 0..3 and nx 1..10.
s32 msl_kernel_rem_pio2(f64* x, f64* y, s32 e0, s32 nx, s32 prec, const s32* ipio2) {
    constexpr f64 zero = 0x0p+0;          /*805B6F70*/
    constexpr f64 twon24 = 0x1p-24;       /*805B6F78*/
    constexpr f64 two24 = 0x1p+24;        /*805B6F80*/
    constexpr f64 eight = 0x1p+3;         /*805B6F88*/
    constexpr f64 eighth = 0x1p-3;        /*805B6F90*/
    constexpr f64 half = 0x1p-1;          /*805B6F98*/
    constexpr f64 one = 0x1p+0;           /*805B6FA0*/
    constexpr f64 magic = 0x1.000008p+52; /*805B6FA8*/

    s32 iq[20];
    f64 q[20], fq[20], f[20];

    const s32 jk = kInitJk[prec];
    const s32 jx = nx - 1;

    // jv = index of the first ipio2 chunk; q0 = e0 - 24*(jv+1)
    s32 jv = (e0 - 3) / 24;
    if (jv < 0) jv = 0;
    s32 q0 = e0 - 24 * (jv + 1);

    // f[0..jx+jk] = ipio2[jv-jx .. jv+jk]
    {
        s32 j = jv - jx;
        const s32 m = jx + jk;
        for (s32 i = 0; i <= m; i++, j++) f[i] = (j < 0) ? zero : pio2_s32_to_f64(ipio2[j], magic);
    }

    // q[0..jk]
    for (s32 i = 0; i <= jk; i++) {
        f64 fw = zero;
        for (s32 j = 0; j <= jx; j++) fw = ppc_fmadd(x[j], f[jx + i - j], fw);
        q[i] = fw;
    }

    s32 jz = jk;
    f64 z;
    s32 n;
    s32 ih;
    for (;;) {  // recompute
        // distill q[] into iq[] reversingly
        z = q[jz];
        {
            s32 i = 0;
            for (s32 j = jz; j > 0; i++, j--) {
                const f64 fw = pio2_s32_to_f64(pio2_fctiwz(twon24 * z), magic);
                iq[i] = pio2_fctiwz(ppc_fnmsub(two24, fw, z));  // z - two24*fw
                z = fw + q[j - 1];
            }
        }

        // compute n
        z = msl_ldexp(z, q0);
        z = ppc_fnmsub(eight, msl_floor(eighth * z), z);  // z - 8*floor(z/8)
        n = pio2_fctiwz(z);
        z = z - pio2_s32_to_f64(n, magic);
        ih = 0;
        if (q0 > 0) {  // need iq[jz-1] to determine n
            const s32 i = iq[jz - 1] >> (24 - q0);
            iq[jz - 1] = iq[jz - 1] - (i << (24 - q0));
            n += i;
            ih = iq[jz - 1] >> (23 - q0);
        } else if (q0 == 0) {
            ih = iq[jz - 1] >> 23;
        } else if (z >= half) {
            ih = 2;
        }

        if (ih > 0) {  // q > 0.5
            n += 1;
            s32 carry = 0;
            for (s32 i = 0; i < jz; i++) {  // compute 1-q
                const s32 j = iq[i];
                if (carry == 0) {
                    if (j != 0) {
                        carry = 1;
                        iq[i] = 0x1000000 - j;
                    }
                } else {
                    iq[i] = 0xFFFFFF - j;
                }
            }
            if (q0 > 0) {  // rare case: chance is 1 in 12
                switch (q0) {
                case 1: iq[jz - 1] &= 0x7FFFFF; break;
                case 2: iq[jz - 1] &= 0x3FFFFF; break;
                }
            }
            if (ih == 2) {
                z = one - z;
                if (carry != 0) z = z - msl_ldexp(one, q0);
            }
        }

        // check if recomputation is needed
        if (zero == z) {
            s32 j = 0;
            for (s32 i = jz - 1; i >= jk; i--) j |= iq[i];
            if (j == 0) {  // need recomputation
                s32 k = 1;
                while (iq[jk - k] == 0) k++;  // k = number of terms needed

                const s32 end = jz + k;
                for (s32 i = jz + 1; i <= end; i++) {  // add q[jz+1] to q[jz+k]
                    f[jx + i] = pio2_s32_to_f64(ipio2[jv + i], magic);
                    f64 fw = zero;
                    for (j = 0; j <= jx; j++) fw = ppc_fmadd(x[j], f[jx + i - j], fw);
                    q[i] = fw;
                }
                jz += k;
                continue;
            }
        }
        break;
    }

    // chop off zero terms
    if (zero == z) {
        jz -= 1;
        q0 -= 24;
        while (iq[jz] == 0) {
            jz--;
            q0 -= 24;
        }
    } else {  // break z into 24-bit if necessary
        z = msl_ldexp(z, -q0);
        if (z >= two24) {
            const f64 fw = pio2_s32_to_f64(pio2_fctiwz(twon24 * z), magic);
            jz += 1;
            q0 += 24;
            iq[jz - 1] = pio2_fctiwz(ppc_fnmsub(two24, fw, z));  // z - two24*fw
            iq[jz] = pio2_fctiwz(fw);
        } else {
            iq[jz] = pio2_fctiwz(z);
        }
    }

    // convert integer "bit" chunk to floating-point value
    {
        f64 fw = msl_ldexp(one, q0);
        for (s32 i = jz; i >= 0; i--) {
            q[i] = fw * pio2_s32_to_f64(iq[i], magic);
            fw = fw * twon24;
        }
    }

    // compute PIo2[0..jk] * q[jz..0]
    for (s32 i = jz; i >= 0; i--) {
        f64 fw = zero;
        for (s32 k = 0; k <= jk && k <= jz - i; k++) fw = ppc_fmadd(kPIo2[k], q[i + k], fw);
        fq[jz - i] = fw;
    }

    // compress fq[] into y[]
    switch (prec) {
    case 0: {
        f64 fw = zero;
        for (s32 i = jz; i >= 0; i--) fw = fw + fq[i];
        y[0] = (ih == 0) ? fw : -fw;
        break;
    }
    case 1:
    case 2: {
        f64 fw = zero;
        for (s32 i = jz; i >= 0; i--) fw = fw + fq[i];
        y[0] = (ih == 0) ? fw : -fw;
        fw = fq[0] - fw;
        for (s32 i = 1; i <= jz; i++) fw = fw + fq[i];
        y[1] = (ih == 0) ? fw : -fw;
        break;
    }
    case 3: {
        for (s32 i = jz; i > 0; i--) {
            const f64 fw = fq[i - 1] + fq[i];
            fq[i] = fq[i] + (fq[i - 1] - fw);
            fq[i - 1] = fw;
        }
        for (s32 i = jz; i > 1; i--) {
            const f64 fw = fq[i - 1] + fq[i];
            fq[i] = fq[i] + (fq[i - 1] - fw);
            fq[i - 1] = fw;
        }
        f64 fw = zero;
        for (s32 i = jz; i >= 2; i--) fw = fw + fq[i];
        if (ih == 0) {
            y[0] = fq[0];
            y[1] = fq[1];
            y[2] = fw;
        } else {
            y[0] = -fq[0];
            y[1] = -fq[1];
            y[2] = -fw;
        }
        break;
    }
    }
    return n & 7;
}

// ---------------------------------------------------------------- atan

// atan, atan2, acos (and acosf, copysign), reconstructed from main.dol.


// Values the code loads with lfs from 805ABAD0 / 805ABAD4 (float NaN 0x7FFFFFFF
// and +inf), widened to double as lfs does.
static const f64 kAcosNaN = dbl_make(0x7FFFFFFF, 0xE0000000);  /*805ABAD0*/
static const f64 kAcosInf = dbl_make(0x7FF00000, 0x00000000);  /*805ABAD4*/

// MSL's inline sqrt (frsqrte + 4 Newton steps), inlined twice into
// __ieee754_acos with the same constants and the same operation order.
static f64 acos_sqrt(f64 z) {
    const f64 zero = dbl_make(0x00000000, 0x00000000);   /*805B6CD8*/
    const f64 half = dbl_make(0x3FE00000, 0x00000000);   /*805B6D50*/
    const f64 three = dbl_make(0x40080000, 0x00000000);  /*805B6D58*/
    if (z > zero) {  // fcmpo + ble: NaN falls to the else chain
        f64 g = ppc_frsqrte(z);
        for (int i = 0; i < 4; ++i) {  // unrolled in the asm
            f64 t = g * g;
            g = half * g;
            t = ppc_fnmsub(z, t, three);
            g = g * t;
        }
        return z * g;
    }
    if (zero == z)
        return zero;
    if (z == zero)
        return kAcosInf;  // unreachable, kept as compiled
    return kAcosNaN;
}

// 802047E8 __ieee754_acos
f64 msl_ieee754_acos(f64 x) {
    const f64 zero = dbl_make(0x00000000, 0x00000000);     /*805B6CD8*/
    const f64 pi = dbl_make(0x400921FB, 0x54442D18);       /*805B6CE0*/
    const f64 pio2_hi = dbl_make(0x3FF921FB, 0x54442D18);  /*805B6CE8*/
    const f64 pio2_lo = dbl_make(0x3C91A626, 0x33145C07);  /*805B6CF0*/
    const f64 pS0 = dbl_make(0x3FC55555, 0x55555555);      /*805B6CF8*/
    const f64 pS1 = dbl_make(0xBFD4D612, 0x03EB6F7D);      /*805B6D00*/
    const f64 pS2 = dbl_make(0x3FC9C155, 0x0E884455);      /*805B6D08*/
    const f64 pS3 = dbl_make(0xBFA48228, 0xB5688F3B);      /*805B6D10*/
    const f64 pS4 = dbl_make(0x3F49EFE0, 0x7501B288);      /*805B6D18*/
    const f64 pS5 = dbl_make(0x3F023DE1, 0x0DFDF709);      /*805B6D20*/
    const f64 one = dbl_make(0x3FF00000, 0x00000000);      /*805B6D28*/
    const f64 qS1 = dbl_make(0xC0033A27, 0x1C8A2D4B);      /*805B6D30*/
    const f64 qS2 = dbl_make(0x40002AE5, 0x9C598AC8);      /*805B6D38*/
    const f64 qS3 = dbl_make(0xBFE6066C, 0x1B8D0159);      /*805B6D40*/
    const f64 qS4 = dbl_make(0x3FB3B8C5, 0xB12E9282);      /*805B6D48*/
    const f64 half = dbl_make(0x3FE00000, 0x00000000);     /*805B6D50*/
    const f64 two = dbl_make(0x40000000, 0x00000000);      /*805B6D60*/

    const s32 hx = static_cast<s32>(dbl_hi(x));
    const s32 ix = hx & 0x7FFFFFFF;
    if (ix >= 0x3FF00000) {  // |x| >= 1
        if (((static_cast<u32>(ix) - 0x3FF00000u) | dbl_lo(x)) == 0) {  // |x| == 1
            if (hx > 0)
                return zero;
            return pi;
        }
        return kAcosNaN;  // |x| > 1 or NaN
    }
    if (ix < 0x3FE00000) {  // |x| < 0.5
        if (ix <= 0x3C600000)  // |x| <= 2^-57
            return pio2_hi;
        const f64 z = x * x;
        f64 p = ppc_fmadd(pS5, z, pS4);
        p = ppc_fmadd(z, p, pS3);
        f64 q = ppc_fmadd(qS4, z, qS3);
        p = ppc_fmadd(z, p, pS2);
        q = ppc_fmadd(z, q, qS2);
        p = ppc_fmadd(z, p, pS1);
        q = ppc_fmadd(z, q, qS1);
        p = ppc_fmadd(z, p, pS0);
        q = ppc_fmadd(z, q, one);
        p = z * p;
        const f64 r = p / q;
        f64 t = ppc_fnmsub(x, r, pio2_lo);  // pio2_lo - x*r
        t = x - t;
        return pio2_hi - t;
    }
    if (hx < 0) {  // x < -0.5
        f64 z = one + x;
        z = half * z;
        f64 p = ppc_fmadd(pS5, z, pS4);
        f64 q = ppc_fmadd(qS4, z, qS3);
        p = ppc_fmadd(z, p, pS3);
        q = ppc_fmadd(z, q, qS2);
        p = ppc_fmadd(z, p, pS2);
        q = ppc_fmadd(z, q, qS1);
        p = ppc_fmadd(z, p, pS1);
        q = ppc_fmadd(z, q, one);
        p = ppc_fmadd(z, p, pS0);
        p = z * p;
        const f64 s = acos_sqrt(z);
        const f64 r = p / q;
        f64 w = ppc_fmsub(r, s, pio2_lo);  // r*s - pio2_lo
        w = s + w;
        return ppc_fnmsub(two, w, pi);  // pi - 2*(s+w)
    }
    // x > 0.5
    f64 z = one - x;
    z = half * z;
    const f64 s = acos_sqrt(z);
    const f64 df = dbl_with_lo(s, 0);
    f64 p = ppc_fmadd(pS5, z, pS4);
    p = ppc_fmadd(z, p, pS3);
    const f64 cn = ppc_fnmsub(df, df, z);  // z - df*df
    p = ppc_fmadd(z, p, pS2);
    f64 q = ppc_fmadd(qS4, z, qS3);
    p = ppc_fmadd(z, p, pS1);
    q = ppc_fmadd(z, q, qS2);
    p = ppc_fmadd(z, p, pS0);
    q = ppc_fmadd(z, q, qS1);
    const f64 cd = s + df;
    p = z * p;
    q = ppc_fmadd(z, q, one);
    const f64 c = cn / cd;
    const f64 r = p / q;
    f64 w = ppc_fmadd(r, s, c);  // r*s + c
    w = df + w;
    return two * w;
}

// 80204AF8 __ieee754_atan2
f64 msl_ieee754_atan2(f64 y, f64 x) {
    const f64 pi = dbl_make(0x400921FB, 0x54442D18);           /*805B6D68*/
    const f64 neg_pi = dbl_make(0xC00921FB, 0x54442D18);       /*805B6D70*/
    const f64 neg_pi_o_2 = dbl_make(0xBFF921FB, 0x54442D18);   /*805B6D78*/
    const f64 pi_o_2 = dbl_make(0x3FF921FB, 0x54442D18);       /*805B6D80*/
    const f64 pi_o_4 = dbl_make(0x3FE921FB, 0x54442D18);       /*805B6D88*/
    const f64 neg_pi_o_4 = dbl_make(0xBFE921FB, 0x54442D18);   /*805B6D90*/
    const f64 three_pi_o_4 = dbl_make(0x4002D97C, 0x7F3321D2);  /*805B6D98*/
    const f64 neg_3pi_o_4 = dbl_make(0xC002D97C, 0x7F3321D2);  /*805B6DA0*/
    const f64 zero = dbl_make(0x00000000, 0x00000000);         /*805B6DA8*/
    const f64 neg_zero = dbl_make(0x80000000, 0x00000000);     /*805B6DB0*/
    const f64 pi_lo = dbl_make(0x3CA1A626, 0x33145C07);        /*805B6DB8*/

    const u32 hx = dbl_hi(x);
    const u32 lx = dbl_lo(x);
    const u32 hy = dbl_hi(y);
    const u32 ly = dbl_lo(y);
    const u32 ix = hx & 0x7FFFFFFFu;
    const u32 iy = hy & 0x7FFFFFFFu;
    const bool x_nan = (ix | ((lx | (0u - lx)) >> 31)) > 0x7FF00000u;  // cmplw
    if (x_nan || (iy | ((ly | (0u - ly)) >> 31)) > 0x7FF00000u) {
        // fadd f1, x, y with a NaN operand: PowerPC returns frA (x) if it is
        // a NaN, else frB (y), quieted. Spelled out because the host compiler
        // may swap the operands of x + y, which changes the NaN payload.
        const f64 n = x_nan ? x : y;
        return dbl_with_hi(n, dbl_hi(n) | 0x00080000u);
    }
    if (((hx - 0x3FF00000u) | lx) == 0)  // x == 1.0
        return msl_atan(y);
    const s32 m = static_cast<s32>(((hx >> 30) & 2u) | (hy >> 31));  // 2*sign(x) + sign(y)

    if ((iy | ly) == 0) {  // y == 0
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return pi;
        case 3:
            return neg_pi;
        }
    }
    if ((ix | lx) == 0)  // x == 0
        return static_cast<s32>(hy) < 0 ? neg_pi_o_2 : pi_o_2;
    if (ix == 0x7FF00000u) {  // x is INF
        if (iy == 0x7FF00000u) {
            switch (m) {
            case 0:
                return pi_o_4;
            case 1:
                return neg_pi_o_4;
            case 2:
                return three_pi_o_4;
            case 3:
                return neg_3pi_o_4;
            }
        } else {
            switch (m) {
            case 0:
                return zero;
            case 1:
                return neg_zero;
            case 2:
                return pi;
            case 3:
                return neg_pi;
            }
        }
    }
    if (iy == 0x7FF00000u)  // y is INF
        return static_cast<s32>(hy) < 0 ? neg_pi_o_2 : pi_o_2;

    const s32 k = static_cast<s32>(iy - ix) >> 20;  // srawi
    f64 z;
    if (k > 60)  // |y/x| > 2^60
        z = pi_o_2;
    else if (static_cast<s32>(hx) < 0 && k < -60)  // |y|/x < -2^60
        z = zero;
    else
        z = msl_atan(std::fabs(y / x));
    switch (m) {
    case 0:
        return z;
    case 1:
        return dbl_with_hi(z, dbl_hi(z) ^ 0x80000000u);  // xoris on the high word
    case 2:
        return pi - (z - pi_lo);
    default:
        return (z - pi_lo) - pi;
    }
}

// 80206F14 atan
f64 msl_atan(f64 x) {
    static const f64 atanhi[4] = {
        dbl_make(0x3FDDAC67, 0x0561BB4F),  /*80274480*/ // atan(0.5)hi
        dbl_make(0x3FE921FB, 0x54442D18),  /*80274488*/ // atan(1.0)hi
        dbl_make(0x3FEF730B, 0xD281F69B),  /*80274490*/ // atan(1.5)hi
        dbl_make(0x3FF921FB, 0x54442D18),  /*80274498*/ // atan(inf)hi
    };
    static const f64 atanlo[4] = {
        dbl_make(0x3C7A2B7F, 0x222F65E2),  /*802744A0*/
        dbl_make(0x3C81A626, 0x33145C07),  /*802744A8*/
        dbl_make(0x3C700788, 0x7AF0CBBD),  /*802744B0*/
        dbl_make(0x3C91A626, 0x33145C07),  /*802744B8*/
    };
    static const f64 aT[11] = {
        dbl_make(0x3FD55555, 0x5555550D),  /*802744C0*/
        dbl_make(0xBFC99999, 0x9998EBC4),  /*802744C8*/
        dbl_make(0x3FC24924, 0x920083FF),  /*802744D0*/
        dbl_make(0xBFBC71C6, 0xFE231671),  /*802744D8*/
        dbl_make(0x3FB745CD, 0xC54C206E),  /*802744E0*/
        dbl_make(0xBFB3B0F2, 0xAF749A6D),  /*802744E8*/
        dbl_make(0x3FB10D66, 0xA0D03D51),  /*802744F0*/
        dbl_make(0xBFADDE2D, 0x52DEFD9A),  /*802744F8*/
        dbl_make(0x3FA97B4B, 0x24760DEB),  /*80274500*/
        dbl_make(0xBFA2B444, 0x2C6A6C2F),  /*80274508*/
        dbl_make(0x3F90AD3A, 0xE322DA11),  /*80274510*/
    };
    const f64 huge = dbl_make(0x7E37E43C, 0x8800759C);    /*805B7020*/ // 1e300
    const f64 one = dbl_make(0x3FF00000, 0x00000000);     /*805B7028*/
    const f64 two = dbl_make(0x40000000, 0x00000000);     /*805B7030*/
    const f64 one_half = dbl_make(0x3FF80000, 0x00000000);  /*805B7038*/ // 1.5
    const f64 neg_one = dbl_make(0xBFF00000, 0x00000000);   /*805B7040*/

    const s32 hx = static_cast<s32>(dbl_hi(x));
    const s32 ix = hx & 0x7FFFFFFF;
    s32 id;
    if (ix >= 0x44100000) {  // |x| >= 2^66
        if (ix > 0x7FF00000 || (ix == 0x7FF00000 && dbl_lo(x) != 0))
            return x + x;  // NaN
        if (hx > 0)
            return atanhi[3] + atanlo[3];
        const f64 t = -atanhi[3];
        return t - atanlo[3];
    }
    if (ix < 0x3FDC0000) {  // |x| < 0.4375
        if (ix < 0x3E200000) {  // |x| < 2^-29
            if (huge + x > one)  // raise inexact
                return x;
        }
        id = -1;
    } else {
        const f64 ax = std::fabs(x);
        if (ix < 0x3FF30000) {  // |x| < 1.1875
            if (ix < 0x3FE60000) {  // 7/16 <= |x| < 11/16
                id = 0;
                const f64 d = two + ax;
                const f64 n = ppc_fmsub(two, ax, one);  // 2x - 1
                x = n / d;
            } else {  // 11/16 <= |x| < 19/16
                id = 1;
                const f64 n = ax - one;
                const f64 d = one + ax;
                x = n / d;
            }
        } else {
            if (ix < 0x40038000) {  // |x| < 2.4375
                id = 2;
                const f64 n = ax - one_half;
                const f64 d = ppc_fmadd(one_half, ax, one);  // 1.5x + 1
                x = n / d;
            } else {  // 2.4375 <= |x| < 2^66
                id = 3;
                x = neg_one / ax;
            }
        }
    }
    const f64 z = x * x;
    const f64 w = z * z;
    // odd and even terms of the polynomial, interleaved as in the asm
    f64 p1 = ppc_fmadd(w, aT[10], aT[8]);
    f64 p2 = ppc_fmadd(w, aT[9], aT[7]);
    p1 = ppc_fmadd(w, p1, aT[6]);
    p2 = ppc_fmadd(w, p2, aT[5]);
    p1 = ppc_fmadd(w, p1, aT[4]);
    p2 = ppc_fmadd(w, p2, aT[3]);
    p1 = ppc_fmadd(w, p1, aT[2]);
    p2 = ppc_fmadd(w, p2, aT[1]);
    p1 = ppc_fmadd(w, p1, aT[0]);
    const f64 s2 = w * p2;
    const f64 s1 = z * p1;
    if (id < 0) {
        const f64 s = s1 + s2;
        return ppc_fnmsub(x, s, x);  // x - x*(s1+s2)
    }
    const f64 s = s1 + s2;
    f64 t = ppc_fmsub(x, s, atanlo[id]);  // x*(s1+s2) - atanlo
    t = t - x;
    f64 r = atanhi[id] - t;
    if (hx < 0)
        r = -r;  // fneg
    return r;
}

// 8020712C copysign
f64 msl_copysign(f64 x, f64 y) {
    // rlwimi: magnitude bits of x's high word, sign bit of y's
    return dbl_with_hi(x, (dbl_hi(y) & 0x80000000u) | (dbl_hi(x) & 0x7FFFFFFFu));
}

// 8020780C acos
f64 msl_acos(f64 x) { return msl_ieee754_acos(x); }

// 8020782C atan2
f64 msl_atan2(f64 y, f64 x) { return msl_ieee754_atan2(y, x); }

// 802078D4 acosf
f32 msl_acosf(f32 x) { return static_cast<f32>(msl_acos(x)); }  // frsp

// ---------------------------------------------------------------- pow

// MSL_C pow / fmod / floor / frexp / ldexp / modf, reconstructed from main.dol
// (fdlibm e_pow.c, e_fmod.c, s_floor.c, s_frexp.c, s_modf.c and MSL's ldexp).
// Every fused PowerPC op is a ppc_* helper; every other op is a separately
// rounded double op in the order of the assembly.


// File-local PowerPC word helpers: slw/srw use the low 6 bits of the shift
// count (32..63 gives 0), sraw fills with the sign bit for 32..63.
static inline u32 pw_slw(u32 x, s32 n) {
    const u32 s = static_cast<u32>(n) & 63u;
    return s > 31u ? 0u : x << s;
}
static inline u32 pw_srw(u32 x, s32 n) {
    const u32 s = static_cast<u32>(n) & 63u;
    return s > 31u ? 0u : x >> s;
}
static inline u32 pw_sraw(u32 x, s32 n) {
    const u32 s = static_cast<u32>(n) & 63u;
    const s32 v = static_cast<s32>(x);
    return static_cast<u32>(s > 31u ? (v < 0 ? -1 : 0) : v >> s);
}
// fabs / fneg: sign bit operations, as the FPU does them.
static inline f64 pw_fabs(f64 x) { return dbl_make(dbl_hi(x) & 0x7FFFFFFFu, dbl_lo(x)); }
static inline f64 pw_fneg(f64 x) { return dbl_make(dbl_hi(x) ^ 0x80000000u, dbl_lo(x)); }
// PowerPC NaN results for an op on frA = a, frB = b, frC = c whose host
// result r is a NaN: the first NaN operand in a, b, c order, quieted, else
// the default NaN 0x7FF80000_00000000. The host differs: x86 makes
// 0xFFF80000_00000000, fnm* helpers negate NaNs, and the compiler may swap
// the operands of a commutative op.
static inline bool pw_isnan(f64 x) {
    const u32 h = dbl_hi(x) & 0x7FFFFFFFu;
    return h > 0x7FF00000u || (h == 0x7FF00000u && dbl_lo(x) != 0);
}
static inline f64 pw_nan(f64 r, f64 a, f64 b, f64 c) {
    if (!pw_isnan(r)) return r;
    if (pw_isnan(a)) return dbl_make(dbl_hi(a) | 0x00080000u, dbl_lo(a));
    if (pw_isnan(b)) return dbl_make(dbl_hi(b) | 0x00080000u, dbl_lo(b));
    if (pw_isnan(c)) return dbl_make(dbl_hi(c) | 0x00080000u, dbl_lo(c));
    return dbl_make(0x7FF80000u, 0u);
}

// 80204D88 __ieee754_fmod
f64 msl_ieee754_fmod(f64 x, f64 y) {
    static constexpr f64 kZero[2] = {0x0.0p+0, -0x0.0p+0};  // 80274200

    const u32 hy_raw = dbl_hi(y);             // r10
    const u32 hx_raw = dbl_hi(x);             // r6
    u32 ly = dbl_lo(y);                       // r5
    const u32 hy_abs = hy_raw & 0x7FFFFFFFu;  // r8
    const u32 sx = hx_raw & 0x80000000u;      // r0
    u32 lx = dbl_lo(x);                       // r4
    const u32 hx_abs = hx_raw ^ sx;           // r7

    // y = 0, x not finite, or y NaN
    if ((hy_abs | ly) == 0 || static_cast<s32>(hx_abs) >= 0x7FF00000 ||
        (hy_abs | ((ly | (0u - ly)) >> 31)) > 0x7FF00000u) {
        const f64 p = pw_nan(x * y, x, y, y);  // fmul f0, f1, f0
        return pw_nan(p / p, p, p, p);
    }
    if (static_cast<s32>(hx_abs) <= static_cast<s32>(hy_abs)) {
        if (static_cast<s32>(hx_abs) < static_cast<s32>(hy_abs) || lx < ly) return x;  // |x| < |y|
        if (lx == ly) return kZero[sx >> 31];                                          // |x| = |y|
    }

    // ix = ilogb(x)
    s32 ix;
    if (static_cast<s32>(hx_abs) < 0x00100000) {
        if (hx_abs == 0) {
            ix = -1043;
            for (u32 i = lx; static_cast<s32>(i) > 0; i <<= 1) ix -= 1;
        } else {
            ix = -1022;
            for (u32 i = hx_abs << 11; static_cast<s32>(i) > 0; i <<= 1) ix -= 1;
        }
    } else {
        ix = (static_cast<s32>(hx_abs) >> 20) - 1023;
    }
    // iy = ilogb(y)
    s32 iy;
    if (static_cast<s32>(hy_abs) < 0x00100000) {
        if (hy_abs == 0) {
            iy = -1043;
            for (u32 i = ly; static_cast<s32>(i) > 0; i <<= 1) iy -= 1;
        } else {
            iy = -1022;
            for (u32 i = hy_abs << 11; static_cast<s32>(i) > 0; i <<= 1) iy -= 1;
        }
    } else {
        iy = (static_cast<s32>(hy_abs) >> 20) - 1023;
    }

    // align the significands
    u32 hx;  // r9
    if (ix >= -1022) {
        hx = 0x00100000u | (hx_abs & 0x000FFFFFu);
    } else {
        const s32 n = -1022 - ix;
        if (n <= 31) {
            hx = pw_slw(hx_abs, n) | pw_srw(lx, 32 - n);
            lx = pw_slw(lx, n);
        } else {
            hx = pw_slw(lx, n - 32);
            lx = 0;
        }
    }
    u32 hy;  // r7
    if (iy >= -1022) {
        hy = 0x00100000u | (hy_raw & 0x000FFFFFu);
    } else {
        const s32 n = -1022 - iy;
        if (n <= 31) {
            hy = pw_slw(hy_abs, n) | pw_srw(ly, 32 - n);
            ly = pw_slw(ly, n);
        } else {
            hy = pw_slw(ly, n - 32);
            ly = 0;
        }
    }

    // fixed point fmod (ctr loop)
    u32 ctr = static_cast<u32>(ix - iy);
    if (ctr != 0) {
        do {
            u32 hz = hx - hy;
            const u32 lz = lx - ly;
            if (lx < ly) hz -= 1;
            if (static_cast<s32>(hz) < 0) {
                hx = hx + (hx + (lx >> 31));
                lx = lx + lx;
            } else {
                if ((hz | lz) == 0) return kZero[sx >> 31];  // exact
                hx = hz + (hz + (lz >> 31));
                lx = lz + lz;
            }
        } while (--ctr != 0);
    }
    {
        u32 hz = hx - hy;
        const u32 lz = lx - ly;
        if (lx < ly) hz -= 1;
        if (static_cast<s32>(hz) >= 0) {
            hx = hz;
            lx = lz;
        }
    }

    // convert back to floating value and restore the sign
    if ((hx | lx) == 0) return kZero[sx >> 31];
    while (static_cast<s32>(hx) < 0x00100000) {
        hx = hx + (hx + (lx >> 31));
        lx = lx + lx;
        iy -= 1;
    }
    if (iy >= -1022) {
        return dbl_make(((hx - 0x00100000u) | (static_cast<u32>(iy + 1023) << 20)) | sx, lx);
    }
    // subnormal result (no multiply by one here)
    const s32 n = -1022 - iy;
    if (n <= 20) {
        lx = pw_srw(lx, n) | pw_slw(hx, 32 - n);
        hx = pw_sraw(hx, n);
    } else if (n <= 31) {
        lx = pw_slw(hx, 32 - n) | pw_srw(lx, n);
        hx = sx;
    } else {
        lx = pw_sraw(hx, n - 32);
        hx = sx;
    }
    return dbl_make(hx | sx, lx);
}

// 802050C4 __ieee754_pow
f64 msl_ieee754_pow(f64 x, f64 y) {
    static constexpr f64 kBp[2] = {0x1.0p+0, 0x1.8p+0};                // 80274210
    static constexpr f64 kDpH[2] = {0x0.0p+0, 0x1.2b80340000000p-1};    // 80274220
    static constexpr f64 kDpL[2] = {0x0.0p+0, 0x1.cfdeb43cfd006p-27};   // 80274230
    static constexpr f64 kOne = 0x1.0p+0;                               // 805B6DC0
    static constexpr f64 kZero = 0x0.0p+0;                              // 805B6DC8
    static constexpr f64 kHalf = 0x1.0p-1;                              // 805B6DD0
    static constexpr f64 kThree = 0x1.8p+1;                             // 805B6DD8
    static constexpr f64 kThird = 0x1.5555555555555p-2;                 // 805B6DE8
    static constexpr f64 kQuarter = 0x1.0p-2;                           // 805B6DF0
    static constexpr f64 kIvln2H = 0x1.7154760000000p+0;                // 805B6DF8
    static constexpr f64 kIvln2L = 0x1.4ae0bf85ddf44p-26;               // 805B6E00
    static constexpr f64 kIvln2 = 0x1.71547652b82fep+0;                 // 805B6E08
    static constexpr f64 kTwo53 = 0x1.0p+53;                            // 805B6E10
    static constexpr f64 kL1 = 0x1.3333333333303p-1;                    // 805B6E18
    static constexpr f64 kL2 = 0x1.b6db6db6fabffp-2;                    // 805B6E20
    static constexpr f64 kL3 = 0x1.55555518f264dp-2;                    // 805B6E28
    static constexpr f64 kL4 = 0x1.17460a91d4101p-2;                    // 805B6E30
    static constexpr f64 kL5 = 0x1.d864a93c9db65p-3;                    // 805B6E38
    static constexpr f64 kL6 = 0x1.a7e284a454eefp-3;                    // 805B6E40
    static constexpr f64 kCpH = 0x1.ec709e0000000p-1;                   // 805B6E48
    static constexpr f64 kCpL = -0x1.e2fe0145b01f5p-28;                 // 805B6E50
    static constexpr f64 kCp = 0x1.ec709dc3a03fdp-1;                    // 805B6E58
    static constexpr f64 kNegOne = -0x1.0p+0;                           // 805B6E60
    static constexpr f64 kHuge = 0x1.7e43c8800759cp+996;                // 805B6E68 (1e300)
    static constexpr f64 kOvt = 0x1.71547652b82fep-54;                  // 805B6E70
    static constexpr f64 kTiny = 0x1.56e1fc2f8f359p-997;                // 805B6E78 (1e-300)
    static constexpr f64 kLg2H = 0x1.62e4300000000p-1;                  // 805B6E80
    static constexpr f64 kLg2 = 0x1.62e42fefa39efp-1;                   // 805B6E88
    static constexpr f64 kLg2L = -0x1.05c610ca86c39p-29;                // 805B6E90
    static constexpr f64 kP1 = 0x1.555555555553ep-3;                    // 805B6E98
    static constexpr f64 kP2 = -0x1.6c16c16bebd93p-9;                   // 805B6EA0
    static constexpr f64 kP3 = 0x1.1566aaf25de2cp-14;                   // 805B6EA8
    static constexpr f64 kP4 = -0x1.bbd41c5d26bf1p-20;                  // 805B6EB0
    static constexpr f64 kP5 = 0x1.6376972bea4d0p-25;                   // 805B6EB8
    static constexpr f64 kTwo = 0x1.0p+1;                               // 805B6EC0
    static constexpr f64 kI2dMagic = 0x1.0000080000000p+52;             // 805B6EC8 (4330000080000000)

    const s32 hy = static_cast<s32>(dbl_hi(y));  // r5
    const u32 ly = dbl_lo(y);                    // r11
    const s32 iy = hy & 0x7FFFFFFF;              // r7
    const s32 hx = static_cast<s32>(dbl_hi(x));  // r0
    const u32 lx = dbl_lo(x);                    // r10
    s32 ix = hx & 0x7FFFFFFF;                    // r6

    // y == 0: x**0 = 1
    if ((static_cast<u32>(iy) | ly) == 0) return kOne;
    // x or y NaN
    if (ix > 0x7FF00000 || (ix == 0x7FF00000 && lx != 0) || iy > 0x7FF00000 ||
        (iy == 0x7FF00000 && ly != 0)) {
        return pw_nan(x + y, x, y, y);  // fadd f1, f1(x), f0(y)
    }

    // yisint (x < 0 only): 0 = y not an integer, 1 = odd, 2 = even
    s32 yisint = 0;  // r4
    if (hx < 0) {
        if (iy >= 0x43400000) {
            yisint = 2;
        } else if (iy >= 0x3FF00000) {
            const s32 k = (iy >> 20) - 0x3FF;
            if (k > 20) {
                const u32 j = pw_srw(ly, 52 - k);
                if (pw_slw(j, 52 - k) == ly) yisint = 2 - static_cast<s32>(j & 1u);
            } else if (ly == 0) {
                const u32 j = pw_sraw(static_cast<u32>(iy), 20 - k);
                if (static_cast<s32>(pw_slw(j, 20 - k)) == iy) yisint = 2 - static_cast<s32>(j & 1u);
            }
        }
    }

    // special values of y
    if (ly == 0) {
        if (iy == 0x7FF00000) {  // y is +-inf
            if (((static_cast<u32>(ix) - 0x3FF00000u) | lx) == 0) return pw_nan(y - y, y, y, y);  // +-1**inf
            if (ix >= 0x3FF00000) return hy >= 0 ? y : kZero;                  // |x| >= 1
            return hy < 0 ? pw_fneg(y) : kZero;                                // |x| < 1
        }
        if (iy == 0x3FF00000) {  // y is +-1
            if (hy < 0) return kOne / x;
            return x;
        }
        if (hy == 0x40000000) return x * x;  // y is 2
        if (hy == 0x3FE00000 && hx >= 0) {   // y is 0.5: MSL's inline sqrt
            if (x > kZero) {
                f64 g = ppc_frsqrte(x);
                for (s32 i = 0; i < 4; ++i) {  // x = +inf: frsqrte 0, inf*0 makes a NaN
                    const f64 gg = g * g;
                    const f64 h = kHalf * g;
                    g = h * pw_nan(ppc_fnmsub(x, gg, kThree), x, kThree, gg);
                }
                return x * g;
            }
            if (kZero == x) return kZero;
            if (x == kZero) return dbl_make(0x7FF00000u, 0u);  // __float_huge 805ABAD4
            return dbl_make(0x7FFFFFFFu, 0xE0000000u);          // __float_nan 805ABAD0 (lfs)
        }
    }

    f64 ax = pw_fabs(x);  // 0x48(r1)
    // special values of x
    if (lx == 0) {
        if (ix == 0x7FF00000 || ix == 0 || ix == 0x3FF00000) {
            f64 z = ax;
            if (hy < 0) z = kOne / ax;
            if (hx < 0) {
                if (((static_cast<u32>(ix) - 0x3FF00000u) | static_cast<u32>(yisint)) == 0) {
                    const f64 d = z - z;  // (-1)**non-int is NaN (0/0)
                    z = pw_nan(d / d, d, d, d);
                } else if (yisint == 1) {
                    z = pw_fneg(z);
                }
            }
            return z;
        }
    }

    const s32 nsgn = (hx >> 31) + 1;  // r0: 0 if x < 0
    // (x < 0)**(non-int): errno = EDOM (33, r13-0x7160; errno is not modelled)
    if ((nsgn | yisint) == 0) return dbl_make(0x7FFFFFFFu, 0xE0000000u);  // __float_nan 805ABAD0

    f64 t1, t2;
    if (iy > 0x41E00000) {  // |y| > 2**31
        if (iy > 0x43F00000) {  // |y| > 2**64
            if (ix <= 0x3FEFFFFF) return hy < 0 ? dbl_make(0x7FF00000u, 0u) : kZero;  // 805B6DE0
            if (ix >= 0x3FF00000) return hy > 0 ? dbl_make(0x7FF00000u, 0u) : kZero;
        }
        if (ix < 0x3FEFFFFF) return hy < 0 ? dbl_make(0x7FF00000u, 0u) : kZero;
        if (ix > 0x3FF00000) return hy > 0 ? dbl_make(0x7FF00000u, 0u) : kZero;
        // |1-x| <= 2**-20: log2(x) from a series in t = x-1
        const f64 t = x - kOne;
        const f64 a = ppc_fnmsub(kQuarter, t, kThird);
        const f64 tt = t * t;
        const f64 b = ppc_fnmsub(t, a, kHalf);
        const f64 u = kIvln2H * t;
        const f64 w = tt * b;
        const f64 iw = kIvln2 * w;
        const f64 v = ppc_fmsub(kIvln2L, t, iw);
        t1 = dbl_with_lo(u + v, 0u);
        t2 = v - (t1 - u);
    } else {
        s32 n = 0;  // r10
        // subnormal x
        if (ix < 0x00100000) {
            ax = ax * kTwo53;
            n = -53;
            ix = static_cast<s32>(dbl_hi(ax));
        }
        const s32 j = ix & 0x000FFFFF;
        s32 ixm = j | 0x3FF00000;  // normalized ix
        n = static_cast<s32>(static_cast<u32>(ix >> 20) + static_cast<u32>(n)) - 0x3FF;
        s32 k;
        if (j <= 0x3988E) {
            k = 0;  // |x| < sqrt(3/2)
        } else if (j < 0xBB67A) {
            k = 1;  // |x| < sqrt(3)
        } else {
            ixm -= 0x00100000;
            k = 0;
            n += 1;
        }
        ax = dbl_with_hi(ax, static_cast<u32>(ixm));

        // ss = s_h + s_l = (x-bp[k])/(x+bp[k])
        const f64 bpk = kBp[k];
        const f64 u0 = ax - bpk;           // f31
        const f64 v0 = kOne / (ax + bpk);  // f28
        const f64 ss = u0 * v0;            // f1
        const f64 t_h0 = dbl_make(((static_cast<u32>(ixm >> 1) | 0x20000000u) + 0x00080000u) +
                                      (static_cast<u32>(k) << 18),
                                  0u);  // f12
        const f64 s2 = ss * ss;                 // f27
        const f64 s_h = dbl_with_lo(ss, 0u);    // f29
        const f64 thb = t_h0 - bpk;             // f13
        f64 r = ppc_fmadd(kL6, s2, kL5);        // f4
        const f64 sh2 = s_h * s_h;              // f0
        r = ppc_fmadd(s2, r, kL4);              // f3
        const f64 a = ppc_fnmsub(s_h, t_h0, u0);  // f31 = u - s_h*t_h
        r = ppc_fmadd(s2, r, kL3);              // f12
        const f64 t_l0 = ax - thb;              // f30
        const f64 tn = dbl_make(0x43300000u, static_cast<u32>(n) ^ 0x80000000u) - kI2dMagic;  // (double)n
        const f64 s4 = s2 * s2;                 // f13
        r = ppc_fmadd(s2, r, kL2);              // f11
        const f64 b = ppc_fnmsub(s_h, t_l0, a);   // f12 = (u - s_h*t_h) - s_h*t_l
        r = ppc_fmadd(s2, r, kL1);              // f9
        const f64 s_l = v0 * b;                 // f27
        r = s4 * r;                             // f12
        const f64 shs = s_h + ss;               // f11
        const f64 th3 = kThree + sh2;           // f9
        r = ppc_fmadd(s_l, shs, r);             // f12
        // t_h = 3 + s_h**2 + r, t_l
        const f64 t_h = dbl_with_lo(th3 + r, 0u);   // f9
        const f64 t_l = r - ((t_h - kThree) - sh2);  // f0
        // u + v = ss*(1 + ...)
        const f64 u = s_h * t_h;                         // f10
        const f64 v = ppc_fmadd(s_l, t_h, t_l * ss);     // f4
        // 2/(3log2)*(ss + ...)
        const f64 p_h = dbl_with_lo(u + v, 0u);          // f1
        const f64 p_l = v - (p_h - u);                   // f0
        const f64 z_h = kCpH * p_h;                      // f8
        const f64 z_l = kDpL[k] + ppc_fmadd(kCpL, p_h, kCp * p_l);  // f1
        // log2(ax) = (ss + ...)*2/(3log2) = n + dp_h + z_h + z_l
        t1 = dbl_with_lo(tn + ((z_h + z_l) + kDpH[k]), 0u);
        t2 = z_l - (((t1 - tn) - kDpH[k]) - z_h);
    }

    // s = -1 if x < 0 and y is an odd integer
    f64 s = kOne;  // f31
    if ((nsgn | (yisint - 1)) == 0) s = kNegOne;

    // split y into y1 + y2 and compute (y1+y2)*(t1+t2)
    const f64 y1 = dbl_with_lo(y, 0u);
    const f64 yt2 = y * t2;                        // f0
    const f64 ydiff = y - y1;                      // f1
    f64 p_h = y1 * t1;                             // f2 / 0x40(r1)
    const f64 p_l = ppc_fmadd(t1, ydiff, yt2);     // f12
    f64 z = p_l + p_h;
    s32 j = static_cast<s32>(dbl_hi(z));  // r6
    const u32 i = dbl_lo(z);              // r5
    if (j >= 0x40900000) {  // z >= 1024
        if (((static_cast<u32>(j) - 0x40900000u) | i) != 0) return kHuge * (kHuge * s);  // overflow
        const f64 zph = z - p_h;
        if (kOvt + p_l > zph) return kHuge * (kHuge * s);
    } else if ((j & 0x7FFFFFFF) >= 0x4090CC00) {  // z <= -1075
        if (((static_cast<u32>(j) + 0x3F6F3400u) | i) != 0) return kTiny * (kTiny * s);  // underflow
        const f64 zph = z - p_h;
        if (p_l <= zph) return kTiny * (kTiny * s);
    }

    // 2**(p_h+p_l)
    const s32 iz = j & 0x7FFFFFFF;
    const s32 kz = static_cast<s32>((static_cast<u32>(j) >> 20) & 0x7FFu);
    s32 n = 0;  // r3
    if (iz > 0x3FE00000) {  // |z| > 0.5: n = [z + 0.5]
        const u32 nn = static_cast<u32>(j) + pw_sraw(0x00100000u, kz - 0x3FE);
        const s32 k = static_cast<s32>((nn & 0x7FFFFFFFu) >> 20) - 0x3FF;
        const f64 t = dbl_make(nn & ~pw_sraw(0x000FFFFFu, k), 0u);
        n = static_cast<s32>(pw_sraw((nn & 0x000FFFFFu) | 0x00100000u, 20 - k));
        if (j < 0) n = -n;
        p_h = p_h - t;
    }
    const f64 t = dbl_with_lo(p_l + p_h, 0u);     // f11
    const f64 tlg = kLg2L * t;                    // f7
    const f64 pd = p_l - (t - p_h);               // f8
    const f64 u = kLg2H * t;                      // f10
    const f64 v = ppc_fmadd(kLg2, pd, tlg);       // f11
    z = u + v;                                    // f9
    const f64 tt = z * z;                         // f7
    const f64 w = v - (z - u);                    // f6
    f64 q = ppc_fmadd(kP5, tt, kP4);              // f5
    q = ppc_fmadd(tt, q, kP3);
    const f64 r = ppc_fmadd(z, w, w);             // f0 = w + z*w
    q = ppc_fmadd(tt, q, kP2);                    // f4
    q = ppc_fmadd(tt, q, kP1);                    // f3
    const f64 tq = tt * q;
    const f64 tb = z - tq;                        // f4 (t1)
    const f64 zt = z * tb;
    const f64 rq = zt / (tb - kTwo);
    z = kOne - ((rq - r) - z);
    j = static_cast<s32>(dbl_hi(z) + (static_cast<u32>(n) << 20));
    if ((j >> 20) <= 0) {
        z = msl_ldexp(z, n);  // subnormal output (bl 802073FC)
    } else {
        z = dbl_with_hi(z, static_cast<u32>(j));
    }
    return s * z;
}

// 80207228 floor
f64 msl_floor(f64 x) {
    static constexpr f64 kHuge = 0x1.7e43c8800759cp+996;  // 805B7050 (1e300)
    static constexpr f64 kZero = 0x0.0p+0;                // 805B7058

    u32 i0 = dbl_hi(x);  // r5
    u32 i1 = dbl_lo(x);  // r6
    const s32 j0 = static_cast<s32>((i0 >> 20) & 0x7FFu) - 0x3FF;
    if (j0 < 20) {
        if (j0 < 0) {  // |x| < 1
            if (kHuge + x > kZero) {  // raise inexact
                if (static_cast<s32>(i0) >= 0) {
                    i0 = 0;
                    i1 = 0;
                } else if (((i0 & 0x7FFFFFFFu) | i1) != 0) {
                    i0 = 0xBFF00000u;
                    i1 = 0;
                }
            }
        } else {
            const u32 i = pw_sraw(0x000FFFFFu, j0);
            if (((i0 & i) | i1) == 0) return x;  // x is integral
            if (kHuge + x > kZero) {
                if (static_cast<s32>(i0) < 0) i0 += pw_sraw(0x00100000u, j0);
                i0 &= ~i;
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) return x + x;  // inf or NaN
        return x;                       // x is integral
    } else {
        const u32 i = pw_srw(0xFFFFFFFFu, j0 - 20);
        if ((i1 & i) == 0) return x;  // x is integral
        if (kHuge + x > kZero) {
            if (static_cast<s32>(i0) < 0) {
                if (j0 == 20) {
                    i0 += 1;
                } else {
                    const u32 j = i1 + pw_slw(1u, 52 - j0);
                    if (j < i1) i0 += 1;  // carry
                    i1 = j;
                }
            }
            i1 &= ~i;
        }
    }
    return dbl_make(i0, i1);
}

// 80207370 frexp
f64 msl_frexp(f64 x, s32* exponent) {
    static constexpr f64 kTwo54 = 0x1.0p+54;  // 805B7060

    *exponent = 0;
    u32 hx = dbl_hi(x);               // r5
    u32 ix = hx & 0x7FFFFFFFu;        // r4
    const u32 lx = dbl_lo(x);         // r6
    if (static_cast<s32>(ix) >= 0x7FF00000 || (ix | lx) == 0) return x;  // 0, inf, NaN
    f64 v = x;  // 8(r1)
    if (static_cast<s32>(ix) < 0x00100000) {  // subnormal
        v = x * kTwo54;
        *exponent = -54;
        hx = dbl_hi(v);
        ix = hx & 0x7FFFFFFFu;
    }
    const u32 hi = (hx & 0x800FFFFFu) | 0x3FE00000u;
    *exponent = ((static_cast<s32>(ix) >> 20) + *exponent) - 0x3FE;
    return dbl_make(hi, dbl_lo(v));
}

// 802073FC ldexp
f64 msl_ldexp(f64 x, s32 n) {
    static constexpr f64 kZero = 0x0.0p+0;                 // 805B7068
    static constexpr f64 kTwo54 = 0x1.0p+54;               // 805B7070
    static constexpr f64 kTiny = 0x1.56e1fc2f8f359p-997;   // 805B7078 (1e-300)
    static constexpr f64 kHuge = 0x1.7e43c8800759cp+996;   // 805B7080 (1e300)
    static constexpr f64 kTwom54 = 0x1.0p-54;              // 805B7088

    // inlined fpclassify: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal
    const u32 hx0 = dbl_hi(x);
    const u32 e = hx0 & 0x7FF00000u;
    s32 cls;
    if (e == 0x7FF00000u) {
        cls = ((hx0 & 0x000FFFFFu) != 0 || dbl_lo(x) != 0) ? 1 : 2;
    } else if (e == 0) {
        cls = ((hx0 & 0x000FFFFFu) != 0 || dbl_lo(x) != 0) ? 5 : 3;
    } else {
        cls = 4;
    }
    if (cls <= 2) return x;     // NaN or inf
    if (kZero == x) return x;  // +-0

    f64 v = x;                  // 8(r1)
    u32 hx = dbl_hi(v);         // r5
    const u32 lx = dbl_lo(v);   // r6
    s32 k = static_cast<s32>((hx >> 20) & 0x7FFu);
    if (k == 0) {  // 0 or subnormal x
        if (((hx & 0x7FFFFFFFu) | lx) == 0) return x;
        v = v * kTwo54;
        hx = dbl_hi(v);
        k = static_cast<s32>((hx >> 20) & 0x7FFu) - 54;
        if (n < -50000) return kTiny * v;  // underflow
    }
    if (k == 0x7FF) return v + v;  // NaN or inf
    k = static_cast<s32>(static_cast<u32>(k) + static_cast<u32>(n));
    if (k > 0x7FE) return kHuge * msl_copysign(kHuge, v);  // overflow
    if (k > 0) return dbl_make((hx & 0x800FFFFFu) | (static_cast<u32>(k) << 20), dbl_lo(v));  // normal
    if (k <= -54) {
        if (n > 50000) return kHuge * msl_copysign(kHuge, v);  // overflow (n + k wrapped)
        return kTiny * msl_copysign(kTiny, v);                 // underflow
    }
    k += 54;  // subnormal result
    const f64 m = dbl_make((hx & 0x800FFFFFu) | (static_cast<u32>(k) << 20), dbl_lo(v));
    return kTwom54 * m;
}

// 802075C0 modf
f64 msl_modf(f64 x, f64* integral) {
    const u32 i0 = dbl_hi(x);  // r5
    const u32 i1 = dbl_lo(x);  // r6
    const s32 j0 = static_cast<s32>((i0 >> 20) & 0x7FFu) - 0x3FF;
    if (j0 < 20) {
        if (j0 < 0) {  // |x| < 1
            *integral = dbl_make(i0 & 0x80000000u, 0u);
            return x;
        }
        const u32 i = pw_sraw(0x000FFFFFu, j0);
        if (((i0 & i) | i1) == 0) {  // x is integral
            const f64 zero = dbl_make(i0 & 0x80000000u, 0u);
            *integral = x;
            return zero;
        }
        *integral = dbl_make(i0 & ~i, 0u);
        return x - *integral;
    }
    if (j0 > 51) {  // no fraction part (x stored as is, also for inf/NaN)
        const f64 zero = dbl_make(i0 & 0x80000000u, 0u);
        *integral = x;
        return zero;
    }
    const u32 i = pw_srw(0xFFFFFFFFu, j0 - 20);
    if ((i1 & i) == 0) {  // x is integral
        const f64 zero = dbl_make(i0 & 0x80000000u, 0u);
        *integral = x;
        return zero;
    }
    *integral = dbl_make(i0, i1 & ~i);
    return x - *integral;
}

// 8020784C fmod
f64 msl_fmod(f64 x, f64 y) { return msl_ieee754_fmod(x, y); }

// 8020786C pow
f64 msl_pow(f64 x, f64 y) { return msl_ieee754_pow(x, y); }

