// Music packs (music_pack.h): the folder scan, the player that follows the game's muted BGM stream,
// and --list-music.
#include "platform/music_pack.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/memory.h"
#include "platform/audio_decoders.h"
#include "platform/discord_presence.h"
#include "platform/dsp_ax.h"
#include "platform/host.h"
#include "platform/story_bosses.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <system_error>
#include <thread>
#include <vector>

namespace music_pack {
namespace {

// The BGM table of the sound library (slib Stream_*: 32-byte entries indexed by the song id):
// +0 u16 channels (0 mono: a spoken line; 1 or 2: a stereo song), +8 the left (or mono) stream's
// file name, +12 the right one's. Only the stereo entries are music.
constexpr u32 kBgmTable = 0x803D48F0u;
constexpr int kMaxEntries = 4096;
// Where the game starts songs (for --list-music): the stage/area table of the field (field.h
// area_info; +0 s16 the area's song), the event battles (btl_core battle_tbl_set: 117 entries, their
// songs from story_bosses::original_song) and the songs the code names itself.
constexpr u32 kAreaTable = 0x802BDD08u;
constexpr u32 kEventBattles = 0x803242E8u;
constexpr int kEventBattleCount = 117;
constexpr u32 kDspRate = 32028;  // the DSP's output rate (audio.cpp kRate)
constexpr ma_uint32 kSeekPoints = 4096;  // an MP3's seek table: a point every 0.05 s of a 3 minute song

struct Note {
    int song;
    const char* where;
};
const Note kNotes[] = {
    {13, "random battles (chapters 1 to 6)"}, {28, "random battles (chapters 7 to 10)"},
    {16, "title screen"},                    {54, "chapter title"},
    {55, "game over"},                       {44, "staff roll"},
    {70, "save and load screens"},           {62, "battle results"},
    {64, "battle results"},                  {31, "escape countdown (chapter 2)"},
    {25, "dispatch desk"},                   {63, "boss battle results (second part)"},
};

std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

std::string dol_string(u32 address) {
    std::string s;
    for (u32 i = 0; i < 128 && dol::contains(address + i); ++i) {
        const char c = static_cast<char>(mem<u8>(address + i));
        if (!c) break;
        s += c;
    }
    return s;
}

// A stereo song of the BGM table: its id and its stream's name ("movie/BGM_STREAM/zako_battle_l.dsp"
// is "zako_battle").
struct Song {
    int id;
    std::string name;
    std::string file;
};

std::vector<Song> table_songs() {
    std::vector<Song> out;
    for (int id = 0; id < kMaxEntries; ++id) {
        const u32 e = kBgmTable + 32u * static_cast<u32>(id);
        if (!dol::contains(e + 31)) break;
        const u32 name = mem<u32>(e + 8);
        if (!dol::contains(name)) break;
        const std::string file = dol_string(name);
        if (file.rfind("movie/", 0) != 0) break;  // the end of the table
        if (mem<u16>(e) == 0) continue;  // mono: a spoken line
        std::string base = file.substr(file.find_last_of('/') + 1);
        base = lower(base.substr(0, base.find_last_of('.')));
        if (base.size() > 2 && base.compare(base.size() - 2, 2, "_l") == 0) base.resize(base.size() - 2);
        out.push_back({id, base, file});
    }
    return out;
}

// ---------------------------------------------------------------- the folder

struct File {
    std::filesystem::path audio;
    std::filesystem::path loop;  // <name>.txt, if there is one
};

bool g_allowed = false;            // init: not an automated run, or --music-pack
std::map<int, File> g_files;       // song id -> its file
std::set<int> g_failed;            // songs whose file could not be played (the original plays)
std::string g_status = "Off";

bool audio_extension(const std::string& ext) {
    return ext == ".ogg" || ext == ".flac" || ext == ".wav" || ext == ".mp3";
}

// Song ids for a file name without extension: a number ("13", "013") or a stream name.
std::vector<int> ids_for(const std::string& stem, const std::vector<Song>& songs) {
    std::vector<int> ids;
    if (!stem.empty() && stem.size() <= 4 && std::all_of(stem.begin(), stem.end(), [](char c) { return c >= '0' && c <= '9'; })) {
        const int id = std::atoi(stem.c_str());
        for (const Song& s : songs)
            if (s.id == id) ids.push_back(id);
        return ids;
    }
    for (const Song& s : songs)
        if (s.name == stem) ids.push_back(s.id);
    return ids;
}

bool same_file(const File& a, const File& b) { return a.audio == b.audio && a.loop == b.loop; }

void keep_player();

// Reads the folder into g_files; a song that plays keeps playing if its file stays the same
// (keep_player).
void scan_folder();

void scan() {
    scan_folder();
    keep_player();
}

void scan_folder() {
    g_files.clear();
    g_failed.clear();
    const HostConfig& c = host_config();
    if (!g_allowed) {
        g_status = "Off in automated runs";
        return;
    }
    if (!c.musicPack) {
        g_status = "Off";
        return;
    }
    const std::filesystem::path dir = folder();
    std::error_code ec;
    if (!std::filesystem::is_directory(dir, ec)) {
        g_status = "No such folder";  // (short: the settings menu shows the path, and a longer line would move its rows)
        return;
    }
    const std::vector<Song> songs = table_songs();
    std::map<std::string, std::filesystem::path> texts;  // lower-case stem -> .txt
    std::vector<std::filesystem::path> audio;
    for (const auto& entry : std::filesystem::directory_iterator(dir, ec)) {
        if (!entry.is_regular_file(ec)) continue;
        const std::filesystem::path p = entry.path();
        const std::string ext = lower(utf8(p.extension()));
        if (ext == ".txt") texts[lower(utf8(p.stem()))] = p;
        else if (audio_extension(ext)) audio.push_back(p);
    }
    std::sort(audio.begin(), audio.end());
    // numbered files win over named ones
    for (int pass = 0; pass < 2; ++pass) {
        for (const std::filesystem::path& p : audio) {
            const std::string stem = lower(utf8(p.stem()));
            const bool numbered = !stem.empty() && std::isdigit(static_cast<unsigned char>(stem[0]));
            if (numbered != (pass == 0)) continue;
            const std::vector<int> ids = ids_for(stem, songs);
            if (ids.empty()) {
                log_warn("music pack: %s names no song (see --list-music)", utf8(p.filename()).c_str());
                continue;
            }
            const auto text = texts.find(stem);
            for (int id : ids) {
                if (g_files.count(id)) {
                    if (pass == 1) continue;  // a numbered file replaces this song already
                    log_warn("music pack: song %03d has more than one file, %s is not used", id,
                             utf8(p.filename()).c_str());
                    continue;
                }
                g_files[id] = {p, text == texts.end() ? std::filesystem::path() : text->second};
            }
        }
    }
    char line[64];
    std::snprintf(line, sizeof(line), "%d song%s replaced", static_cast<int>(g_files.size()),
                  g_files.size() == 1 ? "" : "s");
    g_status = line;
    log_info("music pack: %s from %s", line, utf8(dir).c_str());
    for (const auto& [id, f] : g_files)
        log_info("music pack: song %03d <- %s%s", id, utf8(f.audio.filename()).c_str(),
                 f.loop.empty() ? "" : (" (" + utf8(f.loop.filename()) + ")").c_str());
}

// ---------------------------------------------------------------- the player

// An open file: its bytes, the decoder that reads them and its loop. It lives on the heap and
// never moves (the decoder points into itself and into the bytes).
struct Source {
    std::vector<u8> data;  // the whole file: the decoder reads from memory (random access for loops)
    ma_decoder decoder{};
    bool open = false;
    u64 loopStart = 0;     // output frames (at the DSP's rate)
    u64 loopEnd = 0;       // 0: the end of the file
    bool loop = true;
    float volume = 1.0f;
    Source() = default;
    Source(const Source&) = delete;
    Source& operator=(const Source&) = delete;
    ~Source() {
        if (open) ma_decoder_uninit(&decoder);
    }
};

// A file being opened on a thread of its own: reading a big file (and an MP3's seek table) takes
// long enough to hold up the game's frames. `done` once `source` is set (null: it cannot be played).
struct Load {
    std::atomic<bool> done{false};
    std::unique_ptr<Source> source;
};

struct Player {
    int song = -1;
    u32 instance = 0;
    File file;                       // the file of `song` (scan keeps the player while it stays)
    std::shared_ptr<Load> load;      // being opened (null: not)
    std::unique_ptr<Source> source;  // open (null: not yet, or not playable)
    u64 pos = 0;           // output frames (at the DSP's rate) since the file's start
    bool ended = false;    // loop off and the file is over
    std::vector<float> buffer;
};
Player g_player;

void close_player() {
    // (a load still running finishes on its thread and frees what it opened)
    g_player.load.reset();
    g_player.source.reset();
    g_player.song = -1;
    g_player.instance = 0;
    g_player.file = File{};
}

void keep_player() {
    if (g_player.song < 0) return;
    const auto it = g_files.find(g_player.song);
    const bool playing = g_player.source || g_player.load;
    if (playing && it != g_files.end() && same_file(it->second, g_player.file)) return;
    if (playing) log_info("music pack: song %03d stops (its file is no longer used)", g_player.song);
    close_player();
}

// A loop point: samples of the file, or seconds ("12.5s" or "12.5").
bool parse_point(const std::string& v, u32 rate, u64& out) {
    std::string s = lower(trim(v));
    if (s.empty()) return false;
    const bool seconds = s.back() == 's' || s.find('.') != std::string::npos;
    if (s.back() == 's') s.pop_back();
    char* end = nullptr;
    const double n = std::strtod(s.c_str(), &end);
    if (!end || *end != '\0' || n < 0) return false;
    out = static_cast<u64>(std::llround(seconds ? n * rate : n));
    return true;
}

// Reads <name>.txt: loop_start, loop_end (in the file's samples or seconds), loop, volume.
void read_loop_file(const std::filesystem::path& path, u32 rate, u64& start, u64& end, bool& loop, float& volume) {
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        const std::string t = trim(line.substr(0, line.find_first_of(";#")));  // (comments: ; or #)
        if (t.empty()) continue;
        const size_t eq = t.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = lower(trim(t.substr(0, eq))), value = trim(t.substr(eq + 1));
        bool ok = true;
        if (key == "loop_start") ok = parse_point(value, rate, start);
        else if (key == "loop_end") ok = parse_point(value, rate, end);
        else if (key == "loop") {
            const std::string v = lower(value);
            if (v == "off" || v == "0" || v == "no") loop = false;
            else if (v == "on" || v == "1" || v == "yes") loop = true;
            else ok = false;
        } else if (key == "volume") {
            char* stop = nullptr;
            const double n = std::strtod(value.c_str(), &stop);
            ok = stop && *stop == '\0' && n >= 0 && n <= 400;
            if (ok) volume = static_cast<float>(n / 100.0);
        } else {
            ok = false;
        }
        if (!ok) log_warn("music pack: %s: cannot read \"%s\"", utf8(path.filename()).c_str(), t.c_str());
    }
}

double milliseconds_since(std::chrono::steady_clock::time_point t) {
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
}

// Opens the file of `song` (on the loader thread, or at once in automated runs): null when it
// cannot be played.
std::unique_ptr<Source> open_source(const File& f, int song) {
    const auto started = std::chrono::steady_clock::now();
    // (the last line of the log if a decoder crashes)
    log_info("music pack: song %03d opens %s", song, utf8(f.audio.filename()).c_str());
    auto src = std::make_unique<Source>();
    // (one read of the whole file)
    std::ifstream in(f.audio, std::ios::binary | std::ios::ate);
    const std::streamoff size = in ? static_cast<std::streamoff>(in.tellg()) : 0;
    if (size > 0) {
        src->data.resize(static_cast<size_t>(size));
        in.seekg(0);
        if (!in.read(reinterpret_cast<char*>(src->data.data()), size)) src->data.clear();
    }
    if (src->data.empty()) {
        log_warn("music pack: cannot read %s; song %03d plays as in the game", utf8(f.audio).c_str(), song);
        return nullptr;
    }
    // (stereo float at the DSP's rate: miniaudio converts the channels and resamples; an MP3 gets a
    // seek table, so a loop jumps straight to loop_start instead of decoding the file up to it)
    ma_decoder_config config = ma_decoder_config_init(ma_format_f32, 2, kDspRate);
    config.seekPointCount = kSeekPoints;
    if (ma_decoder_init_memory(src->data.data(), src->data.size(), &config, &src->decoder) != MA_SUCCESS) {
        log_warn("music pack: %s is no audio file miniaudio reads (Ogg Vorbis, FLAC, WAV, MP3); song %03d plays as "
                 "in the game",
                 utf8(f.audio.filename()).c_str(), song);
        return nullptr;
    }
    src->open = true;
    ma_uint32 rate = 0, channels = 0;
    ma_data_source_get_data_format(src->decoder.pBackend, nullptr, &channels, &rate, nullptr, 0);
    if (!rate) rate = kDspRate;
    ma_uint64 length = 0;
    ma_decoder_get_length_in_pcm_frames(&src->decoder, &length);
    // loop points in the file's samples -> output frames
    u64 start = 0, end = 0;
    if (!f.loop.empty()) read_loop_file(f.loop, rate, start, end, src->loop, src->volume);
    src->loopStart = start * kDspRate / rate;
    src->loopEnd = end * kDspRate / rate;
    if (length && src->loopEnd > length) src->loopEnd = 0;
    if ((src->loopEnd && src->loopStart >= src->loopEnd) || (length && src->loopStart >= length)) {
        log_warn("music pack: %s: loop_start lies behind the loop end; the whole file loops",
                 utf8(f.loop.filename()).c_str());
        src->loopStart = 0;
        src->loopEnd = 0;
    }
    char loopEnd[32] = "";
    if (src->loopEnd)
        std::snprintf(loopEnd, sizeof(loopEnd), " to %.2f s", static_cast<double>(src->loopEnd) / kDspRate);
    log_info("music pack: song %03d plays %s (%u Hz, %u channel%s, %.1f s; %s from %.2f s%s; opened in %.1f ms)", song,
             utf8(f.audio.filename()).c_str(), rate, channels, channels == 1 ? "" : "s",
             static_cast<double>(length) / kDspRate, src->loop ? "loops" : "plays once",
             static_cast<double>(src->loopStart) / kDspRate, loopEnd, milliseconds_since(started));
    return src;
}

// Starts opening the player's file: on a thread of its own, so the game's frames go on meanwhile
// (the game's stream plays muted until the file is ready); automated runs open it at once, so their
// sound is the same every run (unless --music-thread).
void start_load() {
    auto load = std::make_shared<Load>();
    g_player.load = load;
    if (!host_config().automated || host_config().musicThread) {
        try {
            std::thread([load, file = g_player.file, song = g_player.song] {
                load->source = open_source(file, song);
                load->done.store(true, std::memory_order_release);
            }).detach();
            return;
        } catch (const std::system_error&) {
            // (no thread: it opens here)
        }
    }
    load->source = open_source(g_player.file, g_player.song);
    load->done.store(true, std::memory_order_release);
}

// The next `frames` frames of the file, looped as the loop points say (silence once a file that
// plays once is over).
void read_frames(float* out, int frames) {
    Player& p = g_player;
    Source& s = *p.source;
    int done = 0;
    for (int guard = 0; done < frames && guard < 8; ++guard) {
        if (p.ended) break;
        u64 want = static_cast<u64>(frames - done);
        if (s.loopEnd) want = std::min<u64>(want, s.loopEnd > p.pos ? s.loopEnd - p.pos : 0);
        ma_uint64 got = 0;
        if (want) ma_decoder_read_pcm_frames(&s.decoder, out + 2 * done, want, &got);
        done += static_cast<int>(got);
        p.pos += got;
        const bool atEnd = got < want || (s.loopEnd && p.pos >= s.loopEnd);
        if (!atEnd) continue;
        if (!s.loop) {
            p.ended = true;
            break;
        }
        const auto started = std::chrono::steady_clock::now();
        ma_decoder_seek_to_pcm_frame(&s.decoder, s.loopStart);
        // (automated runs: the time the jump took on the game thread)
        if (host_config().automated)
            log_info("music pack: song %03d loops to %.2f s (%.2f ms)", p.song,
                     static_cast<double>(s.loopStart) / kDspRate, milliseconds_since(started));
        p.pos = s.loopStart;
    }
    std::fill(out + 2 * done, out + 2 * frames, 0.0f);
}

}  // namespace

