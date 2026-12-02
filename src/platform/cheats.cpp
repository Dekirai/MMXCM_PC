// The Cheats tab and its code files (cheats.h).
#include "platform/cheats.h"

#include "common/log.h"
#include "game/ar_codes.h"
#include "platform/host.h"
#include "platform/menu_ui.h"
#include "platform/overlay.h"

#include <imgui.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <set>
#include <string>
#include <vector>

namespace cheats {
namespace {

namespace fs = std::filesystem;

struct Code {
    std::string name, author;
    std::vector<std::string> notes;
    bool gecko = false;
    CodeLines lines;
    bool encrypted = false;
    std::string badLine;      // a line that is no code line
    std::string unsupported;  // why the port cannot run it (empty: it can)
    bool caveat = false;      // 8/16-bit accesses to the native save header (ar_header_caveat)
    bool enabled = false;
};
struct File {
    std::string name;
    std::vector<Code> codes;
    std::string error;
    bool otherRelease = false;  // GXRE08.ini, GXRJ08.ini: another release of the game
    int patches = 0;            // [OnFrame] patch lines (not supported)
};

std::vector<File> g_files;
std::vector<const Code*> g_running;  // the codes switched on, in file order
bool g_useEnabled = false;  // the remembered codes count (interactive runs, --cheats DIR)
bool g_canWrite = false;    // enabled.ini is written (interactive runs)
bool g_loaded = false;
float g_testScroll = -1.0f;  // --test-cheats: the page scrolls to this part of its height
int g_testScrollFrames = 0;

std::string utf8(const fs::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}
fs::path from_utf8(const std::string& s) { return fs::path(std::u8string(s.begin(), s.end())); }

std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
    return s.substr(a, b - a);
}
std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
bool hex_word(const std::string& s) {
    return s.size() == 8 && std::all_of(s.begin(), s.end(), [](char c) { return std::isxdigit(static_cast<unsigned char>(c)); });
}
// An encrypted Action Replay line: XXXX-XXXX-XXXXX
bool encrypted_line(const std::string& s) {
    if (s.size() != 15 || s[4] != '-' || s[9] != '-') return false;
    for (size_t i = 0; i < s.size(); ++i)
        if (i != 4 && i != 9 && !std::isalnum(static_cast<unsigned char>(s[i]))) return false;
    return true;
}

std::string key_of(const File& f, const Code& c) { return f.name + "\n" + (c.gecko ? "Gecko" : "AR") + "\n" + c.name; }

// One code file: Dolphin's game INI sections, or plain --ar text (Action Replay without a section).
void parse(const fs::path& path, File& f) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        f.error = "cannot be read";
        return;
    }
    enum { kAr, kGecko, kOther } section = kAr;
    bool onFrame = false;
    Code* cur = nullptr;
    std::string raw;
    int n = 0;
    while (std::getline(in, raw)) {
        ++n;
        if (n == 1 && raw.size() >= 3 && raw.compare(0, 3, "\xEF\xBB\xBF") == 0) raw.erase(0, 3);
        std::string line = trim(raw);
        if (line.empty()) continue;
        // Dolphin's older "+$Name" (a code switched on) reads as "$Name", as its Gecko loader does
        if (line.size() >= 2 && line[0] == '+' && line[1] == '$') line.erase(0, 1);
        if (line[0] == '[') {
            const size_t close = line.find(']');
            const std::string name = lower(line.substr(1, close == std::string::npos ? std::string::npos : close - 1));
            section = name == "actionreplay" ? kAr : name == "gecko" ? kGecko : kOther;
            cur = nullptr;
            onFrame = name == "onframe";
            continue;
        }
        if (section == kOther) {
            if (onFrame && line[0] == '$') ++f.patches;
            continue;
        }
        if (line[0] == '#' || line[0] == ';') continue;
        if (line[0] == '$') {
            Code c;
            c.gecko = section == kGecko;
            std::string name = trim(line.substr(1));
            // "$Name [author]"
            if (!name.empty() && name.back() == ']') {
                const size_t open = name.rfind('[');
                if (open != std::string::npos && open > 0) {
                    c.author = trim(name.substr(open + 1, name.size() - open - 2));
                    name = trim(name.substr(0, open));
                }
            }
            c.name = name.empty() ? "(unnamed)" : name;
            f.codes.push_back(std::move(c));
            cur = &f.codes.back();
            continue;
        }
        if (line[0] == '*') {
            if (cur) {
                const std::string note = trim(line.substr(1));
                if (!note.empty()) cur->notes.push_back(note);
            }
            continue;
        }
        if (!cur) {
            Code c;
            c.gecko = section == kGecko;
            c.name = "(unnamed)";
            f.codes.push_back(std::move(c));
            cur = &f.codes.back();
        }
        const size_t space = line.find_first_of(" \t");
        const std::string a = line.substr(0, space);
        const std::string d = space == std::string::npos ? std::string() : trim(line.substr(space));
        if (hex_word(a) && hex_word(d)) {
            cur->lines.emplace_back(static_cast<u32>(std::stoul(a, nullptr, 16)), static_cast<u32>(std::stoul(d, nullptr, 16)));
        } else if (encrypted_line(line)) {
            cur->encrypted = true;
        } else if (cur->badLine.empty()) {
            cur->badLine = "line " + std::to_string(n) + " is no code line: " + line.substr(0, 40);
        }
    }
    for (Code& c : f.codes) {
        if (c.encrypted) c.unsupported = "encrypted Action Replay code (only decrypted codes, XXXXXXXX YYYYYYYY, run)";
        else if (!c.badLine.empty()) c.unsupported = c.badLine;
        else if (c.lines.empty()) c.unsupported = "no code lines";
        else c.unsupported = c.gecko ? gecko_check(c.lines) : ar_check(c.lines);
        if (c.unsupported.empty()) c.caveat = c.gecko ? gecko_header_caveat(c.lines) : ar_header_caveat(c.lines);
    }
    // codes of the same type and name in one file: "Name #2", "Name #3"... so each has a key of its
    // own in enabled.ini
    std::set<std::string> seen;
    for (Code& c : f.codes) {
        const std::string type = c.gecko ? "Gecko\n" : "AR\n";
        if (seen.insert(type + c.name).second) continue;
        std::string unique;
        for (int k = 2;; ++k) {
            unique = c.name + " #" + std::to_string(k);
            if (!seen.count(type + unique)) break;
        }
        c.name = unique;
        seen.insert(type + unique);
    }
    const std::string stem = lower(utf8(path.stem()));
    f.otherRelease = stem.size() == 6 && stem.compare(0, 3, "gxr") == 0 && stem != "gxrp08";
}

