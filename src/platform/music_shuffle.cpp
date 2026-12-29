// Music shuffle (music_shuffle.h): the pools, the drawing, the song files the game's stream loader
// gets, the change while a song plays and --list-music-shuffle.
#include "platform/music_shuffle.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/engine.h"
#include "game/memory.h"
#include "game/menu/menu.h"
#include "game/snd/snd.h"
#include "platform/discord_presence.h"
#include "platform/host.h"
#include "platform/music_pack.h"
#include "platform/settings.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <iterator>
#include <map>
#include <random>
#include <vector>

namespace music_shuffle {
namespace {

constexpr u32 kBgmTable = 0x803D48F0u;     // 32 bytes a song; +8 the left stream's file name
constexpr u32 kAreaTable = 0x802BDD08u;    // [32 * stage + area]: +0 s16 the area's song
constexpr u32 kEventBattles = 0x803242E8u;  // 117 pointers: +0 s16 the battle's song
constexpr int kEventBattleCount = 117;
constexpr u32 kBgmSong = 0x805AC4FAu;    // s16: the song the game plays (-1: none)
constexpr u32 kBgmLoading = 0x805AC4F0u;  // s16: a song's stream is being opened
constexpr u32 kStereoSlot = 0x803D48E8u;  // s32: the stereo stream's left slot (255: none) ...
constexpr u32 kSlots = 0x805A4820u;       // ... of these (384 bytes each; +376 == 1: it fades out)
constexpr int kSongs = 80;
constexpr int kSeeds = 999999;  // seeds are 1 to 999999

// The songs of the places and the songs they can get (named as the game's files).
struct Pool {
    const char* name;
    std::vector<int> own;    // the songs the game plays there
    std::vector<int> drawn;  // the songs they are drawn from
};
const Pool kPools[] = {
    // 0 to 9 the chapters, 10 the base, 11 the city, 30 fuan and 31 kincho in single areas, 65 the Sky
    // Room (a loop of 14 seconds: it is replaced, but no other area gets it); 32 anshin and 36 isamasi
    // are heard in scenes only. (31 is also the escape countdown, which keeps it: field.cpp)
    {"areas",
     {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 30, 31, 65},
     {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 30, 31, 32, 36}},
    // 13 and 28 the random battles, 27 and 35 event battles; 16 x, 18 axl, 21 sinamon and 22 spider2
    // are the characters' themes
    {"normal battles", {13, 27, 28, 35}, {13, 16, 18, 21, 22, 27, 28}},
    // 14 most bosses, 15, 48 and 26 Redips, 23 the commanders, 24 and 29 Epsilon, 16 x, 17 zero,
    // 19 massimo and 20 marino in single battles, 71 the hidden bosses
    {"boss battles",
     {14, 15, 16, 17, 19, 20, 23, 29, 48, 71},
     {14, 15, 17, 19, 20, 23, 24, 26, 29, 48, 71}},
};

using Table = std::array<s16, kSongs>;

// splitmix64: the same numbers on every PC and in every version (the seed is kept in settings.ini)
struct Random {
    u64 state;
    u32 below(u32 n) {
        u64 z = (state += 0x9E3779B97F4A7C15ull);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return static_cast<u32>((z ^ (z >> 31)) >> 32) % n;
    }
};

// The drawing of a seed: song -> the song that plays instead (itself outside the pools).
Table draw(int seed) {
    Table t;
    for (int i = 0; i < kSongs; ++i) t[static_cast<size_t>(i)] = static_cast<s16>(i);
    Random random{static_cast<u64>(seed)};
    for (const Pool& p : kPools) {
        std::vector<int> songs = p.drawn;
        for (bool own = true; own;) {  // (again until no place has drawn its own song: 2.7 times on average)
            for (size_t i = songs.size() - 1; i > 0; --i) std::swap(songs[i], songs[random.below(static_cast<u32>(i + 1))]);
            own = false;
            for (size_t i = 0; i < p.own.size(); ++i) own = own || songs[i] == p.own[i];
        }
        for (size_t i = 0; i < p.own.size(); ++i) t[static_cast<size_t>(p.own[i])] = static_cast<s16>(songs[i]);
    }
    return t;
}

bool g_ready = false;
int g_tableSeed = 0;
Table g_table;

const Table& table() {
    const int seed = host_config().musicShuffleSeed;
    if (!g_ready || g_tableSeed != seed) {
        g_table = draw(seed);
        g_tableSeed = seed;
        g_ready = true;
    }
    return g_table;
}

Start g_next = Start::Place;
bool g_place[kSongs] = {};  // the song's last start was a place's
int g_loadedSong = -1;      // the song whose files were opened last ...
int g_loadedFile = -1;      // ... and the song they belong to
task_st* g_change = nullptr;  // frame()'s start task while the song it changes fades out
constexpr u32 kChangeMark = 0x4D534846u;  // (at +60 of that task, which streamstart does not use)

bool valid(int song) { return song >= 0 && song < kSongs; }

// The song whose files `song` plays now.
int wanted(int song) {
    if (!valid(song) || !host_config().musicShuffle || !g_place[song]) return song;
    return table()[static_cast<size_t>(song)];
}

// The song's name: its stream's file name without "_l.dsp".
std::string name(int song) {
    if (!valid(song)) return {};
    const u32 text = mem<u32>(kBgmTable + 32u * static_cast<u32>(song) + 8);
    std::string s;
    for (u32 i = 0; i < 64 && dol::contains(text + i); ++i) {
        const char c = static_cast<char>(mem<u8>(text + i));
        if (!c) break;
        s += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    s = s.substr(s.find_last_of('/') + 1);
    if (s.size() > 6 && s.compare(s.size() - 6, 6, "_l.dsp") == 0) s.resize(s.size() - 6);
    return s;
}

int new_seed() {
    std::random_device device;
    return 1 + static_cast<int>(device() % static_cast<unsigned>(kSeeds));
}

// frame()'s start task still waits for the end of the song it changes.
bool changing() {
    return g_change && g_change->func == streamstart && g_change->at<u32>(60) == kChangeMark && g_change->mode == 2;
}

void set_seed(int seed) {
    host_config().musicShuffleSeed = seed;
    settings::changed("music_shuffle_seed");
}

}  // namespace

// ---------------------------------------------------------------- hooks

void next_start(Start kind) { g_next = kind; }

void started(int song) {
    const Start kind = g_next;
    g_next = Start::Place;
    if (valid(song) && kind != Start::Keep) g_place[song] = kind == Start::Place;
    if (valid(song) && changing()) {  // the game wants a song itself now
        kill_task(g_change);
        g_change = nullptr;
    }
}

bool must_reload(int song) { return song == g_loadedSong && wanted(song) != g_loadedFile; }

int load(int song) {
    g_loadedSong = song;
    g_loadedFile = wanted(song);
    if (g_loadedFile != song)
        log_info("music shuffle: song %03d %s plays %03d %s", song, name(song).c_str(), g_loadedFile,
                 name(g_loadedFile).c_str());
    return g_loadedFile;
}

int heard(int song) { return song == g_loadedSong ? g_loadedFile : song; }

// ---------------------------------------------------------------- settings

void init() {
    if (host_config().musicShuffle && !host_config().musicShuffleSeed) set_seed(new_seed());
}

void shuffle_again() {
    const Table now = table();
    int seed = 0;
    for (int tries = 0; tries < 2000; ++tries) {  // (until no place keeps the song it has now)
        do seed = new_seed();
        while (seed == host_config().musicShuffleSeed);
        const Table t = draw(seed);
        bool same = false;
        for (const Pool& p : kPools)
            for (int song : p.own) same = same || t[static_cast<size_t>(song)] == now[static_cast<size_t>(song)];
        if (!same) break;
    }
    set_seed(seed);
}

std::string now_playing() {
    if (!dol::contains(kBgmTable)) return {};
    const int song = mem<s16>(kBgmSong), file = heard(song);
    if (!valid(song) || file == song) return {};
    char text[128];
    std::snprintf(text, sizeof text, "song %03d (%s) instead of %03d (%s)", file, name(file).c_str(), song, name(song).c_str());
    return text;
}

void frame() {
    for (const auto& [at, seed] : host_config().testMusicShuffle) {
        if (static_cast<u32>(at) != host_frame_count()) continue;
        log_info("--test-music-shuffle: frame %d: %s", at, seed ? "on" : "off");
        host_config().musicShuffle = seed != 0;
        if (seed) host_config().musicShuffleSeed = seed;
    }
    if (g_change && !changing()) g_change = nullptr;
    const int song = g_loadedSong < 0 ? -1 : mem<s16>(kBgmSong);
    if (g_change || !valid(song) || !must_reload(song) || mem<s16>(kBgmLoading)) return;  // (being opened: later)
    const u32 slot = mem<u32>(kStereoSlot);
    if (slot >= 4 || mem<u8>(kSlots + 384 * slot + 376) == 1 || !Stream_Check(2)) return;  // (it ends anyway)
    // as the game changes from one song to another: a fade, then the start task waits for its end
    // (streamstart's step 2: Stream_Check, Stream_Load_Task_Stereo until the new stream opens)
    log_info("music shuffle: song %03d changes to %03d", song, wanted(song));
    Stream_FadeOut_Stereo(400);
    task_st* t = make_task(streamstart, nullptr, 0x242EFFFFu);
    t->mode = 2;
    t->at<s32>(32) = 0;
    t->at<u16>(40) = static_cast<u16>(song);
    t->at<u16>(42) = 2;
    t->at<u32>(60) = kChangeMark;
    g_change = t;
}

// ---------------------------------------------------------------- --list-music-shuffle

int list_command(int seed) {
    if (!dol::contains(kBgmTable)) {
        std::fprintf(stderr, "--list-music-shuffle: the BGM table was not found in main.dol\n");
        return 1;
    }
    const Table t = draw(seed);
    const auto line = [&t](const char* kind, const std::string& place, int song, bool original) {
        const int file = original || !valid(song) ? song : t[static_cast<size_t>(song)];
        std::printf("%-14s %-62s %03d %-15s -> %03d %-15s %s\n", kind, place.c_str(), song, name(song).c_str(), file,
                    name(file).c_str(), file == song ? "original" : "");
    };
    std::printf("Drawing %d: every place that starts a song, its own song and the one it plays\n", seed);
    for (int stage = 0; stage <= 10; ++stage)
        for (int area = 1; area < 32; ++area) {
            const u32 info = mem<u32>(kAreaTable + 4u * static_cast<u32>(32 * stage + area));
            if (!dol::contains(info)) continue;
            const std::string text = discord_presence::location(stage, area);
            line("area", std::to_string(stage) + "/" + std::to_string(area) + " " + text, mem<s16>(info), false);
        }
    line("battle", "random battles, chapters 1 to 6", 13, false);
    line("battle", "random battles, chapters 7 to 10", 28, false);
    for (int b = 0; b < kEventBattleCount; ++b) {
        const u32 info = mem<u32>(kEventBattles + 4u * static_cast<u32>(b));
        if (!dol::contains(info)) continue;
        const std::string boss = discord_presence::event_boss(b);
        line("battle", "event battle " + std::to_string(b) + (boss.empty() ? "" : " vs. " + boss), mem<s16>(info), false);
    }
    line("field", "chapter 2, after the escape countdown", 1, false);
    line("field", "back from the dispatch desk", 10, false);
    line("field", "back from the Sky Room's screens", 65, false);
    line("field", "chapter 2, the escape countdown", 31, true);
    line("title", "title screen", 16, true);
    line("title", "chapter title", 54, false);
    line("title", "game over", 55, false);
    line("title", "staff roll", 44, false);
    line("menu", "save and load screens", 70, false);
    line("menu", "dispatch desk", 25, false);
    line("battle", "results", 62, false);
    line("battle", "results after a boss", 64, false);
    line("battle", "results after a boss, second part", 63, false);
    for (int song = 0; song < kSongs; ++song)
        if (song != 50 && song != 51) line("scene", "a cut scene or the Sky Room's music list with this song", song, true);

    // the drawing's rules over many seeds
    int faults = 0;
    std::map<std::pair<int, int>, int> counts;
    constexpr int kChecked = 20000;
    for (int s = 1; s <= kChecked; ++s) {
        const Table d = draw(s);
        std::vector<int> used;
        for (const Pool& p : kPools)
            for (int song : p.own) {
                const int file = d[static_cast<size_t>(song)];
                if (file == song || std::find(p.drawn.begin(), p.drawn.end(), file) == p.drawn.end() ||
                    std::find(used.begin(), used.end(), file) != used.end())
                    ++faults;
                used.push_back(file);
                ++counts[{song, file}];
            }
        for (int song = 0; song < kSongs; ++song)
            if (d[static_cast<size_t>(song)] != song &&
                std::none_of(std::begin(kPools), std::end(kPools), [song](const Pool& p) {
                    return std::find(p.own.begin(), p.own.end(), song) != p.own.end();
                }))
                ++faults;
    }
    int least = kChecked, most = 0;
    for (const auto& [pair, n] : counts) {
        least = std::min(least, n);
        most = std::max(most, n);
    }
    std::printf("%d drawings checked: %d faults; %zu pairs of songs, each drawn %d to %d times\n", kChecked, faults,
                counts.size(), least, most);
    std::fflush(stdout);
    log_info("--list-music-shuffle: seed %d, %d faults", seed, faults);
    return faults ? 1 : 0;
}

}  // namespace music_shuffle
