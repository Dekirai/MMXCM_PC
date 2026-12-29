// Replacement sound effects (sound_pack.h): the folder, the loader thread and the sounds heard last.
#include "platform/sound_pack.h"

#include "common/log.h"
#include "platform/audio.h"
#include "platform/audio_decoders.h"
#include "platform/dsp_ax.h"
#include "platform/host.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <system_error>
#include <thread>

namespace sound_pack {
namespace {

constexpr u32 kDspRate = 32028;  // the DSP's output rate (audio.cpp kRate)
constexpr int kFirstNumber = 2, kLastNumber = 516;  // the samples of the bank a_core
constexpr u32 kMaxSeconds = 30;                     // of a file
constexpr std::uintmax_t kMaxFileSize = 32u << 20;  // bytes of a file
constexpr size_t kMaxMemory = 64u << 20;            // bytes of all decoded files (about 17 minutes)
constexpr size_t kHeard = 12;                       // sounds in the list

std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

struct Sound {
    Pcm pcm;
    std::string file;  // its name
};

// The folder being read: `done` once the rest is final (the loader thread touches it only before).
struct Load {
    std::atomic<bool> done{false};
    std::atomic<bool> cancel{false};
    std::map<int, Sound> sounds;
    std::string status;
};

bool g_allowed = false;  // init: not an automated run, or --sound-pack
std::map<int, Sound> g_sounds;
std::shared_ptr<Load> g_load;  // null: nothing is being read
std::string g_status = "Off";

// "180", "180 menu cursor", "180_x", "180-x" -> 180; -1: not named by a number.
int number_of(const std::string& stem) {
    size_t n = 0;
    while (n < stem.size() && std::isdigit(static_cast<unsigned char>(stem[n]))) ++n;
    if (n == 0 || n > 6 || (n < stem.size() && stem[n] != ' ' && stem[n] != '_' && stem[n] != '-')) return -1;
    return std::atoi(stem.substr(0, n).c_str());
}

// A WAV file's format chunk holds plausible values (a damaged file can hold any number of channels or
// samples). Files of the other formats: true.
bool plausible(const std::vector<u8>& d) {
    const auto tag = [&d](size_t at, const char* name) { return std::equal(name, name + 4, d.begin() + static_cast<std::ptrdiff_t>(at)); };
    const auto number = [&d](size_t at, int bytes) {
        u32 v = 0;
        for (int i = 0; i < bytes; ++i) v |= static_cast<u32>(d[at + static_cast<size_t>(i)]) << (8 * i);
        return v;
    };
    if (d.size() < 12) return false;
    if (tag(0, "RIFX") || tag(0, "RF64") || tag(0, "riff") || tag(0, "FORM")) return false;  // (rare relatives of WAV)
    if (!tag(0, "RIFF")) return true;
    for (size_t at = 12; at + 8 <= d.size();) {
        const size_t size = number(at + 4, 4);
        if (tag(at, "fmt ")) {
            if (size < 16 || at + 24 > d.size()) return false;
            const u32 channels = number(at + 10, 2), rate = number(at + 12, 4), align = number(at + 20, 2);
            const u32 bits = number(at + 22, 2);
            return channels >= 1 && channels <= 8 && rate >= 1000 && rate <= 384000 && align >= 1 && bits <= 64;
        }
        if (size > d.size() - at - 8) return false;
        at += 8 + size + (size & 1);
    }
    return false;
}

// Decodes a file; null with the reason in `why`.
Pcm decode(const std::filesystem::path& path, size_t room, std::string& why) {
    log_info("sound pack: reading %s", utf8(path.filename()).c_str());  // (the last one if a decoder crashes)
    std::error_code ec;
    const std::uintmax_t size = std::filesystem::file_size(path, ec);
    if (ec || size == 0) {
        why = ec ? "it cannot be read" : "it is empty";
        return nullptr;
    }
    if (size > kMaxFileSize) {
        why = "it is larger than " + std::to_string(kMaxFileSize >> 20) + " MB";
        return nullptr;
    }
    std::vector<u8> data(static_cast<size_t>(size));
    std::ifstream in(path, std::ios::binary);
    if (!in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(size))) {
        why = "it cannot be read";
        return nullptr;
    }
    // (mono at the DSP's rate: miniaudio mixes the channels and resamples)
    ma_decoder decoder;
    const ma_decoder_config config = ma_decoder_config_init(ma_format_s16, 1, kDspRate);
    if (!plausible(data) || ma_decoder_init_memory(data.data(), data.size(), &config, &decoder) != MA_SUCCESS) {
        why = "it is no audio file the game can read (Ogg Vorbis, FLAC, WAV, MP3)";
        return nullptr;
    }
    auto pcm = std::make_shared<std::vector<s16>>();
    constexpr size_t kLimit = kMaxSeconds * kDspRate, kChunk = 16384;
    for (;;) {
        const size_t at = pcm->size();
        pcm->resize(at + kChunk);
        ma_uint64 got = 0;
        const ma_result result = ma_decoder_read_pcm_frames(&decoder, pcm->data() + at, kChunk, &got);
        pcm->resize(at + static_cast<size_t>(got));
        if (got < kChunk || result != MA_SUCCESS || pcm->size() > kLimit) break;
    }
    ma_decoder_uninit(&decoder);
    if (pcm->empty()) why = "it holds no sound";
    else if (pcm->size() > kLimit) why = "it is longer than " + std::to_string(kMaxSeconds) + " seconds";
    else if (pcm->size() * sizeof(s16) > room)
        why = "the sounds in use take " + std::to_string(kMaxMemory >> 20) + " MB already";
    if (!why.empty()) return nullptr;
    pcm->shrink_to_fit();
    return pcm;
}

// Reads the folder (on the loader thread).
void read_folder(Load& load, const std::filesystem::path& dir) {
    std::error_code ec;
    std::vector<std::filesystem::path> files;
    std::filesystem::directory_iterator it(dir, ec);
    for (; !ec && it != std::filesystem::directory_iterator(); it.increment(ec)) {
        std::error_code kind;
        const std::string ext = lower(utf8(it->path().extension()));
        if (it->is_regular_file(kind) && (ext == ".ogg" || ext == ".flac" || ext == ".wav" || ext == ".mp3"))
            files.push_back(it->path());
    }
    // (by name without the extension: 180.wav before "180 menu.wav")
    std::sort(files.begin(), files.end(), [](const auto& a, const auto& b) { return a.stem() < b.stem(); });
    size_t bytes = 0;
    int bad = 0;
    for (const std::filesystem::path& p : files) {
        if (load.cancel) return;
        const std::string name = utf8(p.filename());
        const int number = number_of(utf8(p.stem()));
        std::string why;
        Sound s;
        if (number < 0) why = "its name does not start with the number of a sound";
        else if (number < kFirstNumber || (number > kLastNumber && number < 1000))
            why = "no sound has this number (they go from 2 to 516)";
        else if (load.sounds.count(number)) why = "the sound has a file already, " + load.sounds[number].file;
        else s.pcm = decode(p, kMaxMemory - bytes, why);
        if (!s.pcm) {
            ++bad;
            log_warn("sound pack: %s is not used: %s", name.c_str(), why.c_str());
            continue;
        }
        bytes += s.pcm->size() * sizeof(s16);
        s.file = name;
        load.sounds[number] = std::move(s);
    }
    char line[160];
    const int n = static_cast<int>(load.sounds.size());
    std::snprintf(line, sizeof line, "%d sound%s replaced", n, n == 1 ? "" : "s");
    load.status = line;
    std::string numbers;
    for (const auto& [number, sound] : load.sounds) numbers += " " + std::to_string(number);
    log_info("sound pack: %s from %s (%.1f MB)%s%s", line, utf8(dir).c_str(), static_cast<double>(bytes) / (1 << 20),
             n ? ":" : "", numbers.c_str());
    if (bad) {
        std::snprintf(line, sizeof line, "; %d file%s cannot be used (mmxcm.log says why)", bad, bad == 1 ? "" : "s");
        load.status += line;
    }
}

void take_load() {
    if (!g_load || !g_load->done.load(std::memory_order_acquire)) return;
    g_sounds = std::move(g_load->sounds);
    g_status = g_load->status;
    g_load.reset();
}

// ---------------------------------------------------------------- the sounds heard last

struct Last {
    int number = 0;
    std::array<u16, kAxPbWords> pb{};  // as it started (play_again decodes the sample with it)
    u32 samples = 0;
    float seconds = 0.0f;
    bool loops = false;
};
std::vector<Last> g_last;  // the newest first

float volume(int percent) {
    const float v = static_cast<float>(std::clamp(percent, 0, 100)) / 100.0f;
    return v * v;  // (as snd_manual.cpp volume_q15)
}

}  // namespace