std::set<std::string> read_enabled() {
    std::set<std::string> keys;
    std::ifstream in(folder() / "enabled.ini", std::ios::binary);
    std::string raw, file;
    while (std::getline(in, raw)) {
        const std::string line = trim(raw);
        if (line.empty() || line[0] == '#' || line[0] == ';') continue;
        if (line[0] == '[' && line.back() == ']') {
            file = line.substr(1, line.size() - 2);
            continue;
        }
        const size_t colon = line.find(':');
        if (colon == std::string::npos || file.empty()) continue;
        const std::string type = trim(line.substr(0, colon));
        if (type != "AR" && type != "Gecko") continue;
        keys.insert(file + "\n" + type + "\n" + trim(line.substr(colon + 1)));
    }
    return keys;
}

void write_enabled() {
    if (!g_canWrite) return;
    std::error_code ec;
    fs::create_directories(folder(), ec);
    const fs::path path = folder() / "enabled.ini", temp = folder() / "enabled.ini.tmp";
    {
        std::ofstream out(temp, std::ios::binary | std::ios::trunc);
        if (!out) {
            log_warn("cheats: cannot write %s", utf8(path).c_str());
            return;
        }
        out << "# The codes switched on in the settings menu (F1, Cheats). Written by MMXCM_PC.\r\n";
        out << "# [file name], then one line per code: AR: name or Gecko: name\r\n";
        for (const File& f : g_files) {
            bool any = false;
            for (const Code& c : f.codes) {
                if (!c.enabled) continue;
                if (!any) out << "[" << f.name << "]\r\n";
                any = true;
                out << (c.gecko ? "Gecko: " : "AR: ") << c.name << "\r\n";
            }
        }
    }
    fs::rename(temp, path, ec);
    if (ec) log_warn("cheats: cannot write %s: %s", utf8(path).c_str(), ec.message().c_str());
}

void rebuild_running() {
    g_running.clear();
    for (const File& f : g_files)
        for (const Code& c : f.codes)
            if (c.enabled) g_running.push_back(&c);
}

