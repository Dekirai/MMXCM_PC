// The compiled GX programs in shader_cache.bin (gx_shadercache.h).
#include "platform/gx/gx_shadercache.h"

#include "common/log.h"
#include "platform/host.h"

// xxHash (BSD 2-clause) as Zstandard ships it, compiled into mmxcm_zstd (ZSTD_XXH64)
#include "common/xxhash.h"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <utility>

namespace {

constexpr char kMagic[8] = {'M', 'M', 'X', 'S', 'H', 'D', 'R', '1'};
constexpr size_t kMaxFile = 64u << 20;    // (the game's programs take about a MB)
constexpr size_t kTidyFile = 16u << 20;   // from here on programs this session did not use are dropped
constexpr size_t kMaxRow = 4096;
constexpr size_t kMaxRows = 2000;

struct Binary {
    u32 format = 0;
    bool used = false;  // loaded or built in this session
    std::vector<u8> bytes;
};
struct FileHead {
    char magic[8];
    u64 driver;
};
// A program, or with format 0 (no driver's) a set-up as text, named by its own hash. (Versions before the
// set-ups read and write such an entry as a program nothing asks for.)
struct EntryHead {
    u64 source;
    u64 check;  // XXH64 of the bytes, seed: source
    u32 format;
    u32 size;
};

std::mutex g_mutex;  // everything below, never held while the file is written
bool g_opened = false, g_usable = false;
u64 g_driver = 0;
std::map<u64, Binary> g_file;                 // the programs by the hash of their sources
std::map<u64, std::string> g_rows;            // the set-ups by their own hash
std::vector<std::pair<u64, GLuint>> g_new;    // compiled since the last save
bool g_changed = false;                       // g_file or g_rows differ from the file
bool g_unwritten = false;                     // the last write failed: the next save writes, new things or not
int g_loaded = 0, g_refused = 0, g_built = 0;

std::filesystem::path file_path() { return host_exe_dir() / "shader_cache.bin"; }

// (errors from before a call are not its own)
void clear_errors() {
    for (int i = 0; i < 16 && glGetError() != GL_NO_ERROR; ++i) {
    }
}

void read_file() {
    std::ifstream f(file_path(), std::ios::binary | std::ios::ate);
    if (!f) return;
    const std::streamoff size = f.tellg();
    if (size < static_cast<std::streamoff>(sizeof(FileHead)) || size > static_cast<std::streamoff>(kMaxFile)) return;
    std::vector<u8> data(static_cast<size_t>(size));
    f.seekg(0);
    if (!f.read(reinterpret_cast<char*>(data.data()), size)) return;
    FileHead head;
    std::memcpy(&head, data.data(), sizeof(head));
    const bool known = std::memcmp(head.magic, kMagic, sizeof(kMagic)) == 0;
    const bool sameDriver = known && head.driver == g_driver;
    if (!sameDriver) {
        log_info("shader cache: made by another graphics driver or version, starting a new one");
        g_changed = true;
        if (!known) return;
    }
    for (size_t pos = sizeof(head); data.size() - pos >= sizeof(EntryHead);) {
        EntryHead e;
        std::memcpy(&e, &data[pos], sizeof(e));
        pos += sizeof(e);
        if (e.size == 0 || e.size > data.size() - pos || XXH64(&data[pos], e.size, e.source) != e.check) {
            log_warn("shader cache: damaged after %d programs, the rest is compiled again",
                     static_cast<int>(g_file.size()));
            g_changed = true;
            break;
        }
        if (e.format == 0) {
            if (e.size <= kMaxRow && g_rows.size() < kMaxRows) g_rows[e.source].assign(&data[pos], &data[pos] + e.size);
        } else if (sameDriver) {
            g_file[e.source] = {e.format, false, std::vector<u8>(data.begin() + pos, data.begin() + pos + e.size)};
        }
        pos += e.size;
    }
}

// Whether the cache is on and the driver can hand programs out and take them back.
bool usable() {
    if (g_opened) return g_usable;
    g_opened = true;
    if (!host_config().shaderCache || !gl.GetProgramBinary || !gl.ProgramBinary || !gl.ProgramParameteri) return false;
    clear_errors();
    GLint formats = 0;
    glGetIntegerv(GL_NUM_PROGRAM_BINARY_FORMATS, &formats);
    if (glGetError() != GL_NO_ERROR || formats <= 0) return false;
    std::string driver;
    for (const GLenum name : {GL_VENDOR, GL_RENDERER, GL_VERSION}) {
        const GLubyte* text = glGetString(name);
        driver += text ? reinterpret_cast<const char*>(text) : "?";
        driver += '|';
    }
    g_driver = XXH64(driver.data(), driver.size(), 0);
    read_file();
    return g_usable = true;
}

void put(std::vector<u8>& out, const void* data, size_t size) {
    const u8* p = static_cast<const u8*>(data);
    out.insert(out.end(), p, p + size);
}

void put_entry(std::vector<u8>& out, u64 source, u32 format, const void* data, size_t size) {
    const EntryHead e{source, XXH64(data, size, source), format, static_cast<u32>(size)};
    put(out, &e, sizeof(e));
    put(out, data, size);
}

// The whole file as it is now.
std::vector<u8> file_bytes() {
    size_t total = sizeof(FileHead);
    for (const auto& [source, b] : g_file) total += sizeof(EntryHead) + b.bytes.size();
    if (total > kTidyFile) {
        // (programs of older versions of the port, whose sources no longer exist, pile up)
        std::erase_if(g_file, [](const auto& entry) { return !entry.second.used; });
    }
    std::vector<u8> out;
    out.reserve(total + 64 * 1024);
    FileHead head;
    std::memcpy(head.magic, kMagic, sizeof(kMagic));
    head.driver = g_driver;
    put(out, &head, sizeof(head));
    for (const auto& [source, row] : g_rows) put_entry(out, source, 0, row.data(), row.size());
    for (const auto& [source, b] : g_file) put_entry(out, source, b.format, b.bytes.data(), b.bytes.size());
    return out;
}

// (written beside it first, so the file is never half written)
bool write_file(const std::vector<u8>& bytes) {
    const std::filesystem::path path = file_path();
    std::filesystem::path temp = path;
    temp += ".tmp";
    std::ofstream f(temp, std::ios::binary | std::ios::trunc);
    f.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    f.close();
    std::error_code ec, ignored;
    if (!f.fail()) {
        std::filesystem::rename(temp, path, ec);
        if (!ec) return true;
    }
    log_warn("shader cache: cannot write shader_cache.bin%s%s", ec ? ": " : "", ec ? ec.message().c_str() : "");
    std::filesystem::remove(temp, ignored);
    return false;
}

}  // namespace

