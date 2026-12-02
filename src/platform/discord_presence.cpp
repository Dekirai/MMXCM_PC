// Discord Rich Presence of the running game (discord_presence.h). Every 30 frames the host loop
// reads what the game shows:
// - the task list: gamemain (in game), the title, the logos and the opening movie (game_task);
// - in game, the mode switch g_gameMode: chapter title, chapter clear, cutscene, world map, field,
//   battle, ending, credits, game over; in the field the menu, the map (g_pauseCount) and the
//   shop and save screens (their tasks);
// - the location as the game's own area banner names it (disp_stage_name: the stage/area table at
//   0x802EF474 into the namstage and nammap dictionaries; a cutscene's own stage and area);
// - the chapter (g_scenario), the party (count at 0x804A3294, character ids after it) and the
//   leader's level (status block 0x804A2CA8 + 212 * id);
// - the boss of an event battle (the battle table at 0x803242E8, as btl_boss_out names it).
// Area, stage and boss names come from the dictionaries in files/data/common{E,F,G}.arc, read once
// from the disc files (English, or the language the game runs in); the chapter titles exist only
// as pictures and are written out below. Everything here reads game memory, nothing writes it, and
// no game function with a side effect is called: the game runs exactly as without it.
#include "platform/discord_presence.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/field.h"
#include "game/game.h"
#include "game/memory.h"
#include "platform/discord_rpc.h"
#include "platform/host.h"

#include <cctype>
#include <ctime>
#include <fstream>
#include <optional>
#include <string>
#include <vector>

