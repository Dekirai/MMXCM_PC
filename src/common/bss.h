// Original global variables live at their original addresses inside the
// reserved GameCube RAM window (see dol.h). Names in the port are references
// to those addresses, so every global has exactly one home and structures
// keep the original layout (save data, tables indexed by offset). Values in
// these BSS ranges are native-endian; only the main.dol data sections are
// big-endian.
#pragma once

#include "common/types.h"

#include <type_traits>

template <typename T>
using bss_ref = T&;

#define MMX_BSS(type, name, address) \
    inline bss_ref<type> name = *reinterpret_cast<std::add_pointer_t<type>>(static_cast<std::uintptr_t>(address))

// Untyped access to an original global by address.
template <typename T>
inline T& G(u32 address) {
    return *reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}