// Reads the folder; `keep`: the keys switched on (a reload keeps what was on).
void load(const std::set<std::string>& keep) {
    g_files.clear();
    std::vector<fs::path> paths;
    std::error_code ec;
    for (fs::directory_iterator it(folder(), ec), end; !ec && it != end; it.increment(ec)) {
        if (!it->is_regular_file(ec)) continue;
        const std::string ext = lower(utf8(it->path().extension()));
        const std::string name = lower(utf8(it->path().filename()));
        if ((ext == ".ini" || ext == ".txt") && name != "enabled.ini") paths.push_back(it->path());
    }
    std::sort(paths.begin(), paths.end());
    int codes = 0, on = 0;
    for (const fs::path& p : paths) {
        File f;
        f.name = utf8(p.filename());
        if (fs::file_size(p, ec) > 4u * 1024 * 1024) f.error = "is larger than 4 MB";
        else parse(p, f);
        for (Code& c : f.codes) {
            c.enabled = c.unsupported.empty() && keep.count(key_of(f, c)) > 0;
            ++codes;
            on += c.enabled;
        }
        g_files.push_back(std::move(f));
    }
    rebuild_running();
    g_loaded = true;
    log_info("cheats: %d codes in %zu files in %s, %d on%s", codes, g_files.size(), utf8(folder()).c_str(), on,
             g_useEnabled ? "" : " (automated run: remembered codes are not used)");
    for (const Code* c : g_running) log_info("cheats: \"%s\" (%s) is on", c->name.c_str(), c->gecko ? "Gecko" : "AR");
}

std::set<std::string> current_keys() {
    std::set<std::string> keys;
    for (const File& f : g_files)
        for (const Code& c : f.codes)
            if (c.enabled) keys.insert(key_of(f, c));
    return keys;
}

// "##" in an ImGui label starts its id
std::string label_text(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '#' && !out.empty() && out.back() == '#') out += ' ';
        out += c;
    }
    return out;
}

}  // namespace

fs::path folder() {
    const HostConfig& c = host_config();
    if (!c.cheatsDir.empty()) return from_utf8(c.cheatsDir);
    return host_exe_dir() / "cheats";
}

void init() {
    const HostConfig& c = host_config();
    g_useEnabled = !c.automated || !c.cheatsDir.empty();
    g_canWrite = g_useEnabled && (!c.automated || c.testSave);
    std::error_code ec;
    if (!fs::is_directory(folder(), ec)) {
        g_loaded = true;
        if (!c.cheatsDir.empty()) log_warn("cheats: no folder %s", c.cheatsDir.c_str());
        return;  // (the Cheats tab creates it with Open folder)
    }
    load(g_useEnabled ? read_enabled() : std::set<std::string>());
}

void run() {
    for (const Code* c : g_running) {
        if (c->gecko) gecko_run_code(c->lines, c->name);
        else ar_run_code(c->lines, c->name);
    }
}

bool active() { return !g_running.empty(); }

void test_scroll(float part) {
    g_testScroll = part;
    g_testScrollFrames = 4;
}

void reset() {
    bool any = false;
    for (File& f : g_files)
        for (Code& c : f.codes) {
            any = any || c.enabled;
            c.enabled = false;
        }
    rebuild_running();
    if (any) {
        log_info("cheats: every code switched off");
        write_enabled();
    }
}

