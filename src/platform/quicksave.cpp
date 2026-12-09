// Quick save and autosave (quicksave.h).
#include "platform/quicksave.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/sound.h"
#include "game/subsystems.h"
#include "platform/achievements.h"
#include "platform/discord_presence.h"
#include "platform/host.h"
#include "platform/overlay.h"
#include "platform/equip_sets.h"
#include "platform/randomizer.h"

#include <imgui.h>

#include <array>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <vector>

namespace quicksave {
namespace {

namespace fs = std::filesystem;

// ---------------------------------------------------------------- the slot image

constexpr u32 kMasterSize = 0x1898;         // the master work area at &g_frameCount, as set_save_data copies it
constexpr u32 kSlotSize = kMasterSize + 4;  // and its CRC: the 6300 bytes the XOR 0x5A covers
constexpr u32 kCrcTable = 0x8031255Cu;      // set_save_data's and mc_load's CRC-32 table (DOL data)
constexpr u32 kPartyList = 0x804A3294u;     // count, then the character ids (the first three fight)
constexpr u32 kStatus = 0x804A2C94u;        // player and item status block (big-endian), 0xC64 bytes
constexpr u32 kStatusSize = 0xC64u;
// Offsets in the master work area: g_gameMode, g_gameMode2.
constexpr u32 kOffGameMode = 0x28, kOffGameMode2 = 0x2C;

// The game's own CRC (set_save_data, mc_load): the reflected CRC-32 with the table in main.dol.
u32 game_crc(const u8* p, u32 n) {
    u32 v = 0xFFFFFFFFu;
    for (u32 i = 0; i < n; ++i) v = (v >> 8) ^ mem<u32>(kCrcTable + 4u * ((v ^ p[i]) & 0xFFu));
    return ~v;
}

// A plain CRC-32 for the file's own check and the test digests.
u32 crc32(const u8* p, size_t n, u32 crc = 0) {
    crc = ~crc;
    for (size_t i = 0; i < n; ++i) {
        crc ^= p[i];
        for (int k = 0; k < 8; ++k) crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}

u32 get32(const u8* p) {
    u32 v;
    std::memcpy(&v, p, 4);
    return v;
}
void put32(u8* p, u32 v) { std::memcpy(p, &v, 4); }

// The slot as the memory card stores it: the master work area prepared as set_save_data does (the
// frame counters, the error and pause counts and the display mode cleared, the previous stage -1,
// the game's CRC after it, every byte XOR 0x5A), with the field and `mode2` (stage, area and start
// position) as the place to start, as a save point stores its own. The save count, the battle
// counter and the records set_save_data also updates stay as they are.
void build_slot(u8* out, s32 mode2) {
    std::memcpy(out, &G<u8>(kMasterWork), kMasterSize);
    put32(out + 0, 0);       // g_frameCount
    put32(out + 4, 0);       // g_gameFrames
    put32(out + 12, 0);      // g_errorCount
    put32(out + 16, 0);      // g_pauseCount
    put32(out + 324, 0);     // g_dispMode
    put32(out + 24, ~0u);    // g_prevStage: the stage's archives load again
    put32(out + kOffGameMode, 7);
    put32(out + kOffGameMode2, static_cast<u32>(mode2));
    put32(out + kMasterSize, game_crc(out, kMasterSize));
    for (u32 i = 0; i < kSlotSize; ++i) out[i] ^= 0x5A;
}

// The slot's master work area as mc_load reads it back (XOR undone, CRC checked); false if the CRC
// does not match.
bool open_slot(const u8* slot, std::vector<u8>& master) {
    master.assign(slot, slot + kSlotSize);
    for (u8& b : master) b ^= 0x5A;
    const bool ok = game_crc(master.data(), kMasterSize) == get32(master.data() + kMasterSize);
    master.resize(kMasterSize);
    return ok;
}

// ---------------------------------------------------------------- the file

// save/quick/<name>: a header (little-endian) with what the menu shows and the exact position, the
// slot image, a CRC-32 of both.
constexpr char kMagic[8] = {'M', 'M', 'X', 'C', 'M', '-', 'Q', 'S'};
constexpr u32 kVersion = 1;
constexpr u32 kHeaderSize = 96;
constexpr u32 kFileSize = kHeaderSize + kSlotSize + 4;
const char* const kFileNames[kSlotCount] = {"quick.sav", "auto.sav"};
const char* const kSlotNames[kSlotCount] = {"quick save", "autosave"};

struct Header {
    s64 savedAt = 0;  // seconds since 1970
    s32 scenario = 0, stage = 0, area = 0, startPos = 0;
    u32 playFrames = 0;
    u8 party[8] = {};  // count, ids
    s32 leaderLevel = 0;
    f32 x = 0.0f, z = 0.0f;
    s16 yaw = 0, eyeYaw = 0;
    f32 eyeHeight = 0.0f;
    s16 sclCur = 0, sclNext = -1;
};

struct Image {
    Header h;
    std::array<u8, kSlotSize> slot{};
};

void write_header(u8* p, Slot kind, const Header& h) {
    std::memset(p, 0, kHeaderSize);
    std::memcpy(p, kMagic, 8);
    put32(p + 8, kVersion);
    put32(p + 12, kHeaderSize);
    std::memcpy(p + 16, "GXRP08", 6);
    put32(p + 24, static_cast<u32>(kind));
    std::memcpy(p + 32, &h.savedAt, 8);
    put32(p + 40, static_cast<u32>(h.scenario));
    put32(p + 44, static_cast<u32>(h.stage));
    put32(p + 48, static_cast<u32>(h.area));
    put32(p + 52, static_cast<u32>(h.startPos));
    put32(p + 56, h.playFrames);
    std::memcpy(p + 60, h.party, 8);
    put32(p + 68, static_cast<u32>(h.leaderLevel));
    std::memcpy(p + 72, &h.x, 4);
    std::memcpy(p + 76, &h.z, 4);
    std::memcpy(p + 80, &h.yaw, 2);
    std::memcpy(p + 82, &h.eyeYaw, 2);
    std::memcpy(p + 84, &h.eyeHeight, 4);
    std::memcpy(p + 88, &h.sclCur, 2);
    std::memcpy(p + 90, &h.sclNext, 2);
}

Header read_header(const u8* p) {
    Header h;
    std::memcpy(&h.savedAt, p + 32, 8);
    h.scenario = static_cast<s32>(get32(p + 40));
    h.stage = static_cast<s32>(get32(p + 44));
    h.area = static_cast<s32>(get32(p + 48));
    h.startPos = static_cast<s32>(get32(p + 52));
    h.playFrames = get32(p + 56);
    std::memcpy(h.party, p + 60, 8);
    h.leaderLevel = static_cast<s32>(get32(p + 68));
    std::memcpy(&h.x, p + 72, 4);
    std::memcpy(&h.z, p + 76, 4);
    std::memcpy(&h.yaw, p + 80, 2);
    std::memcpy(&h.eyeYaw, p + 82, 2);
    std::memcpy(&h.eyeHeight, p + 84, 4);
    std::memcpy(&h.sclCur, p + 88, 2);
    std::memcpy(&h.sclNext, p + 90, 2);
    return h;
}

fs::path slot_dir() { return host_save_dir() / "quick"; }
fs::path slot_path(Slot s) { return slot_dir() / kFileNames[s]; }

std::string utf8(const fs::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

// Writes the file next to its place and renames it over the old one, so a slot is never half
// written.
bool write_file(Slot kind, const Image& img, std::string& error) {
    std::vector<u8> data(kFileSize);
    write_header(data.data(), kind, img.h);
    std::memcpy(data.data() + kHeaderSize, img.slot.data(), kSlotSize);
    put32(data.data() + kHeaderSize + kSlotSize, crc32(data.data(), kHeaderSize + kSlotSize));
    std::error_code ec;
    fs::create_directories(slot_dir(), ec);
    const fs::path path = slot_path(kind), tmp = fs::path(path).concat(".tmp");
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        out.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
        out.flush();
        if (!out) {
            error = "cannot write " + utf8(tmp);
            out.close();
            fs::remove(tmp, ec);
            return false;
        }
    }
    fs::rename(tmp, path, ec);
    if (ec) {
        error = "cannot replace " + utf8(path) + ": " + ec.message();
        fs::remove(tmp, ec);
        return false;
    }
    return true;
}

// Reads and checks a slot file: size, magic, version, game, the file's CRC and the game's CRC of
// the slot. `error` says what is wrong ("" with false: there is no file).
bool read_file(Slot kind, Image& img, std::string& error) {
    error.clear();
    const fs::path path = slot_path(kind);
    std::error_code ec;
    if (!fs::exists(path, ec)) return false;
    std::ifstream in(path, std::ios::binary);
    std::vector<u8> data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if (data.size() != kFileSize || std::memcmp(data.data(), kMagic, 8) != 0 || get32(data.data() + 8) != kVersion ||
        get32(data.data() + 12) != kHeaderSize || std::memcmp(data.data() + 16, "GXRP08", 6) != 0) {
        error = utf8(path) + " is not a quick save of this game";
        return false;
    }
    if (crc32(data.data(), kHeaderSize + kSlotSize) != get32(data.data() + kHeaderSize + kSlotSize)) {
        error = utf8(path) + " is damaged";
        return false;
    }
    img.h = read_header(data.data());
    std::memcpy(img.slot.data(), data.data() + kHeaderSize, kSlotSize);
    std::vector<u8> master;
    if (!open_slot(img.slot.data(), master)) {
        error = utf8(path) + " is damaged (the save data's CRC does not match)";
        return false;
    }
    return true;
}

// ---------------------------------------------------------------- the game's state

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head, [1] list tail
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kShopTask = 0x800D2FBCu;  // shop
// memcard00 and the steps of the save screen (mc_end ... mc_selection)
constexpr u32 kCardTasks[] = {0x800B0F94u, 0x800B11ACu, 0x800B222Cu, 0x800B25C8u, 0x800B290Cu, 0x800B3094u,
                              0x800B3488u, 0x800B3BACu, 0x800B49D8u, 0x800B58C8u, 0x800B5C28u, 0x800B6098u};

bool task_is(const task_st* t, u32 address) {
    const std::uintptr_t f = reinterpret_cast<std::uintptr_t>(t->func);
    return f == address || reinterpret_cast<void*>(t->func) == gc_function(address);
}

struct Tasks {
    task_st* gamemain = nullptr;  // prio 0x24000000 (gamemain.cpp)
    task_st* title = nullptr;     // title_task
    task_st* field = nullptr;     // the field task under gamemain
    bool script = false, message = false, card = false, shop = false;
};

Tasks scan_tasks() {
    Tasks r;
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        if (t->prio == 0x24000000u) r.gamemain = t;
        if (t->func == title_task) r.title = t;
        if (is_field_task(t)) r.field = t;
        if (is_script_task(t)) r.script = true;
        if (is_message_task(t)) r.message = true;
        if (task_is(t, kShopTask)) r.shop = true;
        for (u32 a : kCardTasks)
            if (task_is(t, a)) r.card = true;
    }
    return r;
}

// The entry of the area's start positions the field was entered at (field.cpp field, mode 0).
bool start_position_known() {
    const u8* info = cur_area();
    if (!dol::contains(static_cast<u32>(reinterpret_cast<std::uintptr_t>(info)))) return false;
    const u32 list = rd32(info + 8);
    const s16 count = rds16(info + 12);
    for (s16 i = 0; i < count && i < 64; ++i)
        if (rd32(list + 24u * static_cast<u32>(i)) == static_cast<u32>(g_startPos)) return true;
    return false;
}

// Why the game cannot be saved (or, `load`, left for a quick load) right now; empty when Mega Man
// X walks freely in the field: the field runs (mode 4, not ending), no menu (g_pauseCount), the
// player has control (g_plMode free or dashing), no event (script task, event camera), no message
// window, shop or save screen, no fade, no loading, no timed escape.
std::string field_blocker(const Tasks& k, bool load) {
    if (g_gameMode == 8) return "not during a battle";  // (also the debug battle menu, without gamemain)
    if (!k.gamemain) return "only possible while you walk in the field";
    switch (g_gameMode) {
    case 7: break;
    case 3:
    case 4:
    case 6: return "not during a cut scene";
    case 5: return "not on the world map";
    default: return "only possible while you walk in the field";
    }
    if (!k.field || k.field->mode != 4 || k.field->child_done || g_word2090) return "not while the area changes";
    if (g_pauseCount) return "not while a menu is open";
    if (g_dispMode >= 2) return "not while a menu is open";
    if (k.shop) return "not in a shop";
    if (k.card) return "not while the save screen is open";
    if (k.message) return "not during a conversation";
    if (k.script || g_evEyeOn || (g_plMode != 0 && g_plMode != 1)) return "not during an event";
    if (check_fade() || get_fade_alpha() != 0) return "not during a transition";
    if (g_resetRequest) return "not while the game resets";
    if (g_stage == 2 && g_scenario == 2 && !check_flag(747) && g_areaTimer > 0) return "not during the countdown";
    if (!start_position_known()) return "not in this area";
    if (load && k.gamemain->parent->func != game_task) return "not from the debug menus";
    return {};
}

// The title screen waits for Start or a menu choice (title_task modes 1 and 3, faded in). (Its
// child_done is no sign of anything there: it stays set when the options or the memory card screen
// went back to the menu, mode 3.)
bool title_idle(const Tasks& k) {
    return k.title && !k.gamemain && (k.title->mode == 1 || k.title->mode == 3) && !check_fade() &&
           !g_resetRequest;
}

// Why the title screen cannot load yet (title_task runs, but is not idle).
const char* title_blocker(const Tasks& k) {
    switch (static_cast<u8>(k.title->mode)) {
    case 6:
    case 7: return "not in the options";                  // (fading out to them, open)
    case 10:
    case 11: return "not while the save screen is open";  // (fading out to it, open)
    case 2:
    case 4:
    case 5: return "not while the title screen fades out";  // (to the demo, a new game, a loaded save)
    default: return "not while the title screen fades in";  // (loading, mode 0, back from a menu)
    }
}

// ---------------------------------------------------------------- texts

const char* const kCharacters[7] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

std::string play_time(u32 frames) {
    const u32 s = frames / 60;
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%u:%02u:%02u", s / 3600, s / 60 % 60, s % 60);
    return buf;
}

std::string chapter_text(s32 scenario) {
    if (scenario == 10) return "Final Chapter";
    if (scenario >= 1 && scenario <= 9) return "Chapter " + std::to_string(scenario);
    return "Prologue";
}

std::string summary(const Header& h) {
    std::string place = discord_presence::location(h.stage, h.area);
    if (place.empty()) place = "Stage " + std::to_string(h.stage) + ", area " + std::to_string(h.area);
    return chapter_text(h.scenario) + " \xC2\xB7 " + place + " \xC2\xB7 " + play_time(h.playFrames);
}

std::string saved_at(s64 when) {
    const std::time_t t = static_cast<std::time_t>(when);
    std::tm tm{};
    if (localtime_s(&tm, &t) != 0) return {};
    char buf[48];
    std::strftime(buf, sizeof(buf), "saved %d %b %Y, %H:%M", &tm);
    return buf;
}

std::string party_text(const u8* party) {
    std::string s;
    for (int i = 0; i < party[0] && i < 7; ++i) {
        const int id = static_cast<s8>(party[1 + i]);
        if (!s.empty()) s += ",";
        s += id >= 0 && id < 7 ? kCharacters[id] : "?";
    }
    return s;
}

// Digests of the live game state for the test log: event flags, the status block (party status,
// items, equipment), the rest of the master work area from the map data on (records, room, party).
struct Digest {
    u32 flags, status, data;
};
Digest digest() {
    return {crc32(reinterpret_cast<const u8*>(&g_flags), sizeof(g_flags)), crc32(&G<u8>(kStatus), kStatusSize),
            crc32(&G<u8>(kMasterWork + 0x170), kMasterSize - 0x170)};
}

std::string state_text() {
    u8 party[8] = {};
    std::memcpy(party, &G<u8>(kPartyList), 8);
    const Digest d = digest();
    const int leader = static_cast<s8>(party[1]);
    const s32 level = leader >= 0 && leader < 7 ? mem<s32>(0x804A2CA8u + 212u * static_cast<u32>(leader)) : 0;
    char buf[320];
    std::snprintf(buf, sizeof(buf),
                  "chapter %d, stage %d area %d (entrance %c), position %.1f/%.1f yaw %d, play time %s (%u), party "
                  "%s leader Lv %d, flags %08X, status %08X, data %08X",
                  g_scenario, g_stage, g_area, g_startPos >= 32 && g_startPos < 127 ? g_startPos : '?', g_plX, g_plZ,
                  g_plYaw, play_time(static_cast<u32>(g_skipFrames)).c_str(), static_cast<u32>(g_skipFrames),
                  party_text(party).c_str(), level, d.flags, d.status, d.data);
    return buf;
}

// Notification and log line.
void tell(const char* fmt, ...) {
    char text[512];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    log_info("quick save: %s (frame %u)", text, host_frame_count());
    overlay::notify("%s", text);
}

// ---------------------------------------------------------------- state

enum class Load { kNone, kConfirm, kAtTitle, kLeaveField, kLeaving };
Load g_load = Load::kNone;
Slot g_loadSlot = kQuick;
Image g_loadImage;
u32 g_loadSince = 0;     // host frame the load state was entered
bool g_place = false;    // the exact position waits for the field (place_player)
bool g_report = false;   // log the state at the first free field frame after a load
s32 g_lastArea = -1;     // autosave: (stage << 8 | area) of the last free field frame, -1 none
u32 g_lastAutosave = 0;  // host frame of the last autosave (0: none yet)

struct InfoCache {
    bool read = false;
    fs::file_time_type time{};
    Info info;
};
InfoCache g_info[kSlotCount];

int g_testAutosave = -1;  // --test-autosave M: autosave on area change every M minutes at least

// (automated runs have the menu keys at their defaults: autosave off, unless --test-autosave)
bool autosave_on() { return g_testAutosave >= 0 || host_config().autosave == 1; }
int autosave_minutes() { return g_testAutosave >= 0 ? g_testAutosave : host_config().autosaveInterval; }
bool exact_position() { return host_config().quickLoadPosition == 0; }

void set_load(Load s) {
    g_load = s;
    g_loadSince = host_frame_count();
}

// Takes a snapshot of the game into `kind`; the game is not changed.
bool save_now(Slot kind) {
    Image img;
    Header& h = img.h;
    h.savedAt = static_cast<s64>(std::time(nullptr));
    h.scenario = g_scenario;
    h.stage = g_stage;
    h.area = g_area;
    h.startPos = g_startPos;
    h.playFrames = static_cast<u32>(g_skipFrames);
    std::memcpy(h.party, &G<u8>(kPartyList), 8);
    const int leader = static_cast<s8>(h.party[1]);
    h.leaderLevel = leader >= 0 && leader < 7 ? mem<s32>(0x804A2CA8u + 212u * static_cast<u32>(leader)) : 0;
    h.x = g_plX;
    h.z = g_plZ;
    h.yaw = g_plYaw;
    h.eyeYaw = g_eyeYaw;
    h.eyeHeight = g_eyeHeight;
    h.sclCur = g_sclCur;
    h.sclNext = g_sclNext;
    build_slot(img.slot.data(), (g_stage << 16) | (g_area << 8) | (g_startPos & 0xFF));
    std::string error;
    if (!write_file(kind, img, error)) {
        log_warn("quick save: %s", error.c_str());
        overlay::notify("Could not write the %s: %s", kSlotNames[kind], error.c_str());
        return false;
    }
    g_info[kind].read = false;
    randomizer::quick_saved(kind, img.slot.data());
    equip_sets::quick_saved(kind, img.slot.data());
    achievements::quick_saved(kind, img.slot.data());
    log_info("quick save: %s written to %s (frame %u): %s", kSlotNames[kind], utf8(slot_path(kind)).c_str(),
             host_frame_count(), state_text().c_str());
    overlay::notify("%s: %s", kind == kAuto ? "Autosaved" : "Quick saved", summary(h).c_str());
    return true;
}

// The confirmation of a quick load in the field (overlay dialog).
void draw_confirm(float dpi) {
    const ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always,
                            ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowFocus();
    const ImGuiWindowFlags flags = ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize;
    const char* title = g_loadSlot == kAuto ? "Load the autosave?###quickload" : "Load the quick save?###quickload";
    if (ImGui::Begin(title, nullptr, flags)) {
        ImGui::TextUnformatted(summary(g_loadImage.h).c_str());
        ImGui::TextDisabled("%s", saved_at(g_loadImage.h.savedAt).c_str());
        ImGui::Spacing();
        ImGui::TextUnformatted("Progress since then is lost. The memory card is not changed.");
        ImGui::Spacing();
        const ImVec2 button(110.0f * dpi, 0.0f);
        // Enter, Space and the controller's A press the highlighted button (ImGui's navigation, once
        // the arrow keys or the D-pad highlighted one); while none is, they load. Never while Cancel
        // has the focus: then they cancel. Esc / B (and F1) cancel (overlay.cpp).
        const bool accept =
            ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false) ||
            ImGui::IsKeyPressed(ImGuiKey_Space, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false);
        const bool load = ImGui::Button("Load", button);
        ImGui::SameLine();
        const bool cancel = ImGui::Button("Cancel", button);
        const bool onCancel = ImGui::IsItemFocused();
        ImGui::SetItemTooltip("Esc or the controller's B button cancel as well.");
        if (cancel) {
            overlay::request_close();
        } else if (load || (accept && !onCancel)) {
            log_info("quick save: quick load confirmed");
            set_load(Load::kLeaveField);
            overlay::request_close();
        }
    }
    ImGui::End();
}

void confirm_closed() {
    if (g_load != Load::kConfirm) return;
    g_load = Load::kNone;
    log_info("quick save: quick load cancelled");
}

// ---------------------------------------------------------------- test switches

struct TestLoad {
    u32 frame;
    Slot slot;
};
std::vector<TestLoad> g_testLoads;
std::vector<u32> g_testSaves;

}  // namespace

