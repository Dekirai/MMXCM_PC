// Unhandled exception reporter: writes the exception and a symbolized stack
// trace to the log so crashes in reconstructed code can be located, and for a
// crash or hang a minidump with a copy of the log beside it.
#include "platform/crash.h"

#include "common/log.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>
#include <processsnapshot.h>

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <exception>
#include <stdexcept>

#pragma comment(lib, "dbghelp.lib")

namespace {
void log_stack(HANDLE thread, CONTEXT ctx, PREAD_PROCESS_MEMORY_ROUTINE64 read = nullptr);
bool g_noSymbols = false;  // MMXCM_NO_CRASH_HANDLER: leave DbgHelp to the sanitizer

// The last crash or hang, next to mmxcm.log: a minidump (mmxcm_crash.dmp: every thread's stack
// and registers and the memory they point to, for failures outside the game's own code, such as
// drivers or other threads) and a copy of the log up to it (mmxcm_crash.log). The two are replaced
// together, so they always belong to the same failure; mmxcm.log itself is kept for one start only
// (mmxcm.previous.log, common/log.cpp). The paths are made at the start (the working directory then).
wchar_t g_dumpPath[MAX_PATH + 32] = L"mmxcm_crash.dmp";
wchar_t g_logPath[MAX_PATH + 32] = L"mmxcm.log";
wchar_t g_crashLogPath[MAX_PATH + 32] = L"mmxcm_crash.log";
DWORD g_mainThreadId = 0;

// The exception codes of the dumps of failures without an exception (application codes).
constexpr DWORD kDumpHang = 0xE04D0001;              // the main thread presents no frames (watchdog)
constexpr DWORD kDumpTerminate = 0xE04D0002;         // an uncaught C++ exception on the main thread
constexpr DWORD kDumpAbort = 0xE04D0003;             // abort(), also an uncaught C++ exception elsewhere
constexpr DWORD kDumpInvalidParameter = 0xE04D0004;  // an invalid parameter of a C runtime function

void make_paths() {
    wchar_t dir[MAX_PATH];
    const DWORD n = GetCurrentDirectoryW(MAX_PATH, dir);
    if (!n || n >= MAX_PATH) return;  // (the names alone: the working directory at the failure)
    const wchar_t* sep = dir[n - 1] == L'\\' || dir[n - 1] == L'/' ? L"" : L"\\";
    std::swprintf(g_dumpPath, MAX_PATH + 32, L"%ls%lsmmxcm_crash.dmp", dir, sep);
    std::swprintf(g_logPath, MAX_PATH + 32, L"%ls%lsmmxcm.log", dir, sep);
    std::swprintf(g_crashLogPath, MAX_PATH + 32, L"%ls%lsmmxcm_crash.log", dir, sep);
}

// mmxcm.log as far as it is written, to mmxcm_crash.log (the log stays open for writing).
void copy_log() {
    const HANDLE in = CreateFileW(g_logPath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                  nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (in == INVALID_HANDLE_VALUE) return;
    const HANDLE out =
        CreateFileW(g_crashLogPath, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (out != INVALID_HANDLE_VALUE) {
        static char buf[16384];
        DWORD got = 0, put = 0;
        while (ReadFile(in, buf, sizeof(buf), &got, nullptr) && got && WriteFile(out, buf, got, &put, nullptr)) {
        }
        CloseHandle(out);
    }
    CloseHandle(in);
}

// The minidump file of a process or of its snapshot; false with the reason in error.
bool write_dump_file(HANDLE process, DWORD thread, EXCEPTION_POINTERS* ep, MINIDUMP_CALLBACK_INFORMATION* callback,
                     DWORD& error) {
    const HANDLE file =
        CreateFileW(g_dumpPath, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        error = GetLastError();
        return false;
    }
    MINIDUMP_EXCEPTION_INFORMATION info{thread, ep, FALSE};
    const auto type = static_cast<MINIDUMP_TYPE>(MiniDumpWithIndirectlyReferencedMemory | MiniDumpWithThreadInfo);
    const bool ok = MiniDumpWriteDump(process, GetCurrentProcessId(), file, type, ep ? &info : nullptr, nullptr, callback);
    if (!ok) error = GetLastError();
    CloseHandle(file);
    return ok;
}

// The result of a minidump in the log, and the log copy; what: "crash" or "hang" for the log.
void end_minidump(const char* what, bool ok, DWORD error) {
    if (ok) log_error("%s: minidump written to mmxcm_crash.dmp, the log up to here to mmxcm_crash.log", what);
    else log_error("%s: no minidump (error %lu), the log up to here in mmxcm_crash.log", what, error);
    std::fflush(nullptr);
    copy_log();
}

// The minidump and the log copy of a crash. thread and ep: the failing thread and its exception (or
// the place of a failure without one, write_minidump_here).
void write_minidump(const char* what, DWORD thread, EXCEPTION_POINTERS* ep) {
    DWORD error = 0;
    const bool ok = write_dump_file(GetCurrentProcess(), thread, ep, nullptr, error);
    end_minidump(what, ok, error);
}

// The minidump and the log copy of a hang, from a snapshot of the process. In a running process
// MiniDumpWriteDump suspends every other thread and then uses the heap and the loader: when one of
// them holds such a lock, both wait for ever and the game is frozen for good. Without a snapshot
// there is no minidump then (the stack is in the log).
void write_hang_minidump(DWORD thread) {
    HPSS snapshot = nullptr;
    const auto flags =
        static_cast<PSS_CAPTURE_FLAGS>(PSS_CAPTURE_VA_CLONE | PSS_CAPTURE_THREADS | PSS_CAPTURE_THREAD_CONTEXT);
    DWORD error = PssCaptureSnapshot(GetCurrentProcess(), flags, CONTEXT_ALL, &snapshot);
    bool ok = false;
    if (error == ERROR_SUCCESS) {
        // the thread's registers in the snapshot, as the place of the hang
        CONTEXT ctx{};
        EXCEPTION_RECORD rec{};
        EXCEPTION_POINTERS ep{&rec, &ctx};
        bool found = false;
        HPSSWALK walk = nullptr;
        if (PssWalkMarkerCreate(nullptr, &walk) == ERROR_SUCCESS) {
            PSS_THREAD_ENTRY entry{};
            while (!found && PssWalkSnapshot(snapshot, PSS_WALK_THREADS, walk, &entry, sizeof(entry)) == ERROR_SUCCESS) {
                if (entry.ThreadId != thread || !entry.ContextRecord) continue;
                ctx = *entry.ContextRecord;
                found = true;
            }
            PssWalkMarkerFree(walk);
        }
        rec.ExceptionCode = kDumpHang;
        rec.ExceptionAddress = reinterpret_cast<void*>(static_cast<uintptr_t>(ctx.Eip));
        MINIDUMP_CALLBACK_INFORMATION callback{};
        callback.CallbackRoutine = [](PVOID, PMINIDUMP_CALLBACK_INPUT in, PMINIDUMP_CALLBACK_OUTPUT out) -> BOOL {
            if (in->CallbackType == IsProcessSnapshotCallback) out->Status = S_FALSE;  // (yes, it is one)
            return TRUE;
        };
        ok = write_dump_file(reinterpret_cast<HANDLE>(snapshot), thread, found ? &ep : nullptr, &callback, error);
        // The copy of the memory is a process without threads. It is ended here: it would stay with all its
        // memory for as long as another program (a virus scanner, a hardware monitor) has it open.
        PSS_VA_CLONE_INFORMATION clone{};
        if (PssQuerySnapshot(snapshot, PSS_QUERY_VA_CLONE_INFORMATION, &clone, sizeof(clone)) == ERROR_SUCCESS)
            TerminateProcess(clone.VaCloneHandle, 0);
        PssFreeSnapshot(GetCurrentProcess(), snapshot);
    }
    end_minidump("hang", ok, error);
}

// A failure without an exception (terminate, abort, an invalid parameter): the dump shows the
// calling thread at this place, under one of the kDump codes.
void write_minidump_here(DWORD code) {
    CONTEXT ctx{};
    RtlCaptureContext(&ctx);
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = code;
    rec.ExceptionAddress = reinterpret_cast<void*>(static_cast<uintptr_t>(ctx.Eip));
    EXCEPTION_POINTERS ep{&rec, &ctx};
    write_minidump("crash", GetCurrentThreadId(), &ep);
}

LONG WINAPI on_crash(EXCEPTION_POINTERS* ep) {
    const EXCEPTION_RECORD* er = ep->ExceptionRecord;
    log_error("crash: exception 0x%08lX at %p", er->ExceptionCode, er->ExceptionAddress);
    if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2)
        log_error("crash: %s address 0x%08llX",
                  er->ExceptionInformation[0] == 8   ? "code run at"
                  : er->ExceptionInformation[0] != 0 ? "write to"
                                                     : "read from",
                  static_cast<unsigned long long>(er->ExceptionInformation[1]));
    log_stack(GetCurrentThread(), *ep->ContextRecord);
    std::fflush(nullptr);
    write_minidump("crash", GetCurrentThreadId(), ep);
    return EXCEPTION_EXECUTE_HANDLER;
}

void init_symbols(HANDLE process) {
    static bool symInit = false;
    if (!symInit) {
        SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
        SymInitialize(process, nullptr, TRUE);
        symInit = true;
    }
}

// read: where the stack is read from (nullptr: the process's memory).
void log_stack(HANDLE thread, CONTEXT ctx, PREAD_PROCESS_MEMORY_ROUTINE64 read) {
    HANDLE process = GetCurrentProcess();
    init_symbols(process);
    STACKFRAME64 frame{};
    frame.AddrPC.Offset = ctx.Eip;
    frame.AddrPC.Mode = AddrModeFlat;
    frame.AddrFrame.Offset = ctx.Ebp;
    frame.AddrFrame.Mode = AddrModeFlat;
    frame.AddrStack.Offset = ctx.Esp;
    frame.AddrStack.Mode = AddrModeFlat;
    for (int i = 0; i < 32; ++i) {
        if (!StackWalk64(IMAGE_FILE_MACHINE_I386, process, thread, &frame, &ctx, read, SymFunctionTableAccess64,
                         SymGetModuleBase64, nullptr))
            break;
        alignas(SYMBOL_INFO) char buf[sizeof(SYMBOL_INFO) + 256];
        auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
        sym->SizeOfStruct = sizeof(SYMBOL_INFO);
        sym->MaxNameLen = 255;
        DWORD64 disp = 0;
        IMAGEHLP_LINE64 line{};
        line.SizeOfStruct = sizeof(line);
        DWORD ldisp = 0;
        const char* name = SymFromAddr(process, frame.AddrPC.Offset, &disp, sym) ? sym->Name : "?";
        if (SymGetLineFromAddr64(process, frame.AddrPC.Offset, &ldisp, &line))
            log_error("  #%02d %s (%s:%lu)", i, name, line.FileName, line.LineNumber);
        else
            log_error("  #%02d %s +0x%llX", i, name, static_cast<unsigned long long>(disp));
    }
}

// Hang watchdog: when the main thread stops presenting frames for a few
// seconds, its current stack is written to the log and a minidump is written
// (once per hang). It only counts while switched on (crash_watch_frames), i.e.
// while the game runs.
HANDLE g_mainThread = nullptr;
volatile LONG g_frameTick = 0;
volatile LONG g_watching = 0;

// The main thread's registers and stack, copied while it is suspended. Nothing else may happen in that
// time: the thread may hold the lock of the log, the heap or the loader, and whoever waits for one of
// them while it is suspended waits for ever, with the game frozen for good (system calls only here).
alignas(16) unsigned char g_stackCopy[256 * 1024];
DWORD g_stackCopyAt = 0;
DWORD g_stackCopySize = 0;

bool copy_main_stack(CONTEXT& ctx) {
    g_stackCopySize = 0;
    if (SuspendThread(g_mainThread) == static_cast<DWORD>(-1)) return false;
    ctx.ContextFlags = CONTEXT_FULL;
    const bool ok = GetThreadContext(g_mainThread, &ctx) != 0;
    MEMORY_BASIC_INFORMATION region{};
    if (ok && VirtualQuery(reinterpret_cast<const void*>(static_cast<uintptr_t>(ctx.Esp)), &region, sizeof(region))) {
        // from the stack pointer to the stack's upper end, which is the region's
        const uintptr_t end = reinterpret_cast<uintptr_t>(region.BaseAddress) + region.RegionSize;
        SIZE_T size = end - ctx.Esp;
        if (size > sizeof(g_stackCopy)) size = sizeof(g_stackCopy);
        SIZE_T got = 0;
        if (ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(static_cast<uintptr_t>(ctx.Esp)),
                              g_stackCopy, size, &got)) {
            g_stackCopyAt = ctx.Esp;
            g_stackCopySize = static_cast<DWORD>(got);
        }
    }
    ResumeThread(g_mainThread);
    return ok;
}

// For log_stack: the copied stack, everything else (code, unwind data) from the process.
BOOL CALLBACK read_stack_copy(HANDLE process, DWORD64 at, PVOID out, DWORD size, LPDWORD got) {
    // (32 bits: DbgHelp extends the sign of an address, and asks for nonsense near the top, too)
    const DWORD offset = static_cast<DWORD>(at) - g_stackCopyAt;
    if (offset < g_stackCopySize && size <= g_stackCopySize - offset) {
        std::memcpy(out, g_stackCopy + offset, size);
        *got = size;
        return TRUE;
    }
    SIZE_T n = 0;
    const BOOL ok = ReadProcessMemory(process, reinterpret_cast<const void*>(static_cast<uintptr_t>(at)), out, size, &n);
    *got = static_cast<DWORD>(n);
    return ok;
}

DWORD WINAPI watchdog(LPVOID) {
    LONG last = -1;
    int still = 0;
    bool reported = false;
    for (;;) {
        Sleep(1000);
        const LONG now = g_frameTick;
        if (now != last || !g_watching) {
            last = now;
            still = 0;
            reported = false;
            continue;
        }
        if (++still < 5 || reported) continue;
        reported = true;
        CONTEXT ctx{};
        if (copy_main_stack(ctx)) {
            log_error("hang: no frame for %d s, main thread stack:", still);
            log_stack(g_mainThread, ctx, read_stack_copy);
            std::fflush(nullptr);
            write_hang_minidump(g_mainThreadId);  // (a player ends a frozen game, too)
        }
    }
}

// Length of an x86 `div`/`idiv` instruction (opcode F6/F7 with ModRM), or 0.
int div_length(const unsigned char* p, bool* is32, bool* isSigned) {
    int n = 0;
    bool opsize = false;
    while (p[n] == 0x66 || p[n] == 0x2E || p[n] == 0x3E || p[n] == 0x26 || p[n] == 0x36 || p[n] == 0x64 ||
           p[n] == 0x65) {
        opsize |= p[n] == 0x66;
        ++n;
    }
    if (p[n] != 0xF7 && p[n] != 0xF6) return 0;
    const bool wide = p[n] == 0xF7;
    const unsigned char modrm = p[n + 1];
    const int reg = (modrm >> 3) & 7;
    if (reg != 6 && reg != 7) return 0;
    const int mod = modrm >> 6, rm = modrm & 7;
    int len = n + 2;
    if (mod != 3 && rm == 4) {
        const unsigned char sib = p[len++];
        if (mod == 0 && (sib & 7) == 5) len += 4;
    }
    if (mod == 1)
        len += 1;
    else if (mod == 2)
        len += 4;
    else if (mod == 0 && rm == 5)
        len += 4;
    *is32 = wide && !opsize;
    *isSigned = reg == 7;
    return len;
}

// The GameCube's divw/divwu do not trap on a zero divisor (or INT_MIN / -1);
// the game relies on that. Continue with the PowerPC results: quotient 0
// (-1 for a negative signed dividend) and the dividend as remainder.
LONG WINAPI on_divide(EXCEPTION_POINTERS* ep) {
    const DWORD code = ep->ExceptionRecord->ExceptionCode;
    if (code != EXCEPTION_INT_DIVIDE_BY_ZERO && code != EXCEPTION_INT_OVERFLOW) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* c = ep->ContextRecord;
    bool is32 = false, isSigned = false;
    const int len = div_length(reinterpret_cast<const unsigned char*>(static_cast<uintptr_t>(c->Eip)), &is32, &isSigned);
    if (!len || !is32) return EXCEPTION_CONTINUE_SEARCH;
    const DWORD dividend = c->Eax;
    c->Eax = (isSigned && static_cast<LONG>(dividend) < 0) ? 0xFFFFFFFFu : 0;
    c->Edx = dividend;
    c->Eip += len;
    static bool logged = false;
    if (!logged) {
        logged = true;
        log_warn("integer division by zero at %p continued with PowerPC semantics",
                 ep->ExceptionRecord->ExceptionAddress);
        if (!g_noSymbols) log_stack(GetCurrentThread(), *ep->ContextRecord);
    }
    return EXCEPTION_CONTINUE_EXECUTION;
}
}  // namespace

