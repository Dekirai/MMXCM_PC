#include "common/dol.h"

#include "common/log.h"

#include <fstream>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace dol {
namespace {
bool g_loaded = false;
u8* g_ram = nullptr;

bool reserve_ram(std::string& error) {
    if (g_ram) return true;
#ifdef _WIN32
    void* p = VirtualAlloc(reinterpret_cast<void*>(static_cast<std::uintptr_t>(kRamBase)), kRamSize,
                           MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (p != reinterpret_cast<void*>(static_cast<std::uintptr_t>(kRamBase))) {
        error = "could not reserve the original data window at 0x80000000 (is the executable "
                "large-address-aware?)";
        if (p) VirtualFree(p, 0, MEM_RELEASE);
        return false;
    }
    g_ram = static_cast<u8*>(p);
    return true;
#else
    error = "only Windows is supported for now";
    return false;
#endif
}
}  // namespace

bool load(const std::filesystem::path& mainDol, std::string& error) {
    std::ifstream in(mainDol, std::ios::binary);
    if (!in) {
        error = "cannot open " + mainDol.string();
        return false;
    }
    std::vector<u8> file((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if (file.size() < 0x100) {
        error = "main.dol is too small";
        return false;
    }
    if (!reserve_ram(error)) return false;

    // Only data sections (7..17) are copied. Text sections stay zero: the
    // port never executes or reads original code.
    for (int i = 7; i < 18; ++i) {
        u32 offset = rd32(&file[i * 4]);
        u32 address = rd32(&file[0x48 + i * 4]);
        u32 size = rd32(&file[0x90 + i * 4]);
        if (size == 0) continue;
        if (offset + size > file.size() || !contains(address) || !contains(address + size - 1)) {
            error = "main.dol has an invalid data section";
            return false;
        }
        std::memcpy(g_ram + (address - kRamBase), &file[offset], size);
    }
    log_info("main.dol data loaded (%zu bytes)", file.size());
    g_loaded = true;
    return true;
}

bool loaded() { return g_loaded; }

}  // namespace dol