void init() {
    const HostConfig& c = host_config();
    g_testAutosave = c.testAutosave;
    for (const std::string& s : c.testQuickSave) g_testSaves.push_back(static_cast<u32>(std::atoi(s.c_str())));
    for (const std::string& s : c.testQuickLoad) {
        const size_t colon = s.find(':');
        g_testLoads.push_back({static_cast<u32>(std::atoi(s.c_str())),
                               colon != std::string::npos && s.compare(colon + 1, std::string::npos, "auto") == 0 ? kAuto
                                                                                                                 : kQuick});
    }
    if (g_testAutosave >= 0) log_info("quick save: autosave on area change (test, at least %d min apart)", g_testAutosave);
    if (c.quickLoadPosition == 1) log_info("quick save: quick loads start at the area's entrance");
}

void frame() {
    const u32 now = host_frame_count();
    for (u32 f : g_testSaves)
        if (f == now) {
            log_info("quick save: test: quick save key at frame %u", now);
            request_save();
        }
    for (const TestLoad& t : g_testLoads)
        if (t.frame == now) {
            log_info("quick save: test: load the %s at frame %u", kSlotNames[t.slot], now);
            request_load(t.slot, true);
        }

    // a quick load on its way: it gives up when the game does not get there (a reset meanwhile)
    if (g_load == Load::kAtTitle || g_load == Load::kLeaveField || g_load == Load::kLeaving) {
        const u32 limit = g_load == Load::kLeaving ? 1800u : 4u;
        if (now - g_loadSince > limit || g_resetRequest) {
            log_warn("quick save: the quick load did not reach the %s; given up",
                     g_load == Load::kLeaveField ? "field" : "title");
            overlay::notify("Quick load was interrupted");
            g_load = Load::kNone;
        }
    }

    const bool report = g_report;
    const bool autosave = autosave_on();
    if (!report && !autosave) return;
    const Tasks k = scan_tasks();
    if (!k.gamemain) {
        g_lastArea = -1;  // the title, a new game or a load starts the autosave over
        return;
    }
    if (g_load != Load::kNone || !field_blocker(k, false).empty()) return;
    if (report) {
        g_report = false;
        log_info("quick save: back in the field (frame %u): %s", now, state_text().c_str());
    }
    if (!autosave) return;
    const s32 here = (g_stage << 8) | g_area;
    if (g_lastArea >= 0 && here != g_lastArea) {
        const u32 minFrames = static_cast<u32>(autosave_minutes()) * 3600u;
        if (g_lastAutosave == 0 || now - g_lastAutosave >= minFrames) {
            if (save_now(kAuto)) g_lastAutosave = now;
        } else {
            log_info("quick save: autosave skipped in stage %d area %d (the last one is %u frames old)", g_stage,
                     g_area, now - g_lastAutosave);
        }
    }
    g_lastArea = here;
}