namespace discord_presence {
namespace {

constexpr const char* kAppId = "1575242104056184992";  // the Discord application "Mega Man X Command Mission"
constexpr const char* kGameName = "Mega Man X Command Mission";
constexpr const char* kLargeImage = "logo";  // the application's art asset
constexpr const char* kDot = " \xC2\xB7 ";   // " · " between the parts of a line
constexpr int kSampleFrames = 30;            // the game state is read every 30 frames
constexpr int kHoldSamples = 3;              // a new text counts once 3 samples in a row agree (~1 s)

// ---------------------------------------------------------------- names

// (the order of discord_presence::NameList; the enemy lexicon reads the item lists and namcap too)
enum Dic { kEnemies, kStages, kAreas, kItems, kWeapons, kForceMetals, kSubWeapons, kSpecialItems, kCaptions, kDicCount };
const char* const kDicNames[kDicCount] = {"namenemy", "namstage", "nammap",  "namitem", "nambuki",
                                          "namforce", "namsubw",  "namspitm", "namcap"};

struct Names {
    bool loaded = false;
    std::vector<std::string> dic[kDicCount];
    const std::string& get(Dic d, int i) const {
        static const std::string none;
        return i >= 0 && i < static_cast<int>(dic[d].size()) ? dic[d][i] : none;
    }
};
Names g_names[3];  // English, French, German: common{E,F,G}.arc

// The playable characters by id (namplay 0..6, the same in every language).
const char* const kCharacters[7] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

// The chapter titles (s_title textures title1..title10 of s_title{E,F,G}.arc).
const char* const kChapterTitles[3][10] = {
    {"Infiltrate Giga City!", "Recapture Central Tower!", "The Paper Hero", "Gaudile Laboratory",
     "Maverick Hunters Join Forces", "The Meaning of Friendship", "Block Transmissions!", "The Ultimate Weapon",
     "When Giants Duel", "In the name of JUSTICE"},
    {"Infiltrez la Méga Cité !", "Reprenez la Tour Centrale !", "Le Héros en papier", "Laboratoire de Gaudile",
     "Les forces compactes des Maverick Hunters", "Le Sens de l'amitié", "Bloquez les transmissions !",
     "L'Arme suprême", "Un duel de géants", "Au nom de la JUSTICE"},
    {"Infiltriere Giga-Stadt!", "Erobere den Hauptturm!", "Der Papierheld", "Gaudile-Labor",
     "Maverick-Jäger tun sich zusammen", "Was Freundschaft bedeutet", "Transmissionen blocken!",
     "Die ultimative Waffe", "Duell der Giganten", "Im Namen der GERECHTIGKEIT"},
};

u16 be16(const u8* p) { return static_cast<u16>(p[0] << 8 | p[1]); }
u32 be32(const u8* p) { return static_cast<u32>(p[0]) << 24 | static_cast<u32>(p[1]) << 16 | p[2] << 8 | p[3]; }

void put_utf8(std::string& s, unsigned cp) {
    if (cp < 0x80) {
        s += static_cast<char>(cp);
    } else {  // (the codes below reach U+00FF at most)
        s += static_cast<char>(0xC0 | (cp >> 6));
        s += static_cast<char>(0x80 | (cp & 0x3F));
    }
}

// One character code of a dictionary entry (mdlware_text.cpp): digits and letters in the game's own
// order, the Latin-1 letters in the slots the European fonts give them, a little punctuation.
// Control codes and button icons have no text.
void append_code(std::string& s, u16 code) {
    if (code == 0x8B00 || code == 0x8C00) {  // half and full width space
        s += ' ';
        return;
    }
    if (code & 0x8000) return;
    const unsigned c = code & 0xFFF;
    if (c >= 0x092 && c <= 0x09B) s += static_cast<char>('0' + (c - 0x092));
    else if (c >= 0x09C && c <= 0x0B5) s += static_cast<char>('A' + (c - 0x09C));
    else if (c >= 0x0B6 && c <= 0x0CF) s += static_cast<char>('a' + (c - 0x0B6));
    else if (c >= 0x0D2 && c <= 0x111) put_utf8(s, 0xC0 + (c - 0x0D2));
    else {
        switch (c) {
        case 0x02: s += ','; break;
        case 0x03: s += '.'; break;
        case 0x05: s += ':'; break;
        case 0x06: s += ';'; break;
        case 0x07: s += '?'; break;
        case 0x08: s += '!'; break;
        case 0x1D: s += '/'; break;
        case 0x24: case 0x25: s += '\''; break;
        case 0x26: case 0x27: s += '"'; break;
        case 0x28: s += '('; break;
        case 0x29: s += ')'; break;
        case 0x3A: s += '+'; break;
        case 0x3B: s += '-'; break;
        case 0x49: put_utf8(s, 0xB0); break;  // degree sign
        case 0x51: s += '%'; break;
        case 0x53: s += '&'; break;
        default: break;
        }
    }
}

std::string trim(std::string s) {
    while (!s.empty() && s.back() == ' ') s.pop_back();
    size_t a = 0;
    while (a < s.size() && s[a] == ' ') ++a;
    return s.substr(a);
}

// A dictionary chunk (type 0x10): {be u32 info offset, be u32 codes offset, be u16 count} relative
// to its start; info holds {be s16 first code, be s16 code count} per entry.
void parse_dictionary(const std::vector<u8>& d, std::vector<std::string>& out) {
    if (d.size() < 10) return;
    const u32 info = be32(&d[0]), codes = be32(&d[4]);
    const u16 count = be16(&d[8]);
    out.reserve(count);
    for (u32 e = 0; e < count; ++e) {
        std::string s;
        const size_t rec = info + 4u * e;
        if (rec + 4 <= d.size()) {
            const s16 first = static_cast<s16>(be16(&d[rec])), n = static_cast<s16>(be16(&d[rec + 2]));
            for (s16 i = 0; first >= 0 && i < n; ++i) {
                const size_t at = codes + 2u * (static_cast<size_t>(first) + i);
                if (at + 2 > d.size()) break;
                append_code(s, be16(&d[at]));
            }
        }
        out.push_back(trim(s));
    }
}

// The chunk name packed by name2id: the first character in the lowest byte.
std::string chunk_name(u64 id) {
    std::string s;
    for (; id; id >>= 8) s += static_cast<char>(id & 0xFF);
    return s;
}

// Reads the dictionaries of common{E,F,G}.arc: 32-byte chunk headers {be u64 name, be u16 more,
// be u16 type, be u32 size, 16 bytes}, each followed by its data. Only the headers and the
// dictionaries of kDicNames are read.
const char* const kNameFiles[3] = {"data/commonE.arc", "data/commonF.arc", "data/commonG.arc"};

bool load_names(int lang, Names& out) {
    std::ifstream f(host_disc_path(kNameFiles[lang]), std::ios::binary);
    if (!f) return false;
    f.seekg(0, std::ios::end);
    const u64 size = static_cast<u64>(f.tellg());
    int found = 0;
    for (u64 off = 0; off + 32 <= size && found < kDicCount;) {
        u8 h[32];
        f.seekg(static_cast<std::streamoff>(off));
        if (!f.read(reinterpret_cast<char*>(h), sizeof(h))) break;
        const u64 id = static_cast<u64>(be32(h)) << 32 | be32(h + 4);
        const u16 more = be16(h + 8), type = be16(h + 10);
        const u32 length = be32(h + 12);
        const u64 at = off + 32;
        if (type == 0x10 && at + length <= size) {
            const std::string name = chunk_name(id);
            for (int d = 0; d < kDicCount; ++d) {
                if (name != kDicNames[d] || !out.dic[d].empty()) continue;
                std::vector<u8> data(length);
                f.seekg(static_cast<std::streamoff>(at));
                if (!f.read(reinterpret_cast<char*>(data.data()), length)) return false;
                parse_dictionary(data, out.dic[d]);
                ++found;
            }
        }
        off = at + length;
        if (!more) break;
    }
    return found == kDicCount;
}

const Names& names_for(int lang) {
    Names& n = g_names[lang];
    if (!n.loaded) {
        n.loaded = true;  // (once: a missing file is not read again every sample)
        if (!load_names(lang, n))
            log_warn("discord: the names in files/%s could not be read; the presence shows no area names",
                     kNameFiles[lang]);
    }
    return n;
}

// ---------------------------------------------------------------- game state

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head, [1] list tail
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kShopTask = 0x800D2FBCu;  // shop
// memcard00 and the steps of the save screen it switches between (mc_open, mc_save, ...)
constexpr u32 kSaveTasks[] = {0x800B0F94u, 0x800B11ACu, 0x800B222Cu, 0x800B25C8u, 0x800B290Cu,
                              0x800B3094u, 0x800B3488u, 0x800B3BACu, 0x800B49D8u, 0x800B58C8u,
                              0x800B5C28u, 0x800B6098u};

// What a task's function is: an original address (not run yet) or the reconstructed function.
bool task_is(const task_st* t, u32 address) {
    const std::uintptr_t f = reinterpret_cast<std::uintptr_t>(t->func);
    return f == address || reinterpret_cast<void*>(t->func) == gc_function(address);
}

struct Tasks {
    const task_st* gamemain = nullptr;  // prio 0x24000000: in game (gamemain.cpp)
    const task_st* title = nullptr;     // 0x23000000: title_task
    const task_st* top = nullptr;       // 0x20000000: game_task (mode 2: opening movie) or the debug menus
    bool shop = false;
    bool saving = false;
};

Tasks scan_tasks() {
    Tasks r;
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        switch (t->prio) {
        case 0x24000000u: r.gamemain = t; break;
        case 0x23000000u: r.title = t; break;
        case 0x20000000u: r.top = t; break;
        default: break;
        }
        // (only looked at in the field: the title's load screen is a memcard task too)
        if (task_is(t, kShopTask)) r.shop = true;
        for (u32 a : kSaveTasks)
            if (task_is(t, a)) r.saving = true;
    }
    return r;
}

struct Member {
    int id;
    int level;
};

// The party (battle.cpp pl_add / pl_del): the first three fight, the others wait.
std::vector<Member> read_party() {
    std::vector<Member> out;
    const int count = mem<u8>(0x804A3294u);
    if (count > 7) return out;
    for (int i = 0; i < count; ++i) {
        const int id = mem<s8>(0x804A3295u + i);
        if (id < 0 || id > 6) continue;
        out.push_back({id, mem<s32>(0x804A2CA8u + 212u * static_cast<u32>(id))});
    }
    return out;
}

// The stage and area names of the game's area banner (minimap.cpp disp_stage_name).
void location_names(const Names& n, s32 stage, s32 area, std::string& stageName, std::string& areaName) {
    int st = -1, mp = -1;
    if (stage >= 0 && stage <= 10 && area >= 1 && area <= 32) {
        const u32 row = 0x802EF474u + 128u * static_cast<u32>(stage);
        const u32 e = row + 4u * static_cast<u32>(area - 1);
        st = mem<s16>(e);
        mp = check_flag(747) ? mem<s16>(row + 2) : mem<s16>(e + 2);
    }
    if (st < 0 && stage >= 1 && stage <= 11) st = stage;
    stageName = n.get(kStages, st);
    areaName = n.get(kAreas, mp);
}

// "a<sep>b", or the one that is not empty.
std::string join(const std::string& a, const std::string& b, const char* sep = kDot) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    return a + sep + b;
}