// ---------------------------------------------------------------- interface

void init() {
    const HostConfig& c = host_config();
    g_allowed = !c.automated || c.musicPackTest;
    scan();
}

void rescan() { scan(); }

std::filesystem::path folder() {
    const HostConfig& c = host_config();
    if (c.musicFolder.empty()) return host_exe_dir() / "music";
    const std::filesystem::path p(std::u8string(c.musicFolder.begin(), c.musicFolder.end()));
    return p.is_absolute() ? p : host_exe_dir() / p;
}

int song_count() { return static_cast<int>(g_files.size()); }

std::string status() { return g_status; }

bool replaces(int song) {
    return song >= 0 && !g_files.empty() && host_config().musicPack && g_files.count(song) && !g_failed.count(song);
}

void mix(int song, u32 instance, const AxTap& left, const AxTap& right, float gain, s16* stereo, int frames) {
    Player& p = g_player;
    if (!instance) return;  // the game's stream is not there yet
    if (song != p.song || instance != p.instance) {
        close_player();
        p.song = song;
        p.instance = instance;
        p.file = g_files.at(song);
        start_load();
    }
    if (p.load) {
        if (!p.load->done.load(std::memory_order_acquire)) return;  // still opening: the stream plays muted
        p.source = std::move(p.load->source);
        p.load.reset();
        p.pos = 0;
        p.ended = false;
        if (!p.source) {
            g_failed.insert(song);  // (the original plays from the next block on)
            return;
        }
    }
    if (!p.source || (!left.running && !right.running)) return;  // the game's stream holds: so does the file
    p.buffer.resize(2 * static_cast<size_t>(frames));
    read_frames(p.buffer.data(), frames);
    const float scale = 32768.0f * gain * p.source->volume;
    for (int i = 0; i < frames; ++i) {
        // the stream voices' volumes over the block: the left voice feeds the left bus (and the
        // right one in mono output), the right voice the right bus
        const float t = (static_cast<float>(i) + 0.5f) / static_cast<float>(frames);
        const auto vol = [t](const AxTap& v, int bus) { return v.start[bus] + (v.end[bus] - v.start[bus]) * t; };
        const float l = p.buffer[2 * i], r = p.buffer[2 * i + 1];
        const float outL = (l * vol(left, 0) + r * vol(right, 0)) * scale;
        const float outR = (l * vol(left, 1) + r * vol(right, 1)) * scale;
        stereo[2 * i] = static_cast<s16>(std::clamp(stereo[2 * i] + std::lrint(outL), -32768L, 32767L));
        stereo[2 * i + 1] = static_cast<s16>(std::clamp(stereo[2 * i + 1] + std::lrint(outR), -32768L, 32767L));
    }
}

