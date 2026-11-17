// Raw access helpers for code that walks game memory by address: task work
// areas, save data and structures reached through 32-bit pointers. The
// port runs as a 32-bit process with the GameCube RAM window mapped at its
// original addresses, so a u32 holding a GC pointer is a native pointer.
#pragma once

#include <cmath>
#include <cstddef>
#include <cstdarg>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <type_traits>

#include "common/types.h"
#include "game/msl_math.h"

// A 32-bit value that converts to any pointer or integer type (arguments
// held in integer registers by the original code).
struct AnyPtr {
    std::uintptr_t v;
    template <typename T>
    operator T*() const {
        return reinterpret_cast<T*>(v);
    }
    template <typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
    operator T() const {
        return static_cast<T>(v);
    }
};

// Game data loaded from the disc (main.dol data sections, archive memory) is
// big-endian; everything created at run time is native. MemRef picks the
// byte order from the address, so code that reaches both through the same
// pointers (as the original did) reads and writes each correctly.
extern std::uintptr_t g_beArcBase;  // archive memory [base, base + size)
extern std::uintptr_t g_beArcSize;
extern std::uintptr_t g_beSndBase;  // sound driver heap (shared with the DSP)
extern std::uintptr_t g_beSndSize;
// Stack frames of the sound libraries (BeFrame below) keep the console's
// byte order: their structures are filled field-wise and read back word-wise.
constexpr std::uintptr_t kBeStackSize = 1u << 20;
inline unsigned char g_beStack[kBeStackSize];
inline std::uintptr_t g_beStackTop = 0;
// A few run-time buffers are filled word-wise from game data and read
// byte-wise afterwards; they keep the original byte order as well.
inline bool be_region(std::uintptr_t a) {
    return (a >= 0x802430A0u && a < 0x803E75A0u) || (a >= 0x805AB3C0u && a < 0x805ABB60u) ||
           (a >= 0x805AC680u && a < 0x805B73E0u) || (a - g_beArcBase < g_beArcSize) || (a - g_beSndBase < g_beSndSize) ||
           (a - reinterpret_cast<std::uintptr_t>(g_beStack) < kBeStackSize) ||
           (a >= 0x8057A068u && a < 0x805A6100u) ||  // sound library BSS (MusyX, slib)
           (a >= 0x805AC288u && a < 0x805AC4E8u) || (a >= 0x805AC4F4u && a < 0x805AC500u) ||
           (a - 0x80563578u < 16u) ||  // debug battle enemy layout (d_battle)
           (a - 0x8055B4C0u < 0x4000u) ||  // memory card file header: CRC over bytes and words
           (a - 0x804A2C94u < 0xC64u);     // player and item status: word copies, half-word fields
}

#ifdef MMXCM_WIDTH_CHECK
void width_note_store(std::uintptr_t a, int n);
void width_note_load(std::uintptr_t a, int n);
void width_note_forget(std::uintptr_t a, int n);
#define MMX_WIDTH_STORE(a, n) width_note_store(a, n)
#define MMX_WIDTH_LOAD(a, n) width_note_load(a, n)
#define MMX_WIDTH_FORGET(a, n) width_note_forget(a, n)
#define MMX_MR_INLINE __forceinline  // reports name the accessing function
#else
#define MMX_MR_INLINE
#define MMX_WIDTH_STORE(a, n) ((void)0)
#define MMX_WIDTH_LOAD(a, n) ((void)0)
#define MMX_WIDTH_FORGET(a, n) ((void)0)
#endif

