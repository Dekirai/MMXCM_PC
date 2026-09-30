// Unhandled exception reporter: writes the exception and a symbolized stack
// trace to the log so crashes in reconstructed code can be located.
#include "platform/crash.h"

#include "common/log.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>

#include <cstdio>

#pragma comment(lib, "dbghelp.lib")

namespace {
LONG WINAPI on_crash(EXCEPTION_POINTERS* ep) {
    HANDLE process = GetCurrentProcess();
    HANDLE thread = GetCurrentThread();
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
    SymInitialize(process, nullptr, TRUE);
    const EXCEPTION_RECORD* er = ep->ExceptionRecord;
    log_error("crash: exception 0x%08lX at %p", er->ExceptionCode, er->ExceptionAddress);
    if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2)
        log_error("crash: %s address 0x%08llX", er->ExceptionInformation[0] ? "write to" : "read from",
                  static_cast<unsigned long long>(er->ExceptionInformation[1]));
    CONTEXT ctx = *ep->ContextRecord;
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
    std::fflush(nullptr);
    return EXCEPTION_EXECUTE_HANDLER;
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
    }
    return EXCEPTION_CONTINUE_EXECUTION;
}
}  // namespace

void install_crash_handler() {
    AddVectoredExceptionHandler(1, on_divide);
    SetUnhandledExceptionFilter(on_crash);
}
#else
void install_crash_handler() {}
#endif