// ---------------------------------------------------------------- interface

void init() {
    const HostConfig& c = host_config();
    g_allowed = !c.automated || c.soundPackTest;
    rescan();
}

void rescan() {
    if (g_load) g_load->cancel = true;
    g_load.reset();
    g_sounds.clear();
    if (!g_allowed || !host_config().soundPack) {
        g_status = g_allowed ? "Off" : "Off in automated runs";
        return;
    }
    const std::filesystem::path dir = folder();
    std::error_code ec;
    if (!std::filesystem::is_directory(dir, ec)) {
        g_status = "No folder " + utf8(dir);
        return;
    }
    g_status = "Reading the files...";
    auto load = std::make_shared<Load>();
    g_load = load;
    const auto run = [load, dir] {
        read_folder(*load, dir);
        load->done.store(true, std::memory_order_release);
    };
    // (automated runs read it at once, so their sound is the same every run, unless --music-thread)
    bool threaded = !host_config().automated || host_config().musicThread;
    if (threaded) {
        try {
            std::thread(run).detach();
        } catch (const std::system_error&) {
            threaded = false;
        }
    }
    if (!threaded) run();
    take_load();
}

std::filesystem::path folder() {
    const HostConfig& c = host_config();
    if (c.soundFolder.empty()) return host_exe_dir() / "sounds";
    const std::filesystem::path p(std::u8string(c.soundFolder.begin(), c.soundFolder.end()));
    return p.is_absolute() ? p : host_exe_dir() / p;
}