void request_save() {
    if (g_load != Load::kNone) {
        tell("Quick save not possible: a quick load is on its way");
        return;
    }
    const std::string why = field_blocker(scan_tasks(), false);
    if (!why.empty()) {
        tell("Quick save not possible: %s", why.c_str());
        return;
    }
    save_now(kQuick);
}

void request_load(Slot slot, bool confirmed) {
    if (g_load != Load::kNone) {
        log_info("quick save: a quick load is already on its way");
        return;
    }
    Image img;
    std::string error;
    if (!read_file(slot, img, error)) {
        if (error.empty()) tell("There is no %s yet", kSlotNames[slot]);
        else tell("Cannot load the %s: %s", kSlotNames[slot], error.c_str());
        return;
    }
    const Tasks k = scan_tasks();
    if (title_idle(k)) {
        g_loadImage = img;
        g_loadSlot = slot;
        set_load(Load::kAtTitle);
        log_info("quick save: loading the %s at the title (frame %u)", kSlotNames[slot], host_frame_count());
        return;
    }
    if (k.title && !k.gamemain) {
        tell("Quick load not possible: %s", title_blocker(k));
        return;
    }
    const std::string why = field_blocker(k, true);
    if (!why.empty()) {
        tell("Quick load not possible: %s",
             k.gamemain || g_gameMode == 8 ? why.c_str() : "only on the title screen or in the field");
        return;
    }
    g_loadImage = img;
    g_loadSlot = slot;
    if (confirmed || !overlay::enabled()) {
        set_load(Load::kLeaveField);
        log_info("quick save: loading the %s from the field (frame %u)", kSlotNames[slot], host_frame_count());
        return;
    }
    set_load(Load::kConfirm);
    overlay::open_dialog(draw_confirm, confirm_closed);
}

