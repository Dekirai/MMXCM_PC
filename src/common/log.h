#pragma once

void log_info(const char* fmt, ...);
void log_warn(const char* fmt, ...);
void log_error(const char* fmt, ...);
// Logs a message only the first time a given call site reaches it.
#define log_once(...)                   \
    do {                                \
        static bool log_once_done_;     \
        if (!log_once_done_) {          \
            log_once_done_ = true;      \
            log_warn(__VA_ARGS__);      \
        }                               \
    } while (0)
