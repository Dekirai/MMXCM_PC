// Unhandled exception reporter: writes the exception and a symbolized stack
// trace to the log so crashes in reconstructed code can be located.
#include "platform/crash.h"

#include "common/log.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>

#include <cstdio>
#include <cstdlib>
#include <exception>
#include <stdexcept>

#pragma comment(lib, "dbghelp.lib")

namespace {
void log_stack(HANDLE thread, CONTEXT ctx);
bool g_noSymbols = false;  // MMXCM_NO_CRASH_HANDLER: leave DbgHelp to the sanitizer

LONG WINAPI on_crash(EXCEPTION_POINTERS* ep) {
    const EXCEPTION_RECORD* er = ep->ExceptionRecord;
    log_error("crash: exception 0x%08lX at %p", er->ExceptionCode, er->ExceptionAddress);
    if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2)
        log_error("crash: %s address 0x%08llX", er->ExceptionInformation[0] ? "write to" : "read from",
                  static_cast<unsigned long long>(er->ExceptionInformation[1]));
    log_stack(GetCurrentThread(), *ep->ContextRecord);
    std::fflush(nullptr);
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

void log_stack(HANDLE thread, CONTEXT ctx) {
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
        if (!StackWalk64(IMAGE_FILE_MACHINE_I386, process, thread, &frame, &ctx, nullptr, SymFunctionTableAccess64,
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
// seconds, its current stack is written to the log (once per hang). It only
// counts while switched on (crash_watch_frames), i.e. while the game runs.
HANDLE g_mainThread = nullptr;
volatile LONG g_frameTick = 0;
volatile LONG g_watching = 0;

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
        SuspendThread(g_mainThread);
        CONTEXT ctx{};
        ctx.ContextFlags = CONTEXT_FULL;
        if (GetThreadContext(g_mainThread, &ctx)) {
            log_error("hang: no frame for %d s, main thread stack:", still);
            log_stack(g_mainThread, ctx);
            std::fflush(nullptr);
        }
        ResumeThread(g_mainThread);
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
// filter: an uncaught C++ exception (std::terminate -> abort) and invalid
// CRT parameters. Log where they happened before the process ends.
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
    std::_Exit(3);
}

void on_invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, uintptr_t) {
    log_here("crash: invalid parameter passed to a C runtime function:");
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
    std::set_terminate(on_terminate);
    _set_invalid_parameter_handler(on_invalid_parameter);
    SetUnhandledExceptionFilter(on_crash);
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_mainThread, 0, FALSE,
                    DUPLICATE_SAME_ACCESS);
    CreateThread(nullptr, 0, watchdog, nullptr, 0, nullptr);
}

void crash_note_frame() { InterlockedIncrement(&g_frameTick); }
void crash_watch_frames(bool on) { InterlockedExchange(&g_watching, on ? 1 : 0); }
void crash_quiet_errors() { SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX); }
#else
void install_crash_handler() {}
void crash_quiet_errors() {}
void crash_note_frame() {}
void crash_watch_frames(bool) {}
int capture_return_addresses(void**, int) { return 0; }
bool describe_code_address(void*, char* out, unsigned size) {
    if (size) out[0] = ' ';
    return false;
}
#endif
