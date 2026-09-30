// Raw access helpers for code that walks game memory by address: task work
// areas, save data and structures reached through 32-bit pointers. The
// port runs as a 32-bit process with the GameCube RAM window mapped at its
// original addresses, so a u32 holding a GC pointer is a native pointer.
#pragma once

#include <cstdint>
#include <type_traits>

#include "common/types.h"

template <typename T, typename A>
inline T& mem(A address) {
    return *reinterpret_cast<T*>((std::uintptr_t)(address));
}

template <typename T>
inline T& at(u8* base, s32 offset) {
    return *reinterpret_cast<T*>(base + offset);
}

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
template <typename A>
inline AnyPtr P(A value) {
    return AnyPtr{(std::uintptr_t)(value)};
}

// Byte/half-word extraction in big-endian numbering (byte 0 = top byte).
inline u8 hibyte(u32 v) { return static_cast<u8>(v >> 24); }
inline u8 byte1(u32 v) { return static_cast<u8>(v >> 16); }
inline u8 byte2(u32 v) { return static_cast<u8>(v >> 8); }
inline u8 lobyte(u32 v) { return static_cast<u8>(v); }
inline u16 hiword(u32 v) { return static_cast<u16>(v >> 16); }
inline u16 loword(u32 v) { return static_cast<u16>(v); }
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