Info info(Slot slot) {
    InfoCache& c = g_info[slot];
    std::error_code ec;
    const fs::path path = slot_path(slot);
    const bool exists = fs::exists(path, ec);
    const fs::file_time_type time = exists ? fs::last_write_time(path, ec) : fs::file_time_type{};
    if (c.read && time == c.time) return c.info;
    c.read = true;
    c.time = time;
    c.info = Info{};
    Image img;
    std::string error;
    if (read_file(slot, img, error)) {
        c.info.valid = true;
        c.info.text = summary(img.h);
        c.info.when = saved_at(img.h.savedAt);
    } else {
        c.info.text = error.empty() ? "none yet" : "damaged";
    }
    return c.info;
}

std::string save_blocker() {
    if (g_load != Load::kNone) return "a quick load is on its way";
    return field_blocker(scan_tasks(), false);
}

std::string load_blocker() {
    if (g_load != Load::kNone) return "a quick load is on its way";
    const Tasks k = scan_tasks();
    if (title_idle(k)) return {};
    if (k.title && !k.gamemain) return title_blocker(k);
    if (!k.gamemain && g_gameMode != 8) return "only on the title screen or in the field";
    return field_blocker(k, true);
}

bool load_needs_confirmation() { return !title_idle(scan_tasks()); }