template <typename T>
struct MemRef {
    std::uintptr_t a;
    using V = std::conditional_t<std::is_pointer_v<T>, u32, T>;
    MMX_MR_INLINE static V load(std::uintptr_t addr) {
        if constexpr (sizeof(V) == 1) {
            if (!be_region(addr)) MMX_WIDTH_LOAD(addr, 1);
            return *reinterpret_cast<const V*>(addr);
        } else if constexpr (sizeof(V) == 8 && std::is_integral_v<V>) {
            // 64-bit values (text ids) keep the original word order in any
            // memory: the game also writes them as two 32-bit halves.
            return static_cast<V>((static_cast<u64>(MemRef<u32>::load(addr)) << 32) | MemRef<u32>::load(addr + 4));
        } else {
            if (be_region(addr)) return be<V>::load(reinterpret_cast<const unsigned char*>(addr));
            MMX_WIDTH_LOAD(addr, static_cast<int>(sizeof(V)));
            return *reinterpret_cast<const V*>(addr);
        }
    }
    MMX_MR_INLINE static void store(std::uintptr_t addr, V v) {
        if constexpr (sizeof(V) == 1) {
            if (!be_region(addr)) MMX_WIDTH_STORE(addr, 1);
            *reinterpret_cast<V*>(addr) = v;
        } else if constexpr (sizeof(V) == 8 && std::is_integral_v<V>) {
            MemRef<u32>::store(addr, static_cast<u32>(static_cast<u64>(v) >> 32));
            MemRef<u32>::store(addr + 4, static_cast<u32>(v));
        } else if (be_region(addr)) {
            be<V>::store(reinterpret_cast<unsigned char*>(addr), v);
        } else {
            MMX_WIDTH_STORE(addr, static_cast<int>(sizeof(V)));
            *reinterpret_cast<V*>(addr) = v;
        }
    }
    MMX_MR_INLINE T get() const {
        if constexpr (std::is_pointer_v<T>)
            return reinterpret_cast<T>(static_cast<std::uintptr_t>(load(a)));
        else
            return load(a);
    }
    MMX_MR_INLINE operator T() const { return get(); }
    template <typename U, typename = std::enable_if_t<std::is_arithmetic_v<U> && !std::is_same_v<U, T>>>
    explicit operator U() const {
        return static_cast<U>(get());
    }
    // 32-bit words convert to pointers implicitly (GC pointers are native).
    template <typename U, typename TT = T, typename = std::enable_if_t<!std::is_pointer_v<TT>>>
    explicit(!(std::is_integral_v<TT> && sizeof(TT) == 4)) operator U*() const {
        return reinterpret_cast<U*>(static_cast<std::uintptr_t>(static_cast<std::intptr_t>(get())));
    }
    MMX_MR_INLINE MemRef& operator=(T v) {
        if constexpr (std::is_pointer_v<T>)
            store(a, static_cast<V>(reinterpret_cast<std::uintptr_t>(v)));
        else
            store(a, v);
        return *this;
    }
    MMX_MR_INLINE MemRef& operator=(const MemRef& o) { return *this = o.get(); }
    MemRef& operator=(AnyPtr p) { return *this = static_cast<T>(p.v); }
    template <typename N, typename = std::enable_if_t<std::is_same_v<N, std::nullptr_t>>>
    MemRef& operator=(N) {
        return *this = static_cast<T>(0);
    }
    template <typename N, typename = std::enable_if_t<std::is_same_v<N, std::nullptr_t>>>
    bool operator==(N) const {
        return static_cast<T>(*this) == static_cast<T>(0);
    }
    template <typename N, typename = std::enable_if_t<std::is_same_v<N, std::nullptr_t>>>
    bool operator!=(N) const {
        return static_cast<T>(*this) != static_cast<T>(0);
    }
    // A 32-bit word can take a pointer (GC pointers are native).
    template <typename U, typename TT = T, typename = std::enable_if_t<std::is_integral_v<TT> && sizeof(TT) == 4>>
    MemRef& operator=(U* p) {
        return *this = static_cast<T>(reinterpret_cast<std::uintptr_t>(p));
    }
    u8* ptr() const { return reinterpret_cast<u8*>(a); }
#ifdef MMXCM_WIDTH_CHECK
    // task/command work fields are MemRefs in width-check builds
    T* operator&() const { return reinterpret_cast<T*>(a); }
#endif
#define MMX_MEMREF_OP(op)                      template <typename U>                      MMX_MR_INLINE MemRef& operator op##=(U v) {                  return *this = static_cast<T>(get() op v);     }
    MMX_MEMREF_OP(+)
    MMX_MEMREF_OP(-)
    MMX_MEMREF_OP(*)
    MMX_MEMREF_OP(/)
    MMX_MEMREF_OP(%)
    MMX_MEMREF_OP(&)
    MMX_MEMREF_OP(|)
    MMX_MEMREF_OP(^)
    MMX_MEMREF_OP(<<)
    MMX_MEMREF_OP(>>)
#undef MMX_MEMREF_OP
    MMX_MR_INLINE MemRef& operator++() { return *this = static_cast<T>(get() + 1); }
    MMX_MR_INLINE MemRef& operator--() { return *this = static_cast<T>(get() - 1); }
    MMX_MR_INLINE T operator++(int) {
        T old = get();
        *this = static_cast<T>(old + 1);
        return old;
    }
    MMX_MR_INLINE T operator--(int) {
        T old = get();
        *this = static_cast<T>(old - 1);
        return old;
    }
};