namespace shadercache {

GLuint load(u64 source) {
    Binary b;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!usable()) return 0;
        const auto it = g_file.find(source);
        if (it == g_file.end()) return 0;
        it->second.used = true;
        b = it->second;
    }
    const GLuint program = gl.CreateProgram();
    gl.ProgramBinary(program, b.format, b.bytes.data(), static_cast<GLsizei>(b.bytes.size()));
    GLint ok = 0;
    gl.GetProgramiv(program, GL_LINK_STATUS, &ok);
    std::lock_guard<std::mutex> lock(g_mutex);
    if (ok) {
        ++g_loaded;
        return program;
    }
    clear_errors();  // (GL_INVALID_ENUM for a format the driver no longer knows)
    gl.DeleteProgram(program);
    g_file.erase(source);
    ++g_refused;
    return 0;
}

void linking(GLuint program) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (usable()) gl.ProgramParameteri(program, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);
}

void built(GLuint program, u64 source) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!usable()) return;
    ++g_built;
    g_new.emplace_back(source, program);
}

void learn(const std::string& row) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!usable() || row.empty() || row.size() > kMaxRow || g_rows.size() >= kMaxRows) return;
    if (g_rows.emplace(XXH64(row.data(), row.size(), 0), row).second) g_changed = true;
}

std::vector<std::string> learned() {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::vector<std::string> rows;
    if (usable())
        for (const auto& [name, row] : g_rows) rows.push_back(row);
    return rows;
}

bool unsaved() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_usable && (g_changed || !g_new.empty());
}

void save() {
    std::vector<std::pair<u64, GLuint>> programs;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!g_usable || (!g_changed && g_new.empty() && !g_unwritten)) return;
        programs.swap(g_new);
    }
    clear_errors();
    std::vector<std::pair<u64, Binary>> binaries;
    for (const auto& [source, program] : programs) {
        GLint size = 0;
        gl.GetProgramiv(program, GL_PROGRAM_BINARY_LENGTH, &size);
        if (size <= 0) continue;
        Binary b;
        b.used = true;
        b.bytes.resize(static_cast<size_t>(size));
        GLsizei written = 0;
        GLenum format = 0;
        gl.GetProgramBinary(program, size, &written, &format, b.bytes.data());
        if (glGetError() != GL_NO_ERROR || written <= 0 || format == 0) continue;
        b.format = format;
        b.bytes.resize(static_cast<size_t>(written));
        binaries.emplace_back(source, std::move(b));
    }
    std::vector<u8> bytes;
    int count = 0;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (auto& [source, b] : binaries) g_file[source] = std::move(b);
        g_changed = false;
        bytes = file_bytes();
        count = static_cast<int>(g_file.size());
        log_info("shader cache: %d programs loaded, %d refused by the driver, %d new", g_loaded, g_refused, g_built);
        g_built = 0;
    }
    const bool written = write_file(bytes);
    if (written)
        log_info("shader cache: %d programs (%.1f MB) written", count, static_cast<double>(bytes.size()) / 1048576.0);
    std::lock_guard<std::mutex> lock(g_mutex);
    g_unwritten = !written;
}

}  // namespace shadercache