// Logs a message with the function and source line of a code address.
void log_code_address(const char* what, void* pc) {
    HANDLE process = GetCurrentProcess();
    init_symbols(process);
    char buf[sizeof(SYMBOL_INFO) + 256] = {};
    auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    DWORD64 disp = 0;
    IMAGEHLP_LINE64 line{};
    line.SizeOfStruct = sizeof(line);
    DWORD ldisp = 0;
    const DWORD64 a = reinterpret_cast<DWORD64>(pc);
    const char* name = SymFromAddr(process, a, &disp, sym) ? sym->Name : "?";
    if (SymGetLineFromAddr64(process, a, &ldisp, &line))
        log_warn("%s in %s (%s:%lu)", what, name, line.FileName, line.LineNumber);
    else
        log_warn("%s in %s", what, name);
}

int capture_return_addresses(void** frames, int max) {
    return RtlCaptureStackBackTrace(0, static_cast<DWORD>(max), frames, nullptr);
}

bool describe_code_address(void* pc, char* out, unsigned size) {
    if (!size) return false;
    out[0] = '\0';
    if (g_noSymbols || !pc) return false;
    HANDLE process = GetCurrentProcess();
    init_symbols(process);
    char buf[sizeof(SYMBOL_INFO) + 256] = {};
    auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    DWORD64 disp = 0;
    IMAGEHLP_LINE64 line{};
    line.SizeOfStruct = sizeof(line);
    DWORD ldisp = 0;
    // a return address: the call is the instruction before it
    const DWORD64 a = reinterpret_cast<DWORD64>(pc) - 1;
    if (!SymFromAddr(process, a, &disp, sym)) return false;
    if (SymGetLineFromAddr64(process, a, &ldisp, &line)) {
        const char* file = line.FileName;
        for (const char* c = line.FileName; *c; ++c)
            if (*c == '\\' || *c == '/') file = c + 1;
        std::snprintf(out, size, "%s (%s:%lu)", sym->Name, file, line.LineNumber);
    } else {
        std::snprintf(out, size, "%s+0x%llX", sym->Name, static_cast<unsigned long long>(disp + 1));
    }
    return true;
}

