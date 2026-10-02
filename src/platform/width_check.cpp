// Debug aid (build with MMXCM_WIDTH_CHECK): reports reads of native game
// memory through mem<T>/at<T> that overlap an earlier store of another size
// or position. On the console such reads see big-endian parts of the stored
// value; in native memory they see other bytes, so each report is a place
// to check. Stores and loads outside mem<T> (typed references, memcpy) are
// not seen, so a report can also be stale; the call site decides.
#include "game/memory.h"

#ifdef MMXCM_WIDTH_CHECK

#include "common/log.h"

#include <intrin.h>
#include <unordered_map>
#include <unordered_set>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void log_code_address(const char* what, void* pc);

namespace {
struct Store {
    std::uintptr_t start;
    int size;
    void* pc;
};
std::unordered_map<std::uintptr_t, Store> g_stores;
std::unordered_set<void*> g_reported;

bool on_stack(std::uintptr_t a) {
    ULONG_PTR lo = 0, hi = 0;
    GetCurrentThreadStackLimits(&lo, &hi);
    return a >= lo && a < hi;
}
}  // namespace

__declspec(noinline) void width_note_store(std::uintptr_t a, int n) {
    if (on_stack(a)) return;
    void* pc = _ReturnAddress();
    for (int i = 0; i < n; ++i) g_stores[a + i] = {a, n, pc};
}

// A task slot or buffer gets a new owner: its old stores no longer count.
void width_note_forget(std::uintptr_t a, int n) {
    for (int i = 0; i < n; ++i) g_stores.erase(a + i);
}

__declspec(noinline) void width_note_load(std::uintptr_t a, int n) {
    if (on_stack(a)) return;
    for (int i = 0; i < n; ++i) {
        auto it = g_stores.find(a + i);
        if (it == g_stores.end()) continue;
        if (it->second.start == a && it->second.size == n) continue;
        void* pc = _ReturnAddress();
        if (!g_reported.insert(pc).second) return;
        char what[160];
        std::snprintf(what, sizeof(what), "width check: %d-byte read at %08X over a %d-byte store at %08X", n,
                      static_cast<unsigned>(a), it->second.size, static_cast<unsigned>(it->second.start));
        log_code_address(what, pc);
        log_code_address("  stored", it->second.pc);
        return;
    }
}

#endif