template <typename T, typename A>
inline MemRef<T> mem(A address) {
    return MemRef<T>{(std::uintptr_t)(address)};
}

// An array in game memory (element access through MemRef).
template <typename T>
struct MemArr {
    unsigned char* p;
    MemRef<T> operator[](s32 i) const { return MemRef<T>{reinterpret_cast<std::uintptr_t>(p) + i * sizeof(T)}; }
    operator T*() const { return reinterpret_cast<T*>(p); }
    template <typename U>
    explicit operator U*() const {
        return reinterpret_cast<U*>(p);
    }
    template <typename U, typename = std::enable_if_t<std::is_integral_v<U>>>
    explicit operator U() const {
        return static_cast<U>(reinterpret_cast<std::uintptr_t>(p));
    }
};

// A stack frame of reconstructed code whose locals are reached by address
// (BYREF): laid out as on the console, in the big-endian frame arena.
struct BeFrame {
    unsigned char* base;
    std::uintptr_t prevTop;
    explicit BeFrame(u32 size) : prevTop(g_beStackTop) {
        base = g_beStack + g_beStackTop;
        g_beStackTop += (size + 15) & ~15u;
        std::memset(base, 0, size);
    }
    ~BeFrame() { g_beStackTop = prevTop; }
    BeFrame(const BeFrame&) = delete;
    BeFrame& operator=(const BeFrame&) = delete;
    unsigned char* operator+(u32 offset) const { return base + offset; }
    template <typename T>
    MemRef<T> ref(u32 offset) const {
        return MemRef<T>{reinterpret_cast<std::uintptr_t>(base + offset)};
    }
    template <typename T>
    MemArr<T> array(u32 offset) const {
        return MemArr<T>{base + offset};
    }
};

template <typename T>
inline MemRef<T> at(const u8* base, s32 offset) {
    return MemRef<T>{reinterpret_cast<std::uintptr_t>(base) + static_cast<std::uintptr_t>(offset)};
}
template <typename T, typename B, typename = std::enable_if_t<!std::is_same_v<B, const u8*> && !std::is_same_v<B, u8*>>>
inline MemRef<T> at(B base, s32 offset) {
    return MemRef<T>{(std::uintptr_t)(base) + static_cast<std::uintptr_t>(offset)};
}

// Address of a memory operand (plain lvalue or MemRef).
template <typename T>
inline u8* addr_of(T& v) {
    return reinterpret_cast<u8*>(&v);
}
template <typename T>
inline u8* addr_of(const MemRef<T>& r) {
    return r.ptr();
}

template <typename A>
inline AnyPtr P(A value) {
    return AnyPtr{(std::uintptr_t)(value)};
}
template <typename T>
inline AnyPtr P(const MemArr<T>& a) {
    return AnyPtr{reinterpret_cast<std::uintptr_t>(a.p)};
}
template <typename T>
inline AnyPtr P(const MemRef<T>& r) {
    if constexpr (std::is_pointer_v<T>)
        return AnyPtr{reinterpret_cast<std::uintptr_t>(r.get())};
    else
        return AnyPtr{static_cast<std::uintptr_t>(r.get())};
}