// "Lagrano Ruins - Entrance Hall"
std::string location_text(const Names& n, s32 stage, s32 area) {
    std::string stageName, areaName;
    location_names(n, stage, area, stageName, areaName);
    if (areaName == stageName) areaName.clear();
    return join(stageName, areaName, " - ");
}

std::string stage_text(const Names& n, s32 stage, s32 area) {
    std::string stageName, areaName;
    location_names(n, stage, area, stageName, areaName);
    return stageName;
}

// The boss of an event battle (g_gameMode2 = 0x10000000 | battle), as btl_boss_out names it in the
// boss's defeat message; empty for random encounters and event battles without a boss.
std::string boss_name(const Names& n, s32 mode2) {
    if (mode2 == -1 || !(mode2 & 0x10000000)) return {};
    const s32 battle = mode2 & 0x0FFFFFFF;
    if (battle > 116) return {};
    const u32 info = mem<u32>(0x803242E8u + 4u * static_cast<u32>(battle));
    if (!dol::contains(info) || !dol::contains(info + 40)) return {};
    const int slot = mem<s8>(info + 17);
    if (slot < 0 || slot >= 8) return {};
    return n.get(kEnemies, mem<s16>(info + 20 + 2 * static_cast<u32>(slot)));
}

std::string chapter_label(int chapter) { return chapter == 10 ? "Final Chapter" : "Chapter " + std::to_string(chapter); }

