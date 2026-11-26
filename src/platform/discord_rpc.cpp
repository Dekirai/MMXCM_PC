// Discord IPC client (discord_rpc.h). The protocol: frames of a little-endian u32 opcode, a u32
// length and that many bytes of UTF-8 JSON, written in one WriteFile. Opcodes: 0 handshake
// {"v":1,"client_id":ID}, answered by a DISPATCH frame with "evt":"READY"; 1 frame (commands,
// their echoes and errors); 2 close {"code":..,"message":..}; 3 ping, answered by 4 pong with the
// same payload. SET_ACTIVITY needs no authorization. The handle is synchronous and only this
// thread uses it: it peeks before every read (a blocking read on a synchronous handle would hold
// up the writes), so the longest wait is one small write or WaitNamedPipe's 500 ms.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "platform/discord_rpc.h"

#include "common/log.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <optional>
#include <string_view>
#include <thread>

namespace discord {
namespace {

using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

enum Op : uint32_t { kHandshake = 0, kFrame = 1, kClose = 2, kPing = 3, kPong = 4 };

constexpr auto kReadyTimeout = 10s;  // Discord still starting or logging in: try again later
constexpr auto kFirstBackoff = 2s;   // the wait after a failure: 2 s, doubling with every further one to 60 s
constexpr auto kMaxBackoff = 60s;
constexpr auto kHold = 30s;          // a connection ready this long works: the next wait is 2 s again
constexpr uint32_t kMaxFrame = 1u << 20;  // longer frames mean a broken stream

// The ways a connection fails, one bit each (the log tells each one once).
enum Fail : unsigned { kNotRunning = 1, kLost = 2, kClosed = 4, kNoAnswer = 8, kRefused = 16 };

void json_string(std::string& out, std::string_view s) {
    out += '"';
    for (unsigned char c : s) {
        switch (c) {
        case '"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default:
            if (c < 0x20) {
                char e[8];
                std::snprintf(e, sizeof(e), "\\u%04x", c);
                out += e;
            } else {
                out += static_cast<char>(c);  // UTF-8 passes through
            }
        }
    }
    out += '"';
}

// Discord refuses the whole update for a text of one character or over 128: spaces trimmed, a
// single character padded with a zero-width space, a long text cut at a UTF-8 character boundary
// with an ellipsis.
std::string clamp_text(std::string_view in) {
    while (!in.empty() && in.front() == ' ') in.remove_prefix(1);
    while (!in.empty() && in.back() == ' ') in.remove_suffix(1);
    std::string s(in);
    if (s.empty()) return s;
    size_t chars = 0;
    for (unsigned char c : s) chars += (c & 0xC0) != 0x80;
    if (chars < 2) s += "\xE2\x80\x8B";
    if (s.size() > 128) {
        size_t cut = 125;
        while (cut > 0 && (static_cast<unsigned char>(s[cut]) & 0xC0) == 0x80) --cut;
        s.resize(cut);
        s += "\xE2\x80\xA6";
    }
    return s;
}

void add_field(std::string& o, bool& first, const char* key, std::string_view value, bool clamp = true) {
    const std::string v = clamp ? clamp_text(value) : std::string(value);
    if (v.empty()) return;
    if (!first) o += ',';
    first = false;
    o += '"';
    o += key;
    o += "\":";
    json_string(o, v);
}

std::string activity_json(const Presence& p) {
    std::string o = "{\"type\":0";
    bool first = false;
    add_field(o, first, "details", p.details);
    add_field(o, first, "state", p.state);
    if (p.startUnix > 0) o += ",\"timestamps\":{\"start\":" + std::to_string(p.startUnix) + "}";
    if (!p.largeImage.empty() || !p.smallImage.empty()) {
        o += ",\"assets\":{";
        bool f = true;
        if (!p.largeImage.empty()) {
            add_field(o, f, "large_image", p.largeImage, false);
            add_field(o, f, "large_text", p.largeText);
        }
        if (!p.smallImage.empty()) {
            add_field(o, f, "small_image", p.smallImage, false);
            add_field(o, f, "small_text", p.smallText);
        }
        o += '}';
    }
    return o + '}';
}

// SET_ACTIVITY; activity "null" sends none, which clears it.
std::string set_activity(const std::string& pid, const std::string& activity, unsigned nonce) {
    std::string o = "{\"cmd\":\"SET_ACTIVITY\",\"args\":{\"pid\":" + pid;
    if (activity != "null") o += ",\"activity\":" + activity;
    return o + "},\"nonce\":\"" + std::to_string(nonce) + "\"}";
}

// "code":N of a CLOSE or ERROR payload (0 if there is none).
int code_of(const std::string& json) {
    const size_t at = json.find("\"code\":");
    return at == std::string::npos ? 0 : std::atoi(json.c_str() + at + 7);
}

class Pipe {
public:
    ~Pipe() { close(); }
    // The first of base0 .. base9 that opens (Discord, PTB and Canary each take the first free
    // number). A busy pipe gets one more try after up to 500 ms.
    bool open(const std::string& base) {
        for (int i = 0; i < 10; ++i) {
            const std::string name = "\\\\.\\pipe\\" + base + std::to_string(i);
            const std::wstring wide(name.begin(), name.end());  // (ASCII names)
            for (int attempt = 0; attempt < 2; ++attempt) {
                h_ = CreateFileW(wide.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
                if (h_ != INVALID_HANDLE_VALUE) {
                    name_ = name;
                    return true;
                }
                if (GetLastError() != ERROR_PIPE_BUSY || !WaitNamedPipeW(wide.c_str(), 500)) break;
            }
        }
        return false;
    }
    void close() {
        if (h_ != INVALID_HANDLE_VALUE) CloseHandle(h_);
        h_ = INVALID_HANDLE_VALUE;
    }
    bool is_open() const { return h_ != INVALID_HANDLE_VALUE; }
    const std::string& name() const { return name_; }
    // One frame in one WriteFile (a header written apart from its payload breaks the pipe).
    bool write(uint32_t op, std::string_view json) {
        std::string buf(8 + json.size(), '\0');
        const uint32_t len = static_cast<uint32_t>(json.size());
        std::memcpy(buf.data(), &op, 4);  // x86: little-endian as the protocol wants
        std::memcpy(buf.data() + 4, &len, 4);
        std::memcpy(buf.data() + 8, json.data(), json.size());
        DWORD done = 0;
        return WriteFile(h_, buf.data(), static_cast<DWORD>(buf.size()), &done, nullptr) && done == buf.size();
    }
    // 1: a frame was read; 0: no whole frame is waiting; -1: the pipe broke or the stream is bad.
    int poll(uint32_t& op, std::string& json) {
        uint32_t hdr[2] = {};
        DWORD peeked = 0, avail = 0;
        if (!PeekNamedPipe(h_, hdr, 8, &peeked, &avail, nullptr)) return -1;
        if (peeked < 8) return 0;
        if (hdr[1] > kMaxFrame) return -1;
        if (avail < 8 + hdr[1]) return 0;  // the rest is still on its way: no blocking read
        if (!read_exact(hdr, 8)) return -1;
        op = hdr[0];
        json.resize(hdr[1]);
        return read_exact(json.data(), hdr[1]) ? 1 : -1;
    }

private:
    bool read_exact(void* dst, DWORD n) {
        auto* p = static_cast<char*>(dst);
        while (n > 0) {
            DWORD got = 0;
            if (!ReadFile(h_, p, n, &got, nullptr) || got == 0) return false;
            p += got;
            n -= got;
        }
        return true;
    }
    HANDLE h_ = INVALID_HANDLE_VALUE;
    std::string name_;
};

struct Shared {
    std::mutex m;
    std::condition_variable cv;
    std::optional<Presence> want;
    bool quit = false;
    bool enabled = false;
    unsigned enables = 0;  // start() calls: a new one retries at once
    std::string appId, pipeBase;
    std::chrono::milliseconds interval{5000};  // least time between two activities
};
Shared g;
std::thread g_thread;
std::atomic<int> g_status{static_cast<int>(Status::Off)};

void set_status(Status s) { g_status = static_cast<int>(s); }

// A short form of an activity for the log.
std::string summary(const std::optional<Presence>& p) {
    if (!p) return "(none)";
    std::string s = "\"" + p->details + "\" / \"" + p->state + "\"";
    if (!p->largeText.empty()) s += " [" + p->largeText + "]";
    return s;
}

void worker() {
    Pipe pipe;
    enum class St { Off, WaitReady, Ready } st = St::Off;
    auto nextTry = Clock::now(), readyBy = Clock::now(), readySince = Clock::now(), lastSend = Clock::now() - 1h;
    std::chrono::seconds backoff = kFirstBackoff;
    std::string sent = "null";  // the activity this connection has
    unsigned nonce = 0, seenEnables = 0;
    const std::string pid = std::to_string(GetCurrentProcessId());
    // The log tells each kind of failure once until a connection holds (kHold) or start() is
    // called again. One that comes again after a "connected" or "activity" line is told once more,
    // and from then on the loop is quiet, its "connected" lines and repeated activities included,
    // so the last line still tells the state; the connection is logged once it holds.
    unsigned logged = 0;          // Fail bits told since then
    bool held = false;            // this connection held
    bool connectedShown = false;  // the last connection line logged says connected
    bool quiet = false;
    std::string loggedActivity;
    auto reset_log = [&] {
        logged = 0;
        quiet = false;
    };
    // The connection is gone or did not come up: close it and try again after the backoff. That
    // doubles with every failure up to 60 s (60 s at once after CLOSE 4000) and starts at 2 s
    // again only after a connection that held: a READY alone proves nothing, as a Discord that
    // closes right after it would otherwise get a new connection every 2 s.
    auto fail = [&](Fail kind, Status s, const std::string& what) {
        if (kind == kRefused) backoff = kMaxBackoff;
        const int wait = static_cast<int>(backoff.count());
        if (!(logged & kind)) {
            if (kind == kNotRunning)
                log_info("discord: %s; trying again in the background", what.c_str());
            else if (kind == kRefused)
                log_warn("discord: %s; trying again in %d s", what.c_str(), wait);
            else
                log_info("discord: %s; trying again in %d s", what.c_str(), wait);
            logged |= kind;
            connectedShown = false;
        } else if (connectedShown) {
            log_info("discord: %s again; trying again in %d s, then up to every %d s; not logged again until a "
                     "connection holds for %d s",
                     what.c_str(), wait, static_cast<int>(kMaxBackoff.count()), static_cast<int>(kHold.count()));
            quiet = true;
            connectedShown = false;
        }
        pipe.close();
        st = St::Off;
        nextTry = Clock::now() + backoff;
        backoff = std::min<std::chrono::seconds>(backoff * 2, kMaxBackoff);
        set_status(s);
    };
    // closes a ready connection the polite way: an empty activity first
    auto close_ready = [&] {
        if (st == St::Ready && sent != "null") pipe.write(kFrame, set_activity(pid, "null", ++nonce));
        pipe.close();
        st = St::Off;
        sent = "null";
    };

    std::unique_lock lock(g.m);
    for (;;) {
        g.cv.wait_for(lock, 250ms);
        const bool quit = g.quit, enabled = g.enabled;
        const bool restarted = g.enables != seenEnables;
        seenEnables = g.enables;
        const std::optional<Presence> wantPresence = g.want;
        const std::string appId = g.appId, pipeBase = g.pipeBase;
        const std::chrono::milliseconds interval = g.interval;
        lock.unlock();
        const std::string want = wantPresence ? activity_json(*wantPresence) : "null";
        const auto now = Clock::now();

        if (quit) {
            close_ready();
            set_status(Status::Off);
            return;
        }
        if (!enabled) {
            if (pipe.is_open()) {
                close_ready();
                log_info("discord: disconnected (Rich Presence off)");
                connectedShown = false;
            }
            set_status(Status::Off);
            lock.lock();
            continue;
        }
        if (restarted && st == St::Off) {
            nextTry = now;
            backoff = kFirstBackoff;
            reset_log();
        }
        if (st == St::Off && now >= nextTry) {
            if (pipe.open(pipeBase) &&
                pipe.write(kHandshake, "{\"v\":1,\"client_id\":\"" + appId + "\"}")) {
                st = St::WaitReady;
                readyBy = now + kReadyTimeout;
                set_status(Status::Connecting);
            } else {
                fail(kNotRunning, Status::NotRunning, "Discord is not running (no pipe " + pipeBase + "0..9)");
            }
        }
        if (st == St::Ready && !held && now - readySince >= kHold) {
            held = true;
            backoff = kFirstBackoff;
            if (quiet) {
                log_info("discord: connected (%s)", pipe.name().c_str());
                connectedShown = true;
            }
            reset_log();
        }
        while (pipe.is_open()) {
            uint32_t op = kFrame;
            std::string msg;
            const int r = pipe.poll(op, msg);
            if (r == 0) break;
            if (r < 0) {
                fail(kLost, Status::NotRunning, "connection lost");
                break;
            }
            if (op == kClose) {
                if (code_of(msg) == 4000)
                    fail(kRefused, Status::Refused, "Discord refused the application ID (" + msg + ")");
                else
                    fail(kClosed, Status::NotRunning, "closed by Discord (" + msg + ")");
                break;
            }
            if (op == kPing) {
                pipe.write(kPong, msg);
                continue;
            }
            if (st == St::WaitReady && msg.find("\"evt\":\"READY\"") != std::string::npos) {
                st = St::Ready;
                readySince = now;
                held = false;
                sent = "null";  // a new connection starts without an activity
                set_status(Status::Connected);
                if (!quiet) {
                    log_info("discord: connected (%s)", pipe.name().c_str());
                    connectedShown = true;
                }
            } else if (msg.find("\"evt\":\"ERROR\"") != std::string::npos) {
                log_warn("discord: Discord refused a command: %s", msg.c_str());
            }
        }
        if (st == St::WaitReady && now > readyBy) fail(kNoAnswer, Status::NotRunning, "no answer from Discord");
        // send on change, at most once per interval (Discord: 5 updates in 20 s, so 5 s); the
        // newest activity wins; a clear goes out at once
        if (st == St::Ready && want != sent && (now - lastSend >= interval || want == "null")) {
            if (pipe.write(kFrame, set_activity(pid, want, ++nonce))) {
                sent = want;
                lastSend = now;
                const std::string text = summary(wantPresence);
                if (!quiet || text != loggedActivity) {
                    log_info("discord: activity %s", text.c_str());
                    loggedActivity = text;
                    connectedShown = true;
                }
            } else {
                fail(kLost, Status::NotRunning, "connection lost");
            }
        }
        lock.lock();
    }
}

}  // namespace

void start(const std::string& appId, const std::string& pipeBase, int sendIntervalMs) {
    {
        std::lock_guard l(g.m);
        g.appId = appId;
        g.pipeBase = pipeBase;
        g.interval = std::chrono::milliseconds(std::max(sendIntervalMs, 100));
        g.enabled = true;
        g.quit = false;
        ++g.enables;
    }
    g.cv.notify_one();
    if (!g_thread.joinable()) g_thread = std::thread(worker);
}

void disable() {
    {
        std::lock_guard l(g.m);
        if (!g.enabled) return;
        g.enabled = false;
    }
    g.cv.notify_one();
}

void set(const Presence& p) {
    std::lock_guard l(g.m);
    if (g.want && *g.want == p) return;
    g.want = p;
    g.cv.notify_one();
}

void clear() {
    std::lock_guard l(g.m);
    if (!g.want) return;
    g.want.reset();
    g.cv.notify_one();
}

void stop() {
    if (!g_thread.joinable()) return;
    {
        std::lock_guard l(g.m);
        g.quit = true;
    }
    g.cv.notify_one();
    g_thread.join();
}

Status status() { return static_cast<Status>(g_status.load()); }

}  // namespace discord
