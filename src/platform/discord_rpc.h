// Discord Rich Presence over the Discord desktop app's local IPC pipe (\\.\pipe\discord-ipc-N): a
// small client of our own, no Discord library. One worker thread owns the pipe: it connects (and
// reconnects with a backoff while Discord is not running or was restarted), sends the handshake,
// waits for READY, answers PING, and sends SET_ACTIVITY only when the activity changed, at most
// once every 5 seconds (the newest activity wins). The calls below never wait for the pipe.
#pragma once

#include <cstdint>
#include <string>

namespace discord {

// One activity as Discord shows it: "Playing <app name>", then details, then state. Texts are
// UTF-8; empty ones are left out, shorter than 2 characters are padded, longer than 128 bytes cut.
struct Presence {
    std::string details;
    std::string state;
    std::string largeImage;  // an art asset key of the Discord application ("logo"); empty: the app icon
    std::string largeText;   // hover text of the large image
    std::string smallImage;  // an art asset key; empty: no small image
    std::string smallText;
    int64_t startUnix = 0;   // the elapsed timer counts from this Unix time (seconds); 0: no timer
    bool operator==(const Presence&) const = default;
};

enum class Status {
    Off,         // not started, or disable()d
    NotRunning,  // no Discord pipe found (or Discord closed the connection): retrying
    Connecting,  // pipe open, handshake sent, waiting for READY
    Connected,   // READY received: activities are sent
    Refused,     // Discord closed the connection with code 4000 (invalid application ID)
};

// Starts the worker thread if it is not running and lets it connect. `pipeBase` is the pipe name
// without its number: "discord-ipc-" for the Discord app, another name for a test server; the
// first of base0 .. base9 that opens is used. `sendIntervalMs` is the least time between two
// activities (5 s for Discord, which allows 5 updates in 20 s; tests with a test server may use
// less).
void start(const std::string& appId, const std::string& pipeBase, int sendIntervalMs = 5000);
// Closes the connection (Discord removes the activity with it); start() connects again.
void disable();
// The activity to show; cheap (a compare and a copy under a mutex). Unchanged values are not sent
// again.
void set(const Presence& p);
// No activity.
void clear();
// Clears the activity, closes the pipe and joins the worker thread (at most about a second). Call
// before the process exits (a joinable thread at static destruction ends the process).
void stop();
Status status();

}  // namespace discord