void idle() {
    if (g_player.song < 0) return;
    if (g_player.source || g_player.load) log_info("music pack: song %03d stops", g_player.song);
    close_player();
}

std::string list_text() {
    const std::vector<Song> songs = table_songs();
    if (songs.empty()) return "";
    // where each song plays: field areas grouped by stage, event battles, fixed uses
    std::map<int, std::vector<std::string>> where;
    // (the stage of an area is the one its banner names: "Stage - Area"; areas of stage 0 belong to
    // other stages' places)
    std::map<int, std::vector<std::pair<std::string, std::vector<std::string>>>> fields;  // song -> stages
    for (int stage = 0; stage <= 10; ++stage) {
        for (int area = 1; area < 32; ++area) {
            const u32 info = mem<u32>(kAreaTable + 4u * static_cast<u32>(32 * stage + area));
            if (!dol::contains(info)) continue;
            const int song = mem<s16>(info);
            const std::string full = discord_presence::location(stage, area);
            const size_t dash = full.find(" - ");
            std::string place = dash == std::string::npos ? full : full.substr(0, dash);
            std::string name = dash == std::string::npos ? std::string() : full.substr(dash + 3);
            if (place.empty()) place = "stage " + std::to_string(stage);
            if (name.empty()) name = place;
            auto& stages = fields[song];
            auto it = std::find_if(stages.begin(), stages.end(), [&](const auto& e) { return e.first == place; });
            if (it == stages.end()) it = stages.insert(stages.end(), {place, {}});
            if (std::find(it->second.begin(), it->second.end(), name) == it->second.end()) it->second.push_back(name);
        }
    }
    for (const auto& [song, stages] : fields)
        for (const auto& [place, names] : stages) {
            std::string s = place + " (";
            for (size_t i = 0; i < names.size(); ++i) s += (i ? ", " : "") + names[i];
            where[song].push_back(s + ")");
        }
    // event battles: the bosses by name, the others counted (boss and song of the original game, also
    // while a game with shuffled story bosses is in play)
    std::map<int, std::pair<std::vector<std::string>, int>> battles;  // song -> bosses, other battles
    for (int b = 0; b < kEventBattleCount; ++b) {
        const u32 info = mem<u32>(kEventBattles + 4u * static_cast<u32>(b));
        if (!dol::contains(info)) continue;
        const std::string boss = discord_presence::event_boss(b);
        auto& e = battles[story_bosses::original_song(b)];
        if (boss.empty()) ++e.second;
        else if (std::find(e.first.begin(), e.first.end(), boss) == e.first.end()) e.first.push_back(boss);
    }
    for (const auto& [song, e] : battles) {
        std::string s;
        if (!e.first.empty()) {
            s = "boss battles vs. ";
            for (size_t i = 0; i < e.first.size(); ++i) s += (i ? ", " : "") + e.first[i];
        }
        if (e.second) {
            if (!s.empty()) s += "; ";
            s += std::to_string(e.second) + " other event battle" + (e.second == 1 ? "" : "s");
        }
        where[song].push_back(s);
    }
    for (const Note& n : kNotes) where[n.song].push_back(n.where);

    std::string out = "Song ids of the music (music packs: a file <id>.ogg, .flac, .wav or .mp3, or <name>.ogg ..., in the "
                      "folder music next to MMXCM_PC.exe)\n\n"
                      "id   name              plays\n";
    for (const Song& s : songs) {
        std::string text;
        for (const std::string& w : where[s.id]) text += (text.empty() ? "" : "; ") + w;
        if (text.empty()) text = "cut scenes and events (the game's scripts start it)";
        char head[64];
        std::snprintf(head, sizeof(head), "%03d  %-16s  ", s.id, s.name.c_str());
        out += head + text + "\n";
    }
    return out;
}

bool write_list(const std::filesystem::path& file) {
    const std::string text = list_text();
    std::error_code ec;
    if (file.has_parent_path()) std::filesystem::create_directories(file.parent_path(), ec);
    std::ofstream out;
    if (!text.empty()) out.open(file);  // (text mode: the line ends of the system)
    out << text;
    out.close();
    if (!out) {
        log_warn("music list: cannot write %s", utf8(file).c_str());
        return false;
    }
    log_info("music list: written to %s", utf8(file).c_str());
    return true;
}

int list_command(const std::string& file) {
    const std::string text = list_text();
    if (text.empty()) {
        std::fprintf(stderr, "--list-music: the BGM table was not found in main.dol\n");
        return 1;
    }
    if (!file.empty()) {
        const std::filesystem::path path(std::u8string(file.begin(), file.end()));
        if (!write_list(path)) {
            std::fprintf(stderr, "--list-music: cannot write %s\n", file.c_str());
            return 1;
        }
        std::printf("Song list written to %s\n", file.c_str());
    } else {
        std::fwrite(text.data(), 1, text.size(), stdout);
    }
    std::fflush(stdout);
    return 0;
}

}  // namespace music_pack
