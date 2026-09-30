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
}  // namespace

void install_crash_handler() { SetUnhandledExceptionFilter(on_crash); }
#else
void install_crash_handler() {}
#endif