// Parts of a value the way IDA's HIBYTE/BYTE1/HIWORD... macros take them:
// sized by the operand (a 16-bit value's high byte is bits 8..15), bytes
// numbered in memory order (big-endian: byte 0 = top byte). Floats give
// their raw bits (IDA types some packed table words as float).
struct PartView {
    u64 bits;
    int size;
};
template <typename T>
inline PartView part_view(const T& x) {
    if constexpr (std::is_same_v<T, f32>) {
        u32 b;
        std::memcpy(&b, &x, 4);
        return {b, 4};
    } else if constexpr (std::is_same_v<T, f64>) {
        u64 b;
        std::memcpy(&b, &x, 8);
        return {b, 8};
    } else if constexpr (std::is_same_v<T, bool>) {
        return {x ? 1u : 0u, 1};
    } else if constexpr (std::is_pointer_v<T>) {
        return {static_cast<u32>(reinterpret_cast<std::uintptr_t>(x)), 4};
    } else if constexpr (std::is_enum_v<T>) {
        return part_view(static_cast<std::underlying_type_t<T>>(x));
    } else if constexpr (std::is_integral_v<T>) {
        return {static_cast<u64>(static_cast<std::make_unsigned_t<T>>(x)), static_cast<int>(sizeof(T))};
    } else if constexpr (std::is_same_v<T, AnyPtr>) {
        return {static_cast<u32>(x.v), 4};
    } else {
        return part_view(x.get());  // MemRef<T>
    }
}
template <typename T>
inline u8 hibyte(const T& x) {
    PartView p = part_view(x);
    return static_cast<u8>(p.bits >> (8 * p.size - 8));
}
template <typename T>
inline u8 byte1(const T& x) {
    PartView p = part_view(x);
    return p.size >= 2 ? static_cast<u8>(p.bits >> (8 * p.size - 16)) : 0;
}
template <typename T>
inline u8 byte2(const T& x) {
    PartView p = part_view(x);
    return p.size >= 3 ? static_cast<u8>(p.bits >> (8 * p.size - 24)) : 0;
}
template <typename T>
inline u8 lobyte(const T& x) {
    return static_cast<u8>(part_view(x).bits);
}
template <typename T>
inline u16 hiword(const T& x) {
    PartView p = part_view(x);
    return static_cast<u16>(p.size >= 2 ? p.bits >> (8 * p.size - 16) : p.bits);
}
template <typename T>
inline u16 loword(const T& x) {
    return static_cast<u16>(part_view(x).bits);
}
// ++/-- on a big-endian piece of a word (a narrower field the original code
// laid over a wider one): updates the word, returns the new piece.
template <typename P, typename W>
inline P be_part_add(W&& word, int shift, int delta) {
    using U = std::make_unsigned_t<P>;
    const u32 w = static_cast<u32>(word);
    const u32 mask = static_cast<u32>(static_cast<U>(~U{0})) << shift;
    const U piece = static_cast<U>(static_cast<U>(w >> shift) + delta);
    word = (w & ~mask) | (static_cast<u32>(piece) << shift);
    return static_cast<P>(piece);
}
template <typename T>
inline s16 shiword(const T& x) {
    return static_cast<s16>(hiword(x));
}
template <typename T>
inline s8 shibyte(const T& x) {
    return static_cast<s8>(hibyte(x));
}
template <typename T>
inline s8 sbyte1(const T& x) {
    return static_cast<s8>(byte1(x));
}
template <typename T>
inline s8 sbyte2(const T& x) {
    return static_cast<s8>(byte2(x));
}
// Replace one part of a value (IDA LOWORD(x) = v and friends): the result
// has the operand's value type, parts are placed by the operand's size.
template <typename T>
inline auto part_make(u64 bits) {
    if constexpr (std::is_same_v<T, f32>) {
        u32 b = static_cast<u32>(bits);
        f32 f;
        std::memcpy(&f, &b, 4);
        return f;
    } else if constexpr (std::is_same_v<T, f64>) {
        f64 f;
        std::memcpy(&f, &bits, 8);
        return f;
    } else if constexpr (std::is_pointer_v<T>) {
        return reinterpret_cast<T>(static_cast<std::uintptr_t>(bits));
    } else if constexpr (std::is_integral_v<T> || std::is_enum_v<T>) {
        return static_cast<T>(bits);
    } else if constexpr (std::is_same_v<T, AnyPtr>) {
        return static_cast<u32>(bits);
    } else {
        return part_make<typename T::V>(bits);  // MemRef<T>
    }
}
template <typename T, typename V>
inline auto set_part(const T& w, V v, int shiftFromTop, u64 mask) {
    PartView p = part_view(w);
    const int shift = 8 * p.size - shiftFromTop;
    if (shift < 0) return part_make<T>(p.bits);
    const u64 m = mask << shift;
    return part_make<T>((p.bits & ~m) | ((part_view(v).bits & mask) << shift));
}
template <typename T, typename V>
inline auto set_hibyte(const T& w, V v) { return set_part(w, v, 8, 0xFF); }
template <typename T, typename V>
inline auto set_byte1(const T& w, V v) { return set_part(w, v, 16, 0xFF); }
template <typename T, typename V>
inline auto set_byte2(const T& w, V v) { return set_part(w, v, 24, 0xFF); }
template <typename T, typename V>
inline auto set_lobyte(const T& w, V v) {
    return part_make<T>((part_view(w).bits & ~u64{0xFF}) | (part_view(v).bits & 0xFF));
}
template <typename T, typename V>
inline auto set_hiword(const T& w, V v) {
    if (part_view(w).size < 4) return part_make<T>(part_view(v).bits & 0xFFFF);
    return set_part(w, v, 16, 0xFFFF);
}
template <typename T, typename V>
inline auto set_loword(const T& w, V v) {
    return part_make<T>((part_view(w).bits & ~u64{0xFFFF}) | (part_view(v).bits & 0xFFFF));
}
inline u32 rol32(u32 v, s32 n) { return (v << (n & 31)) | (v >> ((32 - n) & 31)); }