// "Lv. 12 · X, Zero, Axl": the leader's level, then the fighting party (the first three)
std::string party_text(const std::vector<Member>& party) {
    if (party.empty()) return {};
    std::string names;
    for (size_t i = 0; i < party.size() && i < 3; ++i) names = join(names, kCharacters[party[i].id], ", ");
    const int level = party[0].level;
    return level >= 1 && level <= 99 ? join("Lv. " + std::to_string(level), names) : names;
}

// ---------------------------------------------------------------- the presence

bool g_allowed = false;  // this run may connect at all (never an automated one, but --discord-test)
bool g_on = false;       // the client runs
bool g_testLog = false;  // log every presence handed to the client (--discord-test / --discord-pipe)
std::string g_pipeBase = "discord-ipc-";
int g_intervalMs = 5000;  // least time between two activities (--discord-interval with a test pipe)
int64_t g_start = 0;     // the elapsed timer: the game's start, constant for the session
bool g_titleSeen = false;  // the title was shown: the logos and the movie after it are its attract loop
int g_frames = 0;
std::optional<discord::Presence> g_shown;    // handed to the client
std::optional<discord::Presence> g_pending;  // a new text waiting to stay the same for a second
int g_pendingSamples = 0;

// The presence of the current frame, or nothing for a transition (the previous text stays).
std::optional<discord::Presence> build() {
    const HostConfig& c = host_config();
    const int lang = c.discordNames == 1 && g_language >= 0 && g_language <= 2 ? g_language : 0;
    const Names& n = names_for(lang);
    const Tasks tasks = scan_tasks();
    discord::Presence p;
    p.largeImage = kLargeImage;
    p.largeText = kGameName;
    p.startUnix = g_start;
    const std::vector<Member> party = read_party();
    const std::string partyLine = party_text(party);

    if (!tasks.gamemain) {
        if (tasks.title) {
            p.details = "Title screen";
            g_titleSeen = true;
        } else if (g_bootTarget == 4) {  // --boot 4: the debug battle runs without gamemain
            p.details = "In battle";
            p.state = partyLine;
        } else if (g_bootTarget != 0 && tasks.top) {
            p.details = "Debug menu";
        } else if (tasks.top && tasks.top->mode == 2) {
            p.details = "Watching the opening movie";
        } else {
            // the memory card check and the logos; once the title was shown, the logos of its attract
            // loop (title, logos, opening movie, title)
            p.details = g_titleSeen ? "Title screen" : "Starting the game";
        }
        return p;
    }

    const int chapter = g_scenario >= 1 && g_scenario <= 10 ? g_scenario : 0;
    const std::string chapterLine = chapter ? chapter_label(chapter) : std::string();
    if (chapter) p.largeText = chapter_label(chapter) + ": " + kChapterTitles[lang][chapter - 1];
    const s32 mode2 = g_gameMode2;
    switch (g_gameMode) {
    case 0: {  // chapter title (s_title): g_gameMode2 is the chapter
        const int ch = mode2 >= 1 && mode2 <= 10 ? mode2 : chapter;
        p.details = ch ? chapter_label(ch) + ": " + kChapterTitles[lang][ch - 1] : "Chapter title";
        p.state = partyLine;
        break;
    }
    case 1: {  // chapter clear (s_result): g_gameMode2 is the chapter cleared - 1
        const int ch = mode2 >= 0 && mode2 <= 9 ? mode2 + 1 : chapter;
        p.details = ch ? chapter_label(ch) + " cleared" : "Chapter cleared";
        p.state = partyLine;
        break;
    }
    case 2:  // thank-you screen
    case 3:  // ending movie
        p.details = "Watching the ending";
        break;
    case 4: {  // cutscene: g_gameMode2 is the demo; its own stage and area (g_stage is stale)
        s32 stage = -1, area = -1;
        if (mode2 >= 0 && mode2 <= 104) {
            const u32 demo = mem<u32>(0x802C3958u + 4u * static_cast<u32>(mode2));
            if (dol::contains(demo)) {
                stage = mem<s16>(demo + 20);
                area = mem<s16>(demo + 22);
            }
        }
        p.details = "Watching a cutscene";
        p.state = join(chapterLine, stage_text(n, stage, area));
        break;
    }
    case 5:  // world map / teleport selection
        p.details = "On the world map";
        p.state = join(chapterLine, partyLine);
        break;
    case 6:  // demoview: the cutscene viewer of X's room
        p.details = "Watching a cutscene";
        p.state = chapterLine;
        break;
    case 7: {  // field
        const std::string where = location_text(n, g_stage, g_area);
        p.details = where.empty() ? "Exploring" : where;
        if (tasks.shop) p.state = join("Shopping", chapterLine);
        else if (tasks.saving) p.state = join("Saving the game", chapterLine);
        else if (g_pauseCount == 3) p.state = join("Looking at the map", chapterLine);
        else if (g_pauseCount == 2) p.state = join("In the menu", chapterLine);
        else p.state = join(chapterLine, partyLine);
        break;
    }
    case 8: {  // battle: g_gameMode2 is -1 (debug), 0x10000000 | event battle, or a random encounter
        const std::string boss = boss_name(n, mode2);
        p.details = boss.empty() ? join("In battle", stage_text(n, g_stage, g_area), " - ") : "Boss battle vs. " + boss;
        p.state = join(chapterLine, partyLine);
        break;
    }
    case 9:  // staff roll
        p.details = "Watching the credits";
        break;
    case 10:  // game over (a lost battle, the escape timer)
        p.details = "Game over";
        p.state = chapterLine;
        break;
    default:  // 11: back to the title screen
        return std::nullopt;
    }
    return p;
}