std::string status() {
    take_load();
    return g_status;
}

Pcm start(int number, const u16* pb, u32 samples, bool loops) {
    take_load();
    const auto it = g_sounds.find(number);
    const Sound* sound = it == g_sounds.end() ? nullptr : &it->second;
    auto last = std::find_if(g_last.begin(), g_last.end(), [number](const Last& l) { return l.number == number; });
    if (last == g_last.end()) {
        if (g_last.size() < kHeard) g_last.emplace_back();
        last = g_last.end() - 1;
    }
    std::rotate(g_last.begin(), last, last + 1);
    Last& l = g_last.front();
    l.number = number;
    std::copy(pb, pb + kAxPbWords, l.pb.begin());
    l.samples = samples;
    const u32 ratio = static_cast<u32>(pb[83]) << 16 | pb[84];  // (samples of the sound for one of the DSP's, 16.16)
    l.seconds = ratio ? static_cast<float>(samples) * 65536.0f / static_cast<float>(ratio) / kDspRate : 0.0f;
    l.loops = loops;
    if (host_config().logSounds)
        log_info("sound: %d at frame %u, %.3f s%s%s%s", number, host_frame_count(), l.seconds, loops ? ", loops" : "",
                 sound ? ", " : "", sound ? sound->file.c_str() : "");
    return sound ? sound->pcm : nullptr;
}

std::vector<Heard> last_sounds() {
    take_load();
    std::vector<Heard> out;
    for (const Last& l : g_last) {
        const auto it = g_sounds.find(l.number);
        out.push_back({l.number, l.seconds, l.loops, it == g_sounds.end() ? std::string() : it->second.file});
    }
    return out;
}

void play_again(int number) {
    take_load();
    const auto l = std::find_if(g_last.begin(), g_last.end(), [number](const Last& x) { return x.number == number; });
    if (l == g_last.end()) return;
    const float mixed = ax_mix_volume(l->pb.data());
    const float gain = (mixed > 0.0f ? mixed : 0.5f) * volume(host_config().sfxVolume);
    const auto it = g_sounds.find(number);
    if (it != g_sounds.end()) {
        audio::preview(*it->second.pcm, kDspRate, gain);
        return;
    }
    u32 rate = 0;
    const std::vector<s16> pcm = ax_decode(l->pb.data(), std::min<u32>(l->samples, 10 * 48000), rate);
    audio::preview(pcm, rate, gain);
}

void frame() {
    for (const auto& [at, what] : host_config().testSoundPack) {
        if (static_cast<u32>(at) != host_frame_count()) continue;
        log_info("--test-sound-pack: frame %d: %s", at, what.c_str());
        if (what == "again") {
            if (!g_last.empty()) play_again(g_last.front().number);
            continue;
        }
        if (what != "rescan") host_config().soundPack = what != "off";
        rescan();
    }
}

}  // namespace sound_pack
