// Original main.dol data image.
//
// The port reserves the GameCube main RAM window (0x80000000-0x81800000) in
// its own 32-bit address space and loads the data sections of the user's
// main.dol at their original addresses. Tables in the original data therefore
// keep working unchanged: they hold big-endian values and absolute pointers
// that are valid addresses of this process. No executable code is used.
#pragma once

#include "common/types.h"

#include <filesystem>
#include <string>

namespace dol {

constexpr u32 kRamBase = 0x80000000u;
constexpr u32 kRamSize = 0x01800000u;

// Loads the data sections. Returns false and fills `error` on failure.
bool load(const std::filesystem::path& mainDol, std::string& error);
bool loaded();

inline bool contains(u32 address) { return address >= kRamBase && address < kRamBase + kRamSize; }

}  // namespace dol

// Typed access to original data at a GameCube address.
template <typename T>
inline T* gc(u32 address) {
    return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

// C string stored in the original data.
inline const char* gc_str(u32 address) { return gc<const char>(address); }