void reset_texts() {
    g_shown.reset();
    g_pending.reset();
    g_pendingSamples = 0;
    g_frames = 0;
}

}  // namespace

void init() {
    const HostConfig& c = host_config();
    g_start = static_cast<int64_t>(std::time(nullptr));
    g_pipeBase = "discord-ipc-";
    g_allowed = !c.automated;
    if (!c.discordPipe.empty()) {
        std::string lower = c.discordPipe;
        for (char& ch : lower) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        if (lower.rfind("discord-ipc", 0) == 0 || lower.find('\\') != std::string::npos ||
            lower.find('/') != std::string::npos) {
            // a test must never reach the real Discord: its pipes are refused here
            log_warn("--discord-pipe %s: not a test pipe name (Discord's own pipes are discord-ipc-N); Discord Rich "
                     "Presence stays off",
                     c.discordPipe.c_str());
            g_allowed = false;
            return;
        }
        g_pipeBase = c.discordPipe;
        g_testLog = true;
        if (c.discordInterval > 0) g_intervalMs = c.discordInterval;  // (a test server only)
    }
    if (c.discordTest) {
        // a test run, interactive or not, only ever talks to a test server
        if (c.discordPipe.empty()) {
            log_warn("--discord-test needs --discord-pipe NAME (a test server); Discord Rich Presence stays off");
            g_allowed = false;
        } else {
            g_allowed = true;
        }
        g_testLog = true;
    }
    if (g_allowed && g_pipeBase != "discord-ipc-")
        log_info("discord: test pipe \\\\.\\pipe\\%s0..9 instead of Discord's, %d ms between activities",
                 g_pipeBase.c_str(), g_intervalMs);
    apply_settings();
}

