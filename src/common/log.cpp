#include "common/log.h"

#include <cstdarg>
#include <cstdio>
#include <mutex>

namespace {
std::mutex g_log_mutex;
FILE* g_log_file = nullptr;

void vlog(const char* level, const char* fmt, va_list args) {
    std::lock_guard<std::mutex> lock(g_log_mutex);
    if (!g_log_file) {
        g_log_file = std::fopen("mmxcm.log", "w");
    }
    char buffer[2048];
    std::vsnprintf(buffer, sizeof(buffer), fmt, args);
    std::fprintf(stderr, "[%s] %s\n", level, buffer);
    if (g_log_file) {
        std::fprintf(g_log_file, "[%s] %s\n", level, buffer);
        std::fflush(g_log_file);
    }
}
}  // namespace

void log_info(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vlog("info", fmt, args);
    va_end(args);
}

void log_warn(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vlog("warn", fmt, args);
    va_end(args);
}

void log_error(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vlog("error", fmt, args);
    va_end(args);
}
