// The compiled GX programs in shader_cache.bin (gx_shadercache.h).
#include "platform/gx/gx_shadercache.h"

#include "common/log.h"
#include "platform/gx/gx_present.h"
#include "platform/host.h"

// xxHash (BSD 2-clause) as Zstandard ships it, compiled into mmxcm_zstd (ZSTD_XXH64)
#include "common/xxhash.h"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <utility>
#include <vector>

namespace {

constexpr char kMagic[8] = {'M', 'M', 'X', 'S', 'H', 'D', 'R', '1'};
constexpr size_t kMaxFile = 64u << 20;  // (the game's programs take a few MB)

struct Binary {
    u32 format = 0;
    std::vector<u8> bytes;
};
struct FileHead {
    char magic[8];
    u64 driver;
};
struct EntryHead {
    u64 source;
    u64 check;  // XXH64 of the bytes, seed: source
    u32 format;
    u32 size;
};

bool g_opened = false, g_usable = false;
u64 g_driver = 0;
std::map<u64, Binary> g_file;                       // the file's programs by the hash of their sources
std::vector<std::pair<u64, GLuint>> g_new;          // compiled in this run
int g_loaded = 0, g_refused = 0;

std::filesystem::path file_path() { return host_exe_dir() / "shader_cache.bin"; }

// (errors from before a call are not its own)
void clear_errors() {
    for (int i = 0; i < 16 && glGetError() != GL_NO_ERROR; ++i) {
    }
}

u64 source_hash(const std::string& vertex, const std::string& fragment) {
    return XXH64(fragment.data(), fragment.size(), XXH64(vertex.data(), vertex.size(), 0));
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
    if (std::memcmp(head.magic, kMagic, sizeof(kMagic)) != 0 || head.driver != g_driver) {
        log_info("shader cache: made by another graphics driver or version, starting a new one");
        return;
    }
    for (size_t pos = sizeof(head); data.size() - pos >= sizeof(EntryHead);) {
        EntryHead e;
        std::memcpy(&e, &data[pos], sizeof(e));
        pos += sizeof(e);
        if (e.size == 0 || e.size > data.size() - pos || XXH64(&data[pos], e.size, e.source) != e.check) {
            log_warn("shader cache: damaged after %d programs, the rest is compiled again",
                     static_cast<int>(g_file.size()));
            break;
        }
        g_file[e.source] = {e.format, std::vector<u8>(data.begin() + pos, data.begin() + pos + e.size)};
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

}  // namespace

namespace shadercache {

GLuint load(const std::string& vertex, const std::string& fragment) {
    if (!usable()) return 0;
    const auto it = g_file.find(source_hash(vertex, fragment));
    if (it == g_file.end()) return 0;
    const GLuint program = gl.CreateProgram();
    gl.ProgramBinary(program, it->second.format, it->second.bytes.data(), static_cast<GLsizei>(it->second.bytes.size()));
    GLint ok = 0;
    gl.GetProgramiv(program, GL_LINK_STATUS, &ok);
    if (ok) {
        ++g_loaded;
        return program;
    }
    clear_errors();  // (GL_INVALID_ENUM for a format the driver no longer knows)
    gl.DeleteProgram(program);
    g_file.erase(it);
    ++g_refused;
    return 0;
}

void linking(GLuint program) {
    if (usable()) gl.ProgramParameteri(program, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);
}

void built(GLuint program, const std::string& vertex, const std::string& fragment) {
    if (usable()) g_new.emplace_back(source_hash(vertex, fragment), program);
}

}  // namespace shadercache

void gx_save_shaders() {
    if (!g_usable) return;
    if (g_loaded || g_refused)
        log_info("shader cache: %d programs loaded, %d refused by the driver, %d new", g_loaded, g_refused,
                 static_cast<int>(g_new.size()));
    if (g_new.empty()) return;
    clear_errors();
    for (const auto& [source, program] : g_new) {
        GLint size = 0;
        gl.GetProgramiv(program, GL_PROGRAM_BINARY_LENGTH, &size);
        if (size <= 0) continue;
        Binary b;
        b.bytes.resize(static_cast<size_t>(size));
        GLsizei written = 0;
        GLenum format = 0;
        gl.GetProgramBinary(program, size, &written, &format, b.bytes.data());
        if (glGetError() != GL_NO_ERROR || written <= 0) continue;
        b.format = format;
        b.bytes.resize(static_cast<size_t>(written));
        g_file[source] = std::move(b);
    }
    g_new.clear();
    // (written beside it first, so the file is never half written)
    const std::filesystem::path path = file_path();
    std::filesystem::path temp = path;
    temp += ".tmp";
    size_t total = sizeof(FileHead);
    {
        std::ofstream f(temp, std::ios::binary | std::ios::trunc);
        FileHead head;
        std::memcpy(head.magic, kMagic, sizeof(kMagic));
        head.driver = g_driver;
        f.write(reinterpret_cast<const char*>(&head), sizeof(head));
        for (const auto& [source, b] : g_file) {
            const u32 size = static_cast<u32>(b.bytes.size());
            const EntryHead e{source, XXH64(b.bytes.data(), size, source), b.format, size};
            f.write(reinterpret_cast<const char*>(&e), sizeof(e));
            f.write(reinterpret_cast<const char*>(b.bytes.data()), size);
            total += sizeof(e) + size;
        }
        f.close();
        if (f.fail()) {
            log_warn("shader cache: cannot write shader_cache.bin");
            std::error_code ec;
            std::filesystem::remove(temp, ec);
            return;
        }
    }
    std::error_code ec;
    std::filesystem::rename(temp, path, ec);
    if (ec) {
        log_warn("shader cache: cannot write shader_cache.bin (%s)", ec.message().c_str());
        std::filesystem::remove(temp, ec);
        return;
    }
    log_info("shader cache: %d programs (%.1f MB) written", static_cast<int>(g_file.size()),
             static_cast<double>(total) / 1048576.0);
}