bool busy() { return g_load != Load::kNone; }

bool title_idle() { return title_idle(scan_tasks()); }

bool read_master(Slot slot, std::vector<u8>& master, s32& chapter, std::string& text, std::string& error) {
    Image img;
    if (!read_file(slot, img, error)) return false;
    if (!open_slot(img.slot.data(), master)) {
        error = "damaged";
        return false;
    }
    chapter = img.h.scenario;
    text = summary(img.h);
    return true;
}

// ---------------------------------------------------------------- hooks in the game code

bool title_load() {
    if (g_load != Load::kAtTitle && g_load != Load::kLeaving) return false;
    // as the title's Load (heya_status_init) and mc_load (set_load_data, from the card buffer's
    // slot at +0x4000)
    std::vector<u8> master;
    if (!open_slot(g_loadImage.slot.data(), master)) {  // (checked when it was read: cannot happen)
        g_load = Load::kNone;
        return false;
    }
    std::vector<u8> card(0x4000 + kMasterSize);
    std::memcpy(card.data() + 0x4000, master.data(), kMasterSize);
    const bool fromField = g_load == Load::kLeaving;
    heya_status_init();
    set_load_data(card.data());
    g_load = Load::kNone;
    g_place = exact_position();
    g_report = true;
    g_lastArea = -1;
    log_info("quick save: %s loaded at the title (frame %u): chapter %d, stage %d area %d, play time %s",
             kSlotNames[g_loadSlot], host_frame_count(), g_scenario, g_stage, g_area,
             play_time(static_cast<u32>(g_skipFrames)).c_str());
    overlay::notify("Loading the %s: %s", kSlotNames[g_loadSlot], summary(g_loadImage.h).c_str());
    if (!fromField) Se_On(0, 1, nullptr);  // (the title's choice sound)
    return true;
}

bool leave_field() {
    if (g_load != Load::kLeaveField) return false;
    // as a game over's Continue (field.cpp time_count): back to the title's load
    g_gameMode = 11;
    g_gameMode2 = -2;
    set_load(Load::kLeaving);
    log_info("quick save: the field ends for the quick load (frame %u)", host_frame_count());
    return true;
}

void leaving_field() {
    if (g_load != Load::kLeaving) return;
    g_gameMode = 11;
    g_gameMode2 = -2;
}

void place_player() {
    if (!g_place) return;
    g_place = false;
    const Header& h = g_loadImage.h;
    if (g_gameMode != 7 || g_stage != h.stage || g_area != h.area) return;
    f32 y = 0.0f;
    if (!clg_floor_check(h.x, h.z, &y, nullptr, nullptr)) {
        log_warn("quick save: no floor at the saved position %.1f/%.1f: the area's entrance instead", h.x, h.z);
        return;
    }
    g_plX = h.x;
    g_plZ = h.z;
    g_plYaw = h.yaw;
    g_eyeYaw = h.eyeYaw;
    g_eyeHeight = h.eyeHeight;
    g_sclCur = h.sclCur;
    g_sclNext = h.sclNext;
}

}  // namespace quicksave
