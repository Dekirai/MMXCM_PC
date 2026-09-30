// Basic integer types and big-endian accessors shared by the whole port.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

using u8 = std::uint8_t;
using s8 = std::int8_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;
using f32 = float;
using f64 = double;

static_assert(sizeof(void*) == 4, "MMXCM_PC must be built as a 32-bit program: the original "
                                  "data formats store 32-bit pointers in place.");

inline u16 bswap16(u16 v) { return static_cast<u16>((v >> 8) | (v << 8)); }
inline u32 bswap32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xFF00u) | ((v << 8) & 0xFF0000u) | (v << 24);
}
inline u64 bswap64(u64 v) {
    return (static_cast<u64>(bswap32(static_cast<u32>(v))) << 32) | bswap32(static_cast<u32>(v >> 32));
}

// Value stored big-endian in memory (original GameCube data). Reads and
// writes convert transparently, so file structures can be declared with the
// original layout and used like native ones.
template <typename T>
struct be {
    static_assert(sizeof(T) == 1 || sizeof(T) == 2 || sizeof(T) == 4 || sizeof(T) == 8);
    unsigned char raw[sizeof(T)];

    static T load(const unsigned char* p) {
        T out;
        if constexpr (sizeof(T) == 1) {
            std::memcpy(&out, p, 1);
        } else if constexpr (sizeof(T) == 2) {
            u16 v;
            std::memcpy(&v, p, 2);
            v = bswap16(v);
            std::memcpy(&out, &v, 2);
        } else if constexpr (sizeof(T) == 4) {
            u32 v;
            std::memcpy(&v, p, 4);
            v = bswap32(v);
            std::memcpy(&out, &v, 4);
        } else {
            u64 v;
            std::memcpy(&v, p, 8);
            v = bswap64(v);
            std::memcpy(&out, &v, 8);
        }
        return out;
    }
    static void store(unsigned char* p, T value) {
        if constexpr (sizeof(T) == 1) {
            std::memcpy(p, &value, 1);
        } else if constexpr (sizeof(T) == 2) {
            u16 v;
            std::memcpy(&v, &value, 2);
            v = bswap16(v);
            std::memcpy(p, &v, 2);
        } else if constexpr (sizeof(T) == 4) {
            u32 v;
            std::memcpy(&v, &value, 4);
            v = bswap32(v);
            std::memcpy(p, &v, 4);
        } else {
            u64 v;
            std::memcpy(&v, &value, 8);
            v = bswap64(v);
            std::memcpy(p, &v, 8);
        }
    }

    T get() const { return load(raw); }
    void set(T value) { store(raw, value); }
    operator T() const { return get(); }
    be& operator=(T value) {
        set(value);
        return *this;
    }
    be& operator+=(T value) {
        set(static_cast<T>(get() + value));
        return *this;
    }
    be& operator-=(T value) {
        set(static_cast<T>(get() - value));
        return *this;
    }
    be& operator|=(T value) {
        set(static_cast<T>(get() | value));
        return *this;
    }
    be& operator&=(T value) {
        set(static_cast<T>(get() & value));
        return *this;
    }
    be& operator++() {
        set(static_cast<T>(get() + 1));
        return *this;
    }
    be& operator--() {
        set(static_cast<T>(get() - 1));
        return *this;
    }
};

using be_u16 = be<u16>;
using be_s16 = be<s16>;
using be_u32 = be<u32>;
using be_s32 = be<s32>;
using be_u64 = be<u64>;
using be_f32 = be<f32>;

// Big-endian pointer stored in original data. After the original in-place
// fixups the value is a real 32-bit address of this process.
template <typename T>
struct be_ptr {
    be_u32 value;
    T* get() const { return reinterpret_cast<T*>(static_cast<std::uintptr_t>(value.get())); }
    operator T*() const { return get(); }
    T* operator->() const { return get(); }
    be_ptr& operator=(T* p) {
        value = static_cast<u32>(reinterpret_cast<std::uintptr_t>(p));
        return *this;
    }
    // Relative offset -> absolute pointer fixup used by every original loader.
    void fixup(const void* base) {
        if (value.get() != 0) value = value.get() + static_cast<u32>(reinterpret_cast<std::uintptr_t>(base));
    }
};

// Unaligned big-endian reads from raw bytes.
inline u16 rd16(const void* p) { return be<u16>::load(static_cast<const unsigned char*>(p)); }
inline u32 rd32(const void* p) { return be<u32>::load(static_cast<const unsigned char*>(p)); }
inline s16 rds16(const void* p) { return be<s16>::load(static_cast<const unsigned char*>(p)); }
inline s32 rds32(const void* p) { return be<s32>::load(static_cast<const unsigned char*>(p)); }
inline f32 rdf32(const void* p) { return be<f32>::load(static_cast<const unsigned char*>(p)); }
inline void wr16(void* p, u16 v) { be<u16>::store(static_cast<unsigned char*>(p), v); }
inline void wr32(void* p, u32 v) { be<u32>::store(static_cast<unsigned char*>(p), v); }
inline void wrf32(void* p, f32 v) { be<f32>::store(static_cast<unsigned char*>(p), v); }

// Pointer <-> 32-bit integer helpers (the original code stores pointers in
// 32-bit integer fields all over the place).
template <typename T = void>
inline T* ptr(u32 v) { return reinterpret_cast<T*>(static_cast<std::uintptr_t>(v)); }
inline u32 addr(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }

#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))