void frame() {
    if (!g_on || ++g_frames % kSampleFrames != 0) return;
    std::optional<discord::Presence> p = build();
    if (!p || (g_shown && *p == *g_shown)) {  // a transition, or the text shown
        g_pending.reset();
        g_pendingSamples = 0;
        return;
    }
    if (g_pending && *p == *g_pending) {
        ++g_pendingSamples;
    } else {
        g_pending = std::move(p);
        g_pendingSamples = 1;
    }
    if (g_pendingSamples < kHoldSamples) return;
    g_shown = std::move(g_pending);
    g_pending.reset();
    g_pendingSamples = 0;
    discord::set(*g_shown);
    if (g_testLog)
        log_info("discord: presence \"%s\" / \"%s\" [%s%s%s] (frame %u)", g_shown->details.c_str(), g_shown->state.c_str(),
                 g_shown->largeText.c_str(), g_shown->smallImage.empty() ? "" : ", small ",
                 g_shown->smallImage.c_str(), host_frame_count());
}

void apply_settings() {
    const bool on = g_allowed && host_config().discordPresence;
    if (on == g_on) return;
    g_on = on;
    reset_texts();
    if (on) {
        discord::start(kAppId, g_pipeBase, g_intervalMs);
    } else {
        discord::clear();
        discord::disable();
    }
}

void shutdown() {
    g_on = false;
    discord::stop();
}

const char* status_text() {
    if (!g_allowed) return host_config().automated ? "Off (automated run)" : "Off";
    if (!host_config().discordPresence) return "Off";
    switch (discord::status()) {
    case discord::Status::Off: return "Off";
    case discord::Status::NotRunning: return "Discord not running";
    case discord::Status::Connecting: return "Connecting...";
    case discord::Status::Connected: return "Connected";
    case discord::Status::Refused: return "Refused by Discord (application ID)";
    }
    return "Off";
}

bool connected() { return g_allowed && discord::status() == discord::Status::Connected; }

std::string location(int stage, int area) { return location_text(names_for(0), stage, area); }

std::string location(int stage, int area, int lang) {
    return location_text(names_for(lang >= 0 && lang <= 2 ? lang : 0), stage, area);
}

std::string game_name(NameList list, int index, int lang) {
    const int d = static_cast<int>(list);
    if (d < 0 || d >= kDicCount) return {};
    return names_for(lang >= 0 && lang <= 2 ? lang : 0).get(static_cast<Dic>(d), index);
}

int game_language() { return g_language >= 0 && g_language <= 2 ? g_language : 0; }

std::string stage_name(int stage) {
    const Names& n = names_for(0);
    return stage >= 1 && stage <= 11 ? n.get(kStages, stage) : std::string();
}

std::string event_boss(int battle) { return boss_name(names_for(0), 0x10000000 | battle); }

}  // namespace discord_presence