namespace {
// Failures that end in __fastfail (0xC0000409) and bypass the exception
// filter: an uncaught C++ exception (std::terminate -> abort), abort() and
// invalid CRT parameters. Log where they happened and write the minidump
// before the process ends. (A __fastfail of its own, such as a /GS check or a
// corrupted heap, ends the process at once: no log entry, no dump.)
void log_here(const char* what) {
    log_error("%s", what);
    CONTEXT ctx{};
    RtlCaptureContext(&ctx);
    log_stack(GetCurrentThread(), ctx);
    std::fflush(nullptr);
}

void on_terminate() {
    const char* what = "unknown exception";
    try {
        if (auto e = std::current_exception()) std::rethrow_exception(e);
    } catch (const std::exception& ex) {
        what = ex.what();
    } catch (...) {
    }
    log_error("crash: uncaught C++ exception: %s", what);
    log_here("crash: terminate called from:");
    write_minidump_here(kDumpTerminate);
    std::_Exit(3);
}

// abort(): also an uncaught C++ exception on another thread (the terminate handler is per thread,
// on_terminate is the main thread's), which would end in __fastfail.
void on_abort(int) {
    log_here("crash: abort called from:");
    write_minidump_here(kDumpAbort);
    std::_Exit(3);
}

void on_invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, uintptr_t) {
    log_here("crash: invalid parameter passed to a C runtime function:");
    write_minidump_here(kDumpInvalidParameter);
    std::_Exit(3);
}
}  // namespace