void draw_tab() {
    using namespace menu_ui;
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextColored(kWarnColor,
                       "Cheats change the game's memory every frame. They can break your save files and the story's "
                       "progress (event flags) for good: keep a copy of the save folder and save to another slot while "
                       "you try a code.");
    ImGui::TextColored(kWarnColor,
                       "While any cheat is on, and in that game until you load a save or start a new game with every "
                       "code off, achievements do not unlock and their statistics do not count; a boss rush keeps no "
                       "best times. A save made while a code was on keeps what the code changed.");
    ImGui::PopTextWrapPos();
    const HostConfig& cfg = host_config();
    if (cfg.automated && cfg.cheatsDir.empty())
        ImGui::TextDisabled("(Automated run: the remembered codes are not used.)");

    int total = 0, on = 0;
    const auto count = [&] {
        total = on = 0;
        for (const File& f : g_files)
            for (const Code& c : f.codes) {
                ++total;
                on += c.enabled;
            }
    };
    count();
    ImGui::Spacing();
    if (ImGui::Button("Reload")) {
        load(current_keys());
        count();  // (the files may have changed)
        overlay::notify("Cheats: %d codes", total);
    }
    ImGui::SetItemTooltip("Reads the code files again. Codes that are on stay on.");
    ImGui::SameLine();
    if (ImGui::Button("Open folder")) {
        std::error_code ec;
        fs::create_directories(folder(), ec);
        if (!host_open(folder())) overlay::notify("Could not open %s", utf8(folder()).c_str());
    }
    ImGui::SetItemTooltip("%s", utf8(folder()).c_str());
    ImGui::SameLine();
    ImGui::BeginDisabled(on == 0);
    if (ImGui::Button("All off")) reset();
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::AlignTextToFramePadding();
    if (on) ImGui::TextColored(kWarnColor, "%d of %d codes on", on, total);
    else ImGui::TextDisabled("%d codes, none on", total);

    if (g_files.empty()) {
        ImGui::Spacing();
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextUnformatted("No code files yet. Put them into the folder (Open folder):");
        ImGui::Bullet();
        ImGui::TextWrapped("a Dolphin game INI, such as GXRP08.ini from Dolphin's GameSettings folder, with its "
                           "[ActionReplay] and [Gecko] codes");
        ImGui::Bullet();
        ImGui::TextWrapped("a text file (.txt) with a \"$Name\" line for each code and its lines "
                           "\"XXXXXXXX YYYYYYYY\" below it (Action Replay codes)");
        ImGui::TextDisabled("The codes must be made for the European version of the game (GXRP08). Only decrypted "
                            "codes work; Gecko codes that insert PowerPC assembly do not.");
        ImGui::PopTextWrapPos();
        return;
    }

    bool changed = false;
    for (size_t fi = 0; fi < g_files.size(); ++fi) {
        File& f = g_files[fi];
        ImGui::PushID(static_cast<int>(fi));
        ImGui::SeparatorText(f.name.c_str());
        ImGui::PushTextWrapPos(0.0f);
        if (!f.error.empty()) ImGui::TextColored(kWarnColor, "This file %s.", f.error.c_str());
        if (f.otherRelease)
            ImGui::TextColored(kWarnColor, "These codes are for another release of the game; the port runs the "
                                           "European one (GXRP08), so they write to the wrong places.");
        if (f.patches > 0) ImGui::TextDisabled("Its [OnFrame] patches are not supported and not listed.");
        if (f.codes.empty() && f.error.empty()) ImGui::TextDisabled("No codes in this file.");
        ImGui::PopTextWrapPos();
        for (size_t ci = 0; ci < f.codes.size(); ++ci) {
            Code& c = f.codes[ci];
            ImGui::PushID(static_cast<int>(ci));
            const bool supported = c.unsupported.empty();
            ImGui::BeginDisabled(!supported);
            bool value = c.enabled;
            if (ImGui::Checkbox(label_text(c.name).c_str(), &value) && supported) {
                c.enabled = value;
                changed = true;
                log_info("cheats: \"%s\" (%s, %s) switched %s", c.name.c_str(), f.name.c_str(), c.gecko ? "Gecko" : "AR",
                         value ? "on" : "off");
            }
            ImGui::EndDisabled();
            ImGui::SameLine();
            ImGui::TextDisabled("%s%s%s", c.gecko ? "Gecko" : "Action Replay", c.author.empty() ? "" : ", by ",
                                c.author.c_str());
            ImGui::Indent(ImGui::GetFrameHeight() + ImGui::GetStyle().ItemInnerSpacing.x);
            ImGui::PushTextWrapPos(0.0f);
            for (const std::string& note : c.notes) ImGui::TextDisabled("%s", note.c_str());
            if (!supported) ImGui::TextColored(kWarnColor, "Not supported: %s.", c.unsupported.c_str());
            else if (c.caveat)
                ImGui::TextColored(kWarnColor, "Writes or reads 8 or 16 bits in a part of the save data the port keeps "
                                               "in the PC's byte order: it may not act as on the console.");
            ImGui::PopTextWrapPos();
            ImGui::Unindent(ImGui::GetFrameHeight() + ImGui::GetStyle().ItemInnerSpacing.x);
            ImGui::PopID();
        }
        ImGui::PopID();
    }
    if (changed) {
        rebuild_running();
        write_enabled();
    }
    if (g_testScrollFrames > 0) {
        ImGui::SetScrollY(ImGui::GetScrollMaxY() * g_testScroll);
        --g_testScrollFrames;
    }
}

}  // namespace cheats