// Big-endian readers by GC address.
inline u32 rd32(u32 address) { return rd32(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address))); }
inline s32 rds32(u32 address) { return rds32(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address))); }
inline u16 rd16(u32 address) { return rd16(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address))); }
inline s16 rds16(u32 address) { return rds16(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address))); }
inline f32 rdf32(u32 address) { return rdf32(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address))); }
inline u8 rd8(const void* p) { return *static_cast<const u8*>(p); }
inline u8 rd8(u32 address) { return *reinterpret_cast<const u8*>(static_cast<std::uintptr_t>(address)); }
inline s8 rds8(const void* p) { return *static_cast<const s8*>(p); }
inline s8 rds8(u32 address) { return *reinterpret_cast<const s8*>(static_cast<std::uintptr_t>(address)); }
inline void wr32(u32 address, u32 v) { wr32(reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)), v); }
inline void wr16(u32 address, u16 v) { wr16(reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)), v); }
inline void wrf32(u32 address, f32 v) { wrf32(reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)), v); }
inline s32 abs32(s32 v) { return v < 0 ? -v : v; }
// PowerPC reciprocal square root estimate (Gekko's table, game/msl_math.h).
inline f64 __frsqrte(f64 x) { return ppc_frsqrte(x); }
// Bit-level views IDA uses on words, 64-bit values and floats.
inline u32 bits_of(f32 f) {
    u32 v;
    std::memcpy(&v, &f, 4);
    return v;
}
inline s32 shidword(u64 v) { return static_cast<s32>(v >> 32); }
inline s32 shidword(s64 v) { return static_cast<s32>(static_cast<u64>(v) >> 32); }
inline u32 lodword(u64 v) { return static_cast<u32>(v); }
inline u32 lodword(f32 f) { return bits_of(f); }
inline u32 lodword(u32 v) { return v; }
inline u32 lodword(s32 v) { return static_cast<u32>(v); }
inline u32 hidword(u64 v) { return static_cast<u32>(v >> 32); }
inline u32 hidword(s64 v) { return static_cast<u32>(static_cast<u64>(v) >> 32); }
template <typename T>
inline u32 lodword(const MemRef<T>& r) { return lodword(static_cast<T>(r)); }
template <typename T>
inline u32 hidword(const MemRef<T>& r) { return hidword(static_cast<T>(r)); }
// carry out of an unsigned 32-bit addition (Hex-Rays __CFADD__)
template <typename A, typename B>
inline bool __CFADD__(A a, B b) { return static_cast<u32>(a) + static_cast<u32>(b) < static_cast<u32>(a); }
// count leading zeros (cntlzw)
inline u32 _cntlzw(u32 v) {
    u32 n = 0;
    while (n < 32 && !(v & (0x80000000u >> n))) ++n;
    return n;
}
// 64-bit register pairs (Hex-Rays HIDWORD(v) = x / LODWORD(v) = x).
template <typename T>
inline T set_hidword(T v, u32 hi) {
    return static_cast<T>((static_cast<u64>(v) & 0xFFFFFFFFull) | (static_cast<u64>(hi) << 32));
}
template <typename T>
inline T set_lodword(T v, u32 lo) {
    return static_cast<T>((static_cast<u64>(v) & 0xFFFFFFFF00000000ull) | lo);
}
template <typename T>
inline T set_hidword(const MemRef<T>& r, u32 hi) {
    return set_hidword(static_cast<T>(r), hi);
}
template <typename T>
inline T set_lodword(const MemRef<T>& r, u32 lo) {
    return set_lodword(static_cast<T>(r), lo);
}
// memset as called by the original code (returns the destination).
inline u32 gc_memset(u32 dst, s32 value, u32 size) {
    std::memset(reinterpret_cast<void*>(static_cast<std::uintptr_t>(dst)), value, size);
    return dst;
}
template <typename T>
inline u32 gc_memset(T* dst, s32 value, u32 size) {
    return gc_memset(static_cast<u32>(reinterpret_cast<std::uintptr_t>(dst)), value, size);
}