void install_crash_handler() {
    // The PowerPC division semantics are part of the game, also in sanitizer
    // runs; those report crashes themselves and need DbgHelp to themselves.
    AddVectoredExceptionHandler(1, on_divide);
    if (std::getenv("MMXCM_NO_CRASH_HANDLER")) {
        g_noSymbols = true;
        return;
    }
    make_paths();
    g_mainThreadId = GetCurrentThreadId();
    std::set_terminate(on_terminate);
    std::signal(SIGABRT, on_abort);
    _set_invalid_parameter_handler(on_invalid_parameter);
    SetUnhandledExceptionFilter(on_crash);
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_mainThread, 0, FALSE,
                    DUPLICATE_SAME_ACCESS);
    CreateThread(nullptr, 0, watchdog, nullptr, 0, nullptr);
}

void crash_note_frame() { InterlockedIncrement(&g_frameTick); }
void crash_watch_frames(bool on) { InterlockedExchange(&g_watching, on ? 1 : 0); }
void crash_test_hang(int seconds) {
    log_info("hang: test: no frame for %d s", seconds);
    const ULONGLONG end = GetTickCount64() + static_cast<ULONGLONG>(seconds) * 1000;
    unsigned n = 0;
    while (GetTickCount64() < end) {
        log_info("hang: test: still busy (%u)", ++n);
        std::free(std::malloc(16u + n * 4099u % 262144u));
    }
    log_info("hang: test: over, %u rounds", n);
}
void crash_quiet_errors() { SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX); }
#else
void install_crash_handler() {}
void crash_quiet_errors() {}
void crash_note_frame() {}
void crash_watch_frames(bool) {}
void crash_test_hang(int) {}
int capture_return_addresses(void**, int) { return 0; }
bool describe_code_address(void*, char* out, unsigned size) {
    if (size) out[0] = '\0';
    return false;
}
#endif