// Function pointers: game data holds original GameCube code addresses, ported
// code stores native ones. gc_function() maps the former (func_table.cpp).
void* gc_function(u32 address);
void log_missing_function(u32 address);
// A function whose result the decompiler typed as a float returns it on the
// x87 stack (the PowerPC original only left a value in f1). Called through a
// pointer typed with another result, nobody pops it, and after eight such
// calls every x87 load gives NaN. Calls through untyped pointers drop it.
void x87_drop_results();
inline void* resolve_fn(u32 value) {
    if (value >= 0x80003100u && value < 0x802430A0u) {
        void* fn = gc_function(value);
        if (!fn) log_missing_function(value);
        return fn;
    }
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}
// A function argument that is either an original code address or a
// ported function (task callbacks and the like).
struct CodeAddr {
    u32 v;
    CodeAddr(u32 a) : v(a) {}
    CodeAddr(s32 a) : v(static_cast<u32>(a)) {}
    CodeAddr(AnyPtr p) : v(static_cast<u32>(p.v)) {}
    CodeAddr(const void* p) : v(static_cast<u32>(reinterpret_cast<std::uintptr_t>(p))) {}
    template <typename R, typename... A>
    CodeAddr(R (*f)(A...)) : v(static_cast<u32>(reinterpret_cast<std::uintptr_t>(f))) {}
    template <typename T>
    CodeAddr(const MemRef<T>& r) : v(static_cast<u32>(P(r).v)) {}
};

// Arguments passed on to untyped callees (function pointers, printf-style
// varargs): memory proxies are passed as the value they refer to.
template <typename T>
inline T va_value(T v) {
    return v;
}
template <typename T>
inline T va_value(const MemRef<T>& r) {
    return static_cast<T>(r);
}

template <typename R = s32, typename... A>
inline R call_fn(u32 fn, A... args) {
    void* p = resolve_fn(fn);
    if (!p) return R();
    if constexpr (std::is_floating_point_v<R>) {
        return reinterpret_cast<R (*)(decltype(va_value(args))...)>(p)(va_value(args)...);
    } else if constexpr (std::is_void_v<R>) {
        reinterpret_cast<R (*)(decltype(va_value(args))...)>(p)(va_value(args)...);
        x87_drop_results();
    } else {
        const R r = reinterpret_cast<R (*)(decltype(va_value(args))...)>(p)(va_value(args)...);
        x87_drop_results();
        return r;
    }
}
template <typename R = s32, typename F, typename... A, typename = std::enable_if_t<std::is_pointer_v<F>>>
inline R call_fn(F fn, A... args) {
    return call_fn<R>(static_cast<u32>(reinterpret_cast<std::uintptr_t>(fn)), args...);
}

// sprintf with memory proxies among the arguments
inline int gc_sprintf(char* buf, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    const int n = std::vsprintf(buf, fmt, ap);
    va_end(ap);
    return n;
}
template <typename A0, typename... A>
inline int sprintf(char* buf, const char* fmt, A0 a0, A... args) {
    return gc_sprintf(buf, fmt, va_value(a0), va_value(args)...);
}

// MSL runtime helpers called by the C libraries
inline u32 gc_memmove(u32 dst, u32 src, s32 n) {  // memmove (bytes as they are)
    std::memmove(reinterpret_cast<void*>(static_cast<std::uintptr_t>(dst)),
                 reinterpret_cast<const void*>(static_cast<std::uintptr_t>(src)), static_cast<size_t>(n));
    return dst;
}
inline u64 _cvt_dbl_usll(f64 v) { return v <= 0.0 ? 0 : static_cast<u64>(v); }

// A float with the given bits: integer words the original stores into
// float-typed arrays (Hex-Rays shows 0xFFFFFFFF there as NAN).
inline f32 bits_f32(u32 bits) {
    f32 f;
    std::memcpy(&f, &bits, sizeof(f));
    return f;
}

// MSL rand/srand of the original: the game's random sequence (its state is
// the .sdata word 0x805ABAC8) is the console's, not the host C library's.
inline void game_srand(u32 seed) { mem<u32>(0x805ABAC8u) = seed; }
inline s32 game_rand() {
    const u32 x = mem<u32>(0x805ABAC8u) * 1103515245u + 12345u;
    mem<u32>(0x805ABAC8u) = x;
    return static_cast<s32>((x >> 16) & 0x7FFF);
}
