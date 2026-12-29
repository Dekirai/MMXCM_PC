// The Audio, Gameplay and About tabs of the settings menu. Every option applies as it is changed
// (the host reads them each frame), except the language and the console loading times: the game
// reads both while it runs, so a change is saved for the next start and the running game keeps
// the old value (settings::set). Nothing here changes the game itself, except the GBA radar (a GBA
// on a controller socket, as on a console), the walking speed (field.cpp), the difficulty and random
// encounters, and loading a quick save, the autosave or a save slot (quicksave.h).
#include "common/log.h"
#include "platform/audio.h"
#include "platform/challenge.h"
#include "platform/difficulty.h"
#include "platform/discord_presence.h"
#include "platform/game_state.h"
#include "platform/gba.h"
#include "platform/gl.h"
#include "platform/gx/gx_present.h"
#include "platform/host.h"
#include "platform/input.h"
#include "platform/menu_ui.h"
#include "platform/music_pack.h"
#include "platform/music_shuffle.h"
#include "platform/overlay.h"
#include "platform/photo_mode.h"
#include "platform/quicksave.h"
#include "platform/settings.h"
#include "platform/sound_pack.h"
#include "platform/texture_pack.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <mutex>
#include <string>

namespace settings_tabs {
namespace {

using settings::Apply;
using namespace menu_ui;

std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

void note(const char* text) {
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("%s", text);
    ImGui::PopTextWrapPos();
}

// A row with a checkbox for a bool setting.
void checkbox(const char* label, const char* id, bool& value, const char* key, const char* tooltip) {
    row(label, tooltip);
    if (ImGui::Checkbox(id, &value)) settings::changed(key);
    tip(tooltip);
}

// The keys of a hotkey as the player's keyboard names them, and its button on the controller in use ("F12",
// "Tab / Q / R3 (right stick click)"), or "not set".
std::string hotkey_text(int hotkey) {
    std::string text;
    for (u16 k : host_config().controls.hotkeys[hotkey]) {
        if (!k) continue;
        if (!text.empty()) text += " / ";
        text += input::key_label(k);
    }
    const input::Profile profile = input::active_profile();
    const input::PadSource button = host_config().controls.profiles[profile].hotkeys[hotkey];
    if (button.kind != input::PadSource::kNone) text += (text.empty() ? "" : " / ") + input::source_label(button, profile);
    return text.empty() ? "not set" : text;
}

void reset_keys(std::initializer_list<const char*> keys) {
    for (const char* key : keys) settings::reset(key);
}

// ---- the screenshot folder dialog (its callback can run on the dialog's own thread)

struct FolderDialog {
    std::mutex mutex;
    bool open = false;  // waiting for the dialog
    bool done = false;  // it answered: `path` (empty: cancelled)
    std::string path;
};
FolderDialog g_dialog;

void SDLCALL folder_chosen(void*, const char* const* files, int) {
    std::lock_guard<std::mutex> lock(g_dialog.mutex);
    if (!files) log_warn("folder dialog: %s", SDL_GetError());
    g_dialog.path = files && files[0] ? files[0] : "";
    g_dialog.done = true;
}

void choose_folder() {
    {
        std::lock_guard<std::mutex> lock(g_dialog.mutex);
        if (g_dialog.open) return;
        g_dialog.open = true;
        g_dialog.done = false;
        g_dialog.path.clear();
    }
    // (a trailing separator makes the dialog open the folder itself)
    std::string start = utf8(host_screenshot_dir());
    if (!start.empty() && start.back() != '\\' && start.back() != '/') start += '\\';
    SDL_ShowOpenFolderDialog(folder_chosen, nullptr, host_window(), start.c_str(), false);
}

// The folder dialog's answer, once it is there.
void poll_folder() {
    std::string chosen;
    {
        std::lock_guard<std::mutex> lock(g_dialog.mutex);
        if (!g_dialog.open || !g_dialog.done) return;
        g_dialog.open = false;
        chosen = g_dialog.path;
    }
    if (chosen.empty()) return;
    // a folder beside the executable is stored relative to it, so the folder can move as a whole
    std::filesystem::path p = std::filesystem::path(std::u8string(chosen.begin(), chosen.end()));
    std::error_code ec;
    const std::filesystem::path rel = std::filesystem::relative(p, host_exe_dir(), ec);
    if (!ec && !rel.empty() && *rel.begin() != "..") p = rel;
    if (settings::set("screenshot_folder", utf8(p))) overlay::notify("Screenshot folder: %s", utf8(host_screenshot_dir()).c_str());
}

bool open_folder(const std::filesystem::path& dir) {
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    if (host_open(dir)) return true;
    overlay::notify("Could not open %s", utf8(dir).c_str());
    return false;
}

// ---- About: the controls with their current bindings

const char* stick_name(int source) {
    static const char* const names[] = {"Left stick", "Right stick", "D-pad", "-"};
    return names[std::clamp(source, 0, 3)];
}

std::string keys_text(int control) {
    std::string text;
    for (u16 k : host_config().controls.keys[control]) {
        if (!k) continue;
        if (!text.empty()) text += ", ";
        text += input::key_label(k);
    }
    return text.empty() ? "-" : text;
}

std::string pad_text(int control) {
    std::string text;
    for (const input::PadSource& s : host_config().controls.profiles[input::active_profile()].pad[control]) {
        if (s.kind == input::PadSource::kNone) continue;
        if (!text.empty()) text += ", ";
        text += input::source_label(s, input::active_profile());
    }
    return text.empty() ? "-" : text;
}

// Four direction keys per slot as "Up/Left/Down/Right, W/A/S/D".
std::string direction_keys_text(int up, int left, int down, int right) {
    const input::Bindings& b = host_config().controls;
    std::string text;
    for (int slot = 0; slot < input::kKeySlots; ++slot) {
        const u16 keys[4] = {b.keys[up][slot], b.keys[left][slot], b.keys[down][slot], b.keys[right][slot]};
        if (!keys[0] && !keys[1] && !keys[2] && !keys[3]) continue;
        if (!text.empty()) text += ", ";
        for (int i = 0; i < 4; ++i) {
            if (i) text += "/";
            text += keys[i] ? input::key_label(keys[i]) : "-";
        }
    }
    return text.empty() ? "-" : text;
}

std::string dpad_pad_text() {
    const input::PadBindings& b = host_config().controls.profiles[input::active_profile()];
    const int controls[4] = {input::kDpadUp, input::kDpadLeft, input::kDpadDown, input::kDpadRight};
    const SDL_GamepadButton buttons[4] = {SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_LEFT,
                                          SDL_GAMEPAD_BUTTON_DPAD_DOWN, SDL_GAMEPAD_BUTTON_DPAD_RIGHT};
    bool plain = true;
    for (int i = 0; i < 4; ++i)
        plain = plain && b.pad[controls[i]][0] == input::PadSource{input::PadSource::kButton, static_cast<u8>(buttons[i])} &&
                b.pad[controls[i]][1].kind == input::PadSource::kNone;
    if (plain) return "D-pad";
    std::string text;
    for (int i = 0; i < 4; ++i) {
        if (i) text += "/";
        text += pad_text(controls[i]);
    }
    return text;
}

void controls_row(const char* gc, const std::string& keyboard, const std::string& controller) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(gc);
    ImGui::TableSetColumnIndex(1);
    ImGui::TextWrapped("%s", keyboard.c_str());
    ImGui::TableSetColumnIndex(2);
    ImGui::TextWrapped("%s", controller.c_str());
}

void draw_controls_overview() {
    const input::Bindings& b = host_config().controls;
    if (!ImGui::BeginTable("controls", 3, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_RowBg)) return;
    ImGui::TableSetupColumn("GameCube", ImGuiTableColumnFlags_WidthFixed, 150.0f * dpi);
    ImGui::TableSetupColumn("Keyboard", ImGuiTableColumnFlags_WidthStretch, 1.2f);
    ImGui::TableSetupColumn("Controller", ImGuiTableColumnFlags_WidthStretch, 1.0f);
    ImGui::TableHeadersRow();
    using namespace input;
    controls_row("Control stick", direction_keys_text(kStickUp, kStickLeft, kStickDown, kStickRight),
                 stick_name(b.profiles[active_profile()].stick));
    controls_row("C stick", direction_keys_text(kCStickUp, kCStickLeft, kCStickDown, kCStickRight),
                 stick_name(b.profiles[active_profile()].cstick));
    static const struct {
        int control;
        const char* name;
    } buttons[] = {{kA, "A"}, {kB, "B"}, {kX, "X"}, {kY, "Y"}, {kStart, "Start"}, {kZ, "Z"}, {kL, "L"}, {kR, "R"}};
    for (const auto& button : buttons) controls_row(button.name, keys_text(button.control), pad_text(button.control));
    controls_row("D-pad", direction_keys_text(kDpadUp, kDpadLeft, kDpadDown, kDpadRight), dpad_pad_text());
    if (b.keys[kWalk][0]) controls_row("Walk (hold)", keys_text(kWalk), "-");
    if (gba::state() != gba::State::kUnplugged) {
        // the GBA radar's buttons: keys, and the controller layer (button held + input)
        const Profile profile = active_profile();
        const PadBindings& pb = b.profiles[profile];
        const PadSource layer = pb.gba[kGbaLayer][0];
        auto gba_pad = [&](int c) {
            if (layer.kind == PadSource::kNone) return std::string("-");
            std::string text;
            for (const PadSource& s : pb.gba[c]) {
                if (s.kind == PadSource::kNone) continue;
                if (!text.empty()) text += ", ";
                text += source_label(s, profile);
            }
            return text.empty() ? std::string("-") : source_label(layer, profile) + " + " + text;
        };
        controls_row("GBA radar A", keys_text(kGbaA), gba_pad(kGbaPadA));
        controls_row("GBA radar B", keys_text(kGbaB), gba_pad(kGbaPadB));
        controls_row("GBA radar L", keys_text(kGbaL), gba_pad(kGbaPadL));
        controls_row("GBA radar R", keys_text(kGbaR), gba_pad(kGbaPadR));
    }
    ImGui::EndTable();

    if (!ImGui::BeginTable("hotkeys", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_RowBg)) return;
    ImGui::TableSetupColumn("Hotkey", ImGuiTableColumnFlags_WidthFixed, 150.0f * dpi);
    ImGui::TableSetupColumn("Keys / controller", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableHeadersRow();
    auto hotkey_row = [](const char* name, const std::string& keys) {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextUnformatted(name);
        ImGui::TableSetColumnIndex(1);
        ImGui::TextWrapped("%s", keys.c_str());
    };
    hotkey_row("Settings menu", "F1, the controller's Back button (GameCube controllers: Z + Start held)");
    hotkey_row("Fullscreen", hotkey_text(kHotkeyFullscreen) + ", Alt+Enter");
    hotkey_row("Screenshot", hotkey_text(kHotkeyScreenshot));
    hotkey_row("Fast-forward", hotkey_text(kHotkeyFastForward) +
                                   (host_config().ffMode == 1 ? " (press to switch on and off)" : " (hold)"));
    hotkey_row("Pause", hotkey_text(kHotkeyPause));
    hotkey_row("Quick save", hotkey_text(kHotkeyQuickSave));
    hotkey_row("Quick load", hotkey_text(kHotkeyQuickLoad));
    const bool clicks = active_profile() == kProfileStandard && photo_mode::stick_clicks_free(kProfileStandard);
    hotkey_row("Photo mode", hotkey_text(kHotkeyPhoto) + (clicks ? " (controller: both stick clicks)" : ""));
    ImGui::EndTable();
}

// A folder or file of the About tab with an Open button.
void path_row(const char* label, const std::filesystem::path& path, bool folder, const char* tooltip) {
    row(label, tooltip);
    ImGui::PushID(label);
    if (ImGui::SmallButton("Open")) {
        if (folder) open_folder(path);
        else if (!host_open(path)) overlay::notify("Could not open %s", utf8(path).c_str());
    }
    ImGui::PopID();
    text_beside(utf8(path).c_str());
}

}  // namespace

// ---- Audio

namespace {
// The numbers of the sound effects heard last, for the names of replacement files.
void draw_last_sounds() {
    ImGui::Spacing();
    ImGui::TextUnformatted("Last sounds");
    tip("The sound effects the game played last, the newest first, with the numbers for your files. Play them in the "
        "game, then open this menu.");
    const std::vector<sound_pack::Heard> sounds = sound_pack::last_sounds();
    if (sounds.empty()) {
        note("No sound effect has played yet.");
        return;
    }
    if (!ImGui::BeginTable("lastsounds", 4, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_RowBg)) return;
    ImGui::TableSetupColumn("Number", ImGuiTableColumnFlags_WidthFixed, 70.0f * menu_ui::dpi);
    ImGui::TableSetupColumn("Length", ImGuiTableColumnFlags_WidthFixed, 90.0f * menu_ui::dpi);
    ImGui::TableSetupColumn("##play", ImGuiTableColumnFlags_WidthFixed, 60.0f * menu_ui::dpi);
    ImGui::TableSetupColumn("File in use", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableHeadersRow();
    for (const sound_pack::Heard& s : sounds) {
        ImGui::PushID(s.number);
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::Text("%d", s.number);
        ImGui::TableSetColumnIndex(1);
        if (s.loops) ImGui::TextUnformatted("repeats");
        else ImGui::Text("%.2f s", s.seconds);
        ImGui::TableSetColumnIndex(2);
        if (ImGui::SmallButton("Play")) sound_pack::play_again(s.number);
        ImGui::TableSetColumnIndex(3);
        if (s.file.empty()) ImGui::TextDisabled("none");
        else ImGui::TextWrapped("%s", s.file.c_str());
        ImGui::PopID();
    }
    ImGui::EndTable();
}
}  // namespace

void draw_audio() {
    HostConfig& c = host_config();
    ImGui::SeparatorText("Sound");
    if (begin_options("audio")) {
        const char* volumeTip = "The volume of the game's music, voices, sound effects and movies.";
        row("Volume", volumeTip);
        if (ImGui::SliderInt("##volume", &c.volume, 0, 100, "%d %%", ImGuiSliderFlags_AlwaysClamp))
            settings::changed("volume");
        tip(volumeTip);
        if (!audio::active())
            warning_row(c.hidden ? "There is no sound output in a hidden run."
                                 : "No sound output device was found: the game runs without sound.");
        // the parts of the sound, on top of the master volume (100 %: as the game mixes them)
        const auto part = [](const char* label, const char* id, int& value, const char* key, const char* tooltip) {
            row(label, tooltip);
            if (ImGui::SliderInt(id, &value, 0, 100, "%d %%", ImGuiSliderFlags_AlwaysClamp)) settings::changed(key);
            tip(tooltip);
        };
        part("Music", "##musicvolume", c.musicVolume, "music_volume",
             "The background music (and replacement music), on top of the master volume. The game's own Options "
             "menu has a music volume as well.");
        part("Sound effects", "##sfxvolume", c.sfxVolume, "sfx_volume",
             "Shots, hits, menu sounds and every other sound effect, on top of the master volume.");
        part("Voices", "##voicevolume", c.voiceVolume, "voice_volume",
             "The spoken lines of battles and cut scenes, on top of the master volume.");
        part("Movies", "##movievolume", c.movieVolume, "movie_volume",
             "The sound of the opening and ending movies, on top of the master volume.");
        checkbox("Mute in the background", "##mutebg", c.muteInBackground, "mute_in_background",
                 "No sound while another window has the focus.");
        checkbox("Mute during fast-forward", "##muteff", c.muteFastForward, "mute_fast_forward",
                 "No sound while the fast-forward key is active.");
        ImGui::EndTable();
    }
    ImGui::Spacing();
    note("Fast-forward at 2x to 4x and the battle speed play the sound faster and higher; unlimited fast-forward "
         "skips parts of it. The sound pauses with the game.");

    ImGui::SeparatorText("Music shuffle");
    if (begin_options("musicshuffle")) {
        const char* shuffleTip = "Every area, the normal battles and the boss battles play another song of the game: "
                                 "areas the songs of other areas, battles those of other battles. A place keeps its "
                                 "song until you shuffle again. Cut scenes, the title screen, results and the Sky "
                                 "Room's music list keep the original music.";
        row("Shuffle music", shuffleTip);
        if (ImGui::Checkbox("##musicshuffle", &c.musicShuffle)) {
            settings::changed("music_shuffle");
            music_shuffle::init();
        }
        tip(shuffleTip);
        ImGui::SameLine();
        ImGui::BeginDisabled(!c.musicShuffle);
        if (ImGui::SmallButton("Shuffle again")) music_shuffle::shuffle_again();
        ImGui::EndDisabled();
        tip("Draws the songs again: every place gets another one than now.");
        if (c.musicShuffle) {
            row("Status", nullptr);
            const std::string playing = music_shuffle::now_playing();
            ImGui::TextWrapped("Drawing %d. %s", c.musicShuffleSeed,
                               playing.empty() ? "The song that plays now is the original one."
                                               : ("Now playing: " + playing + ".").c_str());
        }
        ImGui::EndTable();
    }

    ImGui::SeparatorText("Replacement music");
    if (begin_options("musicpack")) {
        const char* packTip = "Your own music files play instead of the game's songs: put them into the folder below, "
                              "named by the song id (013.ogg) or the song's name (zako_battle.ogg); Ogg Vorbis, FLAC, "
                              "WAV or MP3. A song without a file plays as in the game. The song list below has the "
                              "song ids and where they play; the manual explains the loop files.";
        row("Replacement music", packTip);
        if (ImGui::Checkbox("##musicpack", &c.musicPack)) {
            settings::changed("music_pack");
            music_pack::rescan();
        }
        tip(packTip);
        const char* folderTip = "The folder of the replacement music (music_folder in settings.ini; empty: the folder "
                                "music next to MMXCM_PC.exe).";
        row("Folder", folderTip);
        ImGui::PushID("musicfolder");
        if (ImGui::SmallButton("Open")) {
            open_folder(music_pack::folder());
            music_pack::rescan();  // (a folder it created changes the status)
        }
        tip("Opens the folder (and creates it if it is not there yet).");
        ImGui::SameLine();
        if (ImGui::SmallButton("Rescan")) music_pack::rescan();
        tip("Reads the folder again after you added or renamed files (a song that plays goes on if its file stays "
            "the same).");
        ImGui::PopID();
        text_beside(utf8(music_pack::folder()).c_str());
        const char* listTip = "Writes a text file with every song of the game into the folder above: its number, its "
                              "name and where it plays. MMXCM_PC.exe --list-music shows the same list in a command prompt.";
        row("Song list", listTip);
        static std::string said = music_pack::kListFile;
        if (ImGui::SmallButton("Write")) {
            const std::filesystem::path file = music_pack::folder() / music_pack::kListFile;
            said = music_pack::write_list(file) ? std::string(music_pack::kListFile) + " written"
                                                : "Could not write " + utf8(file);
            music_pack::rescan();  // (a folder it created changes the status)
        }
        tip(listTip);
        text_beside(said.c_str(), "music_list.txt written");
        row("Status", nullptr);
        ImGui::TextWrapped("%s", music_pack::status().c_str());
        ImGui::EndTable();
    }
    note("A replacement starts, fades and stops where the game's song does; the game plays as with its own music.");

    ImGui::SeparatorText("Replacement sounds");
    if (begin_options("soundpack")) {
        const char* packTip = "Your own files play instead of the game's sound effects: put them into the folder below, "
                              "named by the number of the sound (180.wav); Ogg Vorbis, FLAC, WAV or MP3, up to 30 "
                              "seconds. The list of the last sounds shows the numbers. Voices are not replaced.";
        row("Replacement sounds", packTip);
        if (ImGui::Checkbox("##soundpack", &c.soundPack)) {
            settings::changed("sound_pack");
            sound_pack::rescan();
        }
        tip(packTip);
        const char* folderTip = "The folder of the replacement sounds (sound_folder in settings.ini; empty: the folder "
                                "sounds next to MMXCM_PC.exe).";
        row("Folder", folderTip);
        ImGui::PushID("soundfolder");
        if (ImGui::SmallButton("Open")) {
            open_folder(sound_pack::folder());
            sound_pack::rescan();  // (a folder it created changes the status)
        }
        tip("Opens the folder (and creates it if it is not there yet).");
        ImGui::SameLine();
        if (ImGui::SmallButton("Rescan")) sound_pack::rescan();
        tip("Reads the folder again after you added, changed or renamed files.");
        ImGui::PopID();
        text_beside(utf8(sound_pack::folder()).c_str());
        row("Status", nullptr);
        ImGui::TextWrapped("%s", sound_pack::status().c_str());
        ImGui::EndTable();
    }
    draw_last_sounds();
}

void reset_audio() {
    reset_keys({"volume", "music_volume", "sfx_volume", "voice_volume", "movie_volume", "mute_in_background",
                "mute_fast_forward", "music_shuffle", "music_shuffle_seed", "music_pack", "music_folder", "sound_pack",
                "sound_folder"});
    music_pack::rescan();
    sound_pack::rescan();
}

// ---- Graphics: texture packs (the rest of the tab is in settings_menu.cpp)

void draw_texture_pack() {
    HostConfig& c = host_config();
    if (!begin_options("texturepack")) return;
    const char* packTip = "Higher-resolution textures made for Dolphin (custom textures, tex1_*.png) replace the "
                          "game's own: put the pack's GXRP08 folder (a pack for the US release's GXRE08 works too) "
                          "into the folder below. The game itself is unchanged; effects copied from the screen keep "
                          "the original look.";
    row("HD texture pack", packTip);
    if (ImGui::Checkbox("##texturepack", &c.texturePack)) {
        settings::changed("texture_pack");
        texture_pack::rescan();
    }
    tip(packTip);
    const char* folderTip = "The folder of the texture packs (texture_folder in settings.ini; empty: the folder "
                            "textures next to MMXCM_PC.exe). It holds one folder per game ID: GXRP08, GXRE08 or GXR.";
    row("Folder", folderTip);
    ImGui::PushID("texturefolder");
    if (ImGui::SmallButton("Open")) {
        open_folder(texture_pack::folder());
        texture_pack::rescan();
    }
    tip("Opens the folder (and creates it if it is not there yet).");
    ImGui::SameLine();
    if (ImGui::SmallButton("Rescan")) texture_pack::rescan();
    tip("Reads the folder again after you added or changed files: every texture is loaded again.");
    ImGui::PopID();
    text_beside(utf8(texture_pack::folder()).c_str());
    row("Status", nullptr);
    ImGui::TextWrapped("%s", texture_pack::status().c_str());
    const char* dumpTip = "Writes every texture the game shows once as a PNG file into textures_dump/GXRP08 next to "
                          "MMXCM_PC.exe, named as Dolphin names them, so you can edit them into a texture pack. Turn "
                          "it off again when you are done (it slows down area changes a little).";
    row("Dump textures", dumpTip);
    if (ImGui::Checkbox("##texturedump", &c.textureDump)) {
        settings::changed("texture_dump");
        texture_pack::rescan();
    }
    tip(dumpTip);
    ImGui::SameLine();
    ImGui::PushID("dumpfolder");
    if (ImGui::SmallButton("Open")) open_folder(texture_pack::dump_folder());
    tip("Opens the dump folder (and creates it if it is not there yet).");
    ImGui::PopID();
    // (the row keeps its height when the dump is switched on or off)
    text_beside(texture_pack::dump_status().c_str(), "99999 new textures written");
    ImGui::EndTable();
}

void reset_texture_pack() {
    reset_keys({"texture_pack", "texture_folder", "texture_pack_async", "texture_dump"});
    texture_pack::rescan();
}

// ---- Gameplay

namespace {

int g_scrollGba = 0;  // --open-settings: menu frames that scroll the page to the GBA radar's section
int g_scrollQuick = 0;  // --test-load-popup: ... to the quick save section
int g_confirmSlot = -1;  // the slot whose Load button asks for a confirmation (-1: none)

// "quick save", "autosave", "save slot 3"
std::string slot_words(int slot) {
    if (slot == quicksave::kQuick) return "quick save";
    if (slot == quicksave::kAuto) return "autosave";
    return "save slot " + std::to_string(slot - quicksave::kSlot1 + 1);
}

// A Load button was pressed: on the title screen the slot loads at once, else a confirmation comes first.
void press_load(quicksave::Slot slot) {
    if (quicksave::load_needs_confirmation()) {
        g_confirmSlot = slot;
    } else {
        quicksave::request_load(slot, true);
        overlay::request_close();
    }
}

void load_button(quicksave::Slot slot, const quicksave::Info& info, const std::string& loadBlocker) {
    ImGui::PushID(static_cast<int>(slot));
    ImGui::BeginDisabled(!info.valid || info.locked || !loadBlocker.empty());
    if (ImGui::SmallButton("Load")) press_load(slot);
    ImGui::EndDisabled();
    if (!info.valid) ImGui::SetItemTooltip("Nothing to load yet.");
    else if (info.locked) ImGui::SetItemTooltip("%s", challenge::kRunOverText);
    else if (!loadBlocker.empty()) ImGui::SetItemTooltip("Loading is %s.", loadBlocker.c_str());
    else ImGui::SetItemTooltip("Loads it (in the field after a confirmation).");
    ImGui::PopID();
    ImGui::SameLine();
}

// The ten slots of the field menu's Extras page Save slots: where they are, and one line per slot that
// holds a save. They are saved in the field menu; loading works from here as well, also on the title
// screen.
void menu_slots(const std::string& loadBlocker) {
    note("Ten more save slots, each with a picture, are in the field menu (Y): Extras, page Save slots. The used ones "
         "can be loaded here too, also on the title screen.");
    int used = 0;
    if (ImGui::BeginTable("menuslots", 2, ImGuiTableFlags_SizingFixedFit)) {
        for (int i = 0; i < quicksave::kMenuSlots; ++i) {
            const auto slot = static_cast<quicksave::Slot>(quicksave::kSlot1 + i);
            const quicksave::Info info = quicksave::info(slot);
            if (!info.valid) continue;
            ++used;
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::AlignTextToFramePadding();
            ImGui::Text("Slot %d", i + 1);
            ImGui::TableSetColumnIndex(1);
            load_button(slot, info, loadBlocker);
            ImGui::TextUnformatted(info.text.c_str());
            tip(info.when.c_str());
        }
        ImGui::EndTable();
    }
    if (!used) ImGui::TextDisabled("No slot is used yet.");
}

// A quick save slot: what it holds, when it was saved, and its Load button.
void slot_row(const char* label, quicksave::Slot slot, const std::string& loadBlocker, const char* tooltip) {
    const quicksave::Info info = quicksave::info(slot);
    row(label, tooltip);
    load_button(slot, info, loadBlocker);
    if (info.valid) {
        ImGui::TextWrapped("%s", info.text.c_str());
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(1);
        ImGui::TextDisabled("%s", info.when.c_str());
    } else {
        ImGui::TextDisabled("%s", info.text.c_str());
    }
}

// The confirmation of a Load button while the game runs (progress since then is lost).
void draw_load_popup() {
    const char* const kPopup = "Load the saved game?";
    if (g_confirmSlot >= 0 && !ImGui::IsPopupOpen(kPopup)) {
        ImGui::OpenPopup(kPopup);
        log_info("quick save: the Load button of the %s asks for a confirmation", slot_words(g_confirmSlot).c_str());
    }
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal(kPopup, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        if (g_confirmSlot < 0) {  // (left open by ImGui after the menu closed: closed() dropped it)
            ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
            return;
        }
        const auto slot = static_cast<quicksave::Slot>(g_confirmSlot);
        const quicksave::Info info = quicksave::info(slot);
        ImGui::Text(slot >= quicksave::kSlot1 ? "Load %s?" : "Load the %s?", slot_words(slot).c_str());
        ImGui::TextUnformatted(info.text.c_str());
        ImGui::TextDisabled("%s", info.when.c_str());
        ImGui::TextUnformatted("Progress since then is lost. The memory card is not changed.");
        if (ImGui::Button("Load")) {
            log_info("quick save: the Load button's confirmation answered with Load");
            quicksave::request_load(slot, true);
            g_confirmSlot = -1;
            ImGui::CloseCurrentPopup();
            overlay::request_close();
        }
        ImGui::SameLine();
        // (ImGui closes no modal popup with Esc or B by itself, and the menu does not close while a
        // popup is open: both cancel here)
        if (ImGui::Button("Cancel") || (g_confirmSlot >= 0 && overlay::cancel_pressed())) {
            log_info("quick save: the Load button's confirmation cancelled");
            g_confirmSlot = -1;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SetItemTooltip("Esc or the controller's B button cancel as well.");
        ImGui::EndPopup();
    } else {
        g_confirmSlot = -1;  // (closed by ImGui itself)
    }
}

// Quick save and autosave (quicksave.h).
void draw_quicksave(HostConfig& c) {
    if (g_scrollQuick > 0) {
        ImGui::SetScrollHereY(0.0f);
        --g_scrollQuick;
    }
    ImGui::SeparatorText("Quick save");
    const std::string saveBlocker = quicksave::save_blocker();
    const std::string loadBlocker = quicksave::load_blocker();
    if (begin_options("quicksave")) {
        const char* saveTip = "Saves the game into the quick save slot, separate from the memory card, while Mega Man "
                              "X walks in the field (not during events, conversations, menus, battles or "
                              "transitions). Keys and a controller button: Controls, Hotkeys.";
        row("Quick save key", saveTip);
        ImGui::TextUnformatted(hotkey_text(input::kHotkeyQuickSave).c_str());
        tip(saveTip);
        ImGui::SameLine();
        ImGui::BeginDisabled(!saveBlocker.empty());
        if (ImGui::SmallButton("Save now")) quicksave::request_save();
        ImGui::EndDisabled();
        if (!saveBlocker.empty()) ImGui::SetItemTooltip("Saving is %s.", saveBlocker.c_str());
        else ImGui::SetItemTooltip("Saves into the quick save slot now.");
        const char* loadTip = "Loads the quick save: on the title screen at once, in the field after a "
                              "confirmation (the game goes back through the title, as after a game over's "
                              "Continue). Keys and a controller button: Controls, Hotkeys.";
        row("Quick load key", loadTip);
        ImGui::TextUnformatted(hotkey_text(input::kHotkeyQuickLoad).c_str());
        tip(loadTip);
        slot_row("Quick save slot", quicksave::kQuick, loadBlocker, "The game saved with the quick save key.");
        slot_row("Autosave slot", quicksave::kAuto, loadBlocker, "The game saved when you last entered an area.");
        const char* autoTip = "Saves into the autosave slot when you enter another area, once Mega Man X can walk "
                              "there (after a cut scene that starts there). The memory card is not changed.";
        row("Autosave", autoTip);
        static const char* const modes[] = {"Off", "When entering an area"};
        if (combo("##autosave", c.autosave, modes, 2, autoTip)) settings::changed("autosave");
        ImGui::BeginDisabled(c.autosave == 0);
        const char* intervalTip = "The least time between two autosaves: an area entered sooner is not saved (0: "
                                  "every area).";
        row("Autosave at most every", intervalTip);
        if (ImGui::SliderInt("##autosaveinterval", &c.autosaveInterval, 0, 30,
                             c.autosaveInterval == 0 ? "every area" : "%d min", ImGuiSliderFlags_AlwaysClamp))
            settings::changed("autosave_interval");
        tip(intervalTip);
        ImGui::EndDisabled();
        const char* positionTip = "Where a quick load puts Mega Man X: where he stood when the game was saved, or at "
                                  "the entrance he came into the area by (as the game's own saves do with the save "
                                  "point's).";
        row("Quick load starts", positionTip);
        static const char* const positions[] = {"Where he was saved", "At the area's entrance"};
        if (combo("##quickloadposition", c.quickLoadPosition, positions, 2, positionTip))
            settings::changed("quick_load_position");
        ImGui::EndTable();
    }
    menu_slots(loadBlocker);
    note("Quick saves, autosaves and the save slots are files of their own (save\\quick next to MMXCM_PC.exe): they "
         "never change the memory card, and the game's save points still save to it. They hold what a memory card "
         "save holds (chapter, area, party, items, events, play time).");
    draw_load_popup();
}

// The Game Boy Advance radar's section, the last one of the tab (gba.h).
void draw_gba(HostConfig& c) {
    if (g_scrollGba > 0) {
        ImGui::SetScrollHereY(0.0f);
        --g_scrollGba;
    }
    ImGui::SeparatorText("Game Boy Advance radar");
    if (begin_options("gba")) {
        const char* radarTip = "The treasure radar of the GameCube version: a Game Boy Advance on controller socket 2, 3 "
                               "or 4 shows hidden items around Mega Man X and beeps faster the closer one is. With it on, "
                               "the game finds a GBA there; start the radar in the field menu (Treasure Radar, from "
                               "chapter 4 on). Off: no GBA is connected, as on a console without one.";
        row("Radar", radarTip);
        static const char* const modes[] = {"Off", "Picture in a corner", "Second window"};
        // (a --gba-radar test switch shows and changes the mode of the run)
        int mode = gba::mode();
        if (combo("##gbaradar", mode, modes, 3, radarTip)) {
            if (c.gbaTestMode >= 0) {
                c.gbaTestMode = mode;
            } else {
                c.gbaRadar = mode;
                settings::changed("gba_radar");
            }
            gba::apply_settings();
        }
        const bool on = mode != gba::kModeOff;
        ImGui::BeginDisabled(!on);
        const char* statusTip = "What the GBA is doing. The game sends it the radar program when you choose Treasure "
                                "Radar in the field menu.";
        row("Status", statusTip);
        if (gba::linked()) ImGui::TextColored(ImVec4(0.45f, 0.85f, 0.45f, 1.0f), "%s", gba::status_text());
        else ImGui::TextWrapped("%s", gba::status_text());
        tip(statusTip);
        const char* portTip = "The controller socket the GBA is connected to. The game searches sockets 2, 3 and 4 in "
                              "turn (about 1.7 seconds each), so socket 2 connects fastest.";
        row("Controller socket", portTip);
        static const char* const ports[] = {"Socket 2", "Socket 3", "Socket 4"};
        int port = std::clamp(c.gbaPort, 2, 4) - 2;
        if (combo("##gbaport", port, ports, 3, portTip)) {
            c.gbaPort = port + 2;
            settings::changed("gba_port");
            gba::apply_settings();
        }
        const char* cornerTip = "Where the radar picture sits. In the field a picture that would cover the minimap "
                                "moves up above it (or beside it); in battles (with Only in the field off) every "
                                "corner covers part of the battle display. In widescreen that holds with the HUD at "
                                "the screen edges (and at the 16:9 edges in 16:9); with the centred HUD, or the 16:9 edges in 21:9 and 32:9, "
                                "the corners of the wide picture lie mostly beside it. In exclusive "
                                "fullscreen the window's radar shows here as well.";
        row("Corner", cornerTip);
        static const char* const corners[] = {"Top left", "Top right", "Bottom left", "Bottom right"};
        if (combo("##gbacorner", c.gbaCorner, corners, 4, cornerTip)) settings::changed("gba_overlay_corner");
        const char* sizeTip = "Automatic: the largest whole multiple of the GBA screen's 240x160 pixels up to a quarter "
                              "of the picture height, at least 1x (with Place: Window beside a 4:3 picture, fitted into "
                              "the bar). Every size is at most half the picture's width and height (3x needs a picture "
                              "of 1440x960, 4x one of 1920x1280), so a smaller window shows it smaller; \"now\" says "
                              "which size this window shows.";
        row("Size", sizeTip);
        static const char* const sizes[] = {"Automatic", "1x (240x160)", "2x (480x320)", "3x (720x480)", "4x (960x640)"};
        if (combo("##gbascale", c.gbaScale, sizes, 5, sizeTip)) settings::changed("gba_overlay_scale");
        if (const int percent = gba::overlay_percent(); mode == gba::kModeOverlay && percent > 0) {
            ImGui::SameLine();
            if (percent % 100 == 0) ImGui::TextDisabled("now %dx", percent / 100);
            else ImGui::TextDisabled("now %d.%02dx", percent / 100, percent % 100);
            tip(sizeTip);
        }
        const char* opacityTip = "How much of the game shows through the radar picture.";
        row("Opacity", opacityTip);
        if (ImGui::SliderInt("##gbaopacity", &c.gbaOpacity, 20, 100, "%d %%", ImGuiSliderFlags_AlwaysClamp))
            settings::changed("gba_overlay_opacity");
        tip(opacityTip);
        const char* anchorTip = "In the corner of the game picture, or of the window. Beside a 4:3 picture in a wide "
                                "window the window's corner lies in the black bar: the automatic size then fits the "
                                "radar into the bar (down to half size). A narrower bar, or a fixed size larger than "
                                "the bar, reaches into the game picture.";
        row("Place", anchorTip);
        static const char* const anchors[] = {"Game picture", "Window"};
        if (combo("##gbaanchor", c.gbaAnchor, anchors, 2, anchorTip)) settings::changed("gba_overlay_anchor");
        checkbox("Only in the field", "##gbafield", c.gbaFieldOnly, "gba_overlay_field_only",
                 "The picture hides in battles, menus and cut scenes, where the radar shows no items, and "
                 "while the field menu sends it the program (the menu shows the progress). Off, it stays there too; "
                 "in battles every corner then covers part of the battle display.");
        ImGui::EndDisabled();
        ImGui::BeginDisabled(mode != gba::kModeWindow);
        const char* topTip = "The radar window stays in front of other windows (for example beside a borderless "
                             "fullscreen game). Closing the radar window shows the radar in the corner instead.";
        row("Window always on top", topTip);
        if (ImGui::Checkbox("##gbaontop", &c.gbaWindowOnTop)) {
            settings::changed("gba_window_on_top");
            gba::apply_settings();
        }
        tip(topTip);
        ImGui::EndDisabled();
        ImGui::BeginDisabled(!on);
        checkbox("Sound", "##gbasound", c.gbaSound, "gba_sound",
                 "The radar's beep, faster and louder the closer a hidden item is, and the click of its zoom.");
        const char* volumeTip = "The volume of the radar's sounds (the master volume applies as well).";
        row("Sound volume", volumeTip);
        if (ImGui::SliderInt("##gbavolume", &c.gbaVolume, 0, 100, "%d %%", ImGuiSliderFlags_AlwaysClamp))
            settings::changed("gba_volume");
        tip(volumeTip);
        ImGui::EndDisabled();
        ImGui::EndTable();
    }
    note("The GBA's buttons: R zooms in, L zooms out, A makes the picture brighter, B darker. Keys and the "
         "controller layer (hold Back) are set in Controls.");
}

// The Difficulty section (difficulty.h): the random encounter rate, the difficulty and its four
// values (sliders at Custom; the other levels show their preset's values greyed out).
void draw_difficulty(HostConfig& c) {
    ImGui::SeparatorText("Difficulty");
    if (!begin_options("difficulty")) return;
    const char* encounterTip = "How often random battles start while you walk in the field, in percent of the "
                               "original rate: at 200 % the way between two random battles is half as long, at "
                               "50 % twice as long. Off: no random battles at all (the party then gains less EXP "
                               "and zenny on the way). Story, event and boss battles always start as in the game. "
                               "Below 100 %, Off included, a challenge run earns no badges; 100 % and more never "
                               "count against it. A challenge run with the rule No random battles has none whatever "
                               "is set here, and earns its badges. Applies at once.";
    row("Random encounters", encounterTip);
    static const int rates[] = {0, 25, 50, 75, 100, 125, 150, 175, 200};
    static const char* const rateNames[] = {"Off (none)", "25 %",  "50 %",  "75 %", "100 % (original)",
                                            "125 %",      "150 %", "175 %", "200 %"};
    constexpr int kRates = 9;
    int rate = kRates;
    for (int i = 0; i < kRates; ++i)
        if (rates[i] == c.encounterRate) rate = i;
    // a value of settings.ini between the steps shows as an entry of its own
    char other[48];
    std::snprintf(other, sizeof(other), "%d %% (settings.ini)", c.encounterRate);
    const char* items[kRates + 1];
    for (int i = 0; i < kRates; ++i) items[i] = rateNames[i];
    items[kRates] = other;
    if (challenge::blocks(challenge::kNoRandomBattles)) {
        // the rule fixes it for the run in play; the setting stays as it is
        ImGui::BeginDisabled();
        if (ImGui::BeginCombo("##encounterrate", rateNames[0])) ImGui::EndCombo();
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::TextDisabled("(challenge)");
        char fixed[200];
        std::snprintf(fixed, sizeof(fixed), "Fixed by the rule No random battles of the challenge run in play. The "
                      "setting (%d %%) counts again when the rule is switched off or another game is loaded.",
                      c.encounterRate);
        tip(fixed);
    } else if (combo("##encounterrate", rate, items, rate == kRates ? kRates + 1 : kRates, encounterTip) && rate < kRates) {
        c.encounterRate = rates[rate];
        settings::changed("encounter_rate");
    }

    const char* levelTip = "Easy: enemies have 75 % of their life energy and deal half the damage; a won battle gives "
                           "1.5 times the EXP and zenny. Normal: the original game. Hard: enemies have 1.5 times the "
                           "life energy and deal 1.5 times the damage; EXP and zenny as in the original. Custom: the "
                           "four values below. Every battle counts, story bosses included. Enemy life energy is set "
                           "when the enemies appear (a battle under way keeps it); damage applies from the next hit, "
                           "EXP and zenny on the next results screen.";
    row("Difficulty", levelTip);
    static const char* const levels[] = {"Easy", "Normal (original)", "Hard", "Custom"};
    if (combo("##difficulty", c.difficulty, levels, 4, levelTip)) settings::changed("difficulty");

    const bool custom = c.difficulty == difficulty::kCustom;
    struct Value {
        const char* label;
        const char* id;
        const char* key;
        difficulty::Value value;
        int* field;
        const char* tooltip;
    };
    const Value values[] = {
        {"Enemy life energy", "##enemyhp", "enemy_hp", difficulty::kEnemyHp, &c.customEnemyHp,
         "The enemies' life energy in percent of the original, story bosses included. Set when the enemies appear: a "
         "change applies from the next battle on."},
        {"Enemy damage", "##enemydamage", "enemy_damage", difficulty::kEnemyDamage, &c.customEnemyDamage,
         "The damage enemies deal to the party in percent of the original (at least 1 and at most 9999 a hit, as the "
         "damage numbers show it). Applies from the next hit."},
        {"EXP", "##exp", "exp", difficulty::kExp, &c.customExp,
         "The EXP of a won battle in percent of the original: the results screen shows it and the party gets it (the "
         "limits stay: level 99 or a New Game+'s level limit, the most EXP a battle and a character can have)."},
        {"Zenny", "##zenny", "zenny", difficulty::kZenny, &c.customZenny,
         "The zenny of a won battle in percent of the original: the results screen shows it and it goes into the purse "
         "(at most 9,999,999 zenny, as in the game)."},
    };
    // (the last sentence of each tooltip: whether these four values keep a challenge run's badges)
    using namespace difficulty;
    const int now[4] = {percent(kEnemyHp), percent(kEnemyDamage), percent(kExp), percent(kZenny)};
    const challenge::Easier easier = challenge::easier(now, 100, challenge::rules());
    const std::string limit = std::to_string(reward_limit(now[kEnemyHp], now[kEnemyDamage]));
    const std::string badges = easier == challenge::Easier::kNo ? "These four values keep the badges of a challenge run."
                               : easier == challenge::Easier::kFights
                                   ? "A battle with enemies below 100 % costs a challenge run its badges."
                                   : "A won battle with these values costs a challenge run its badges: EXP and zenny would "
                                     "have to be at " + limit + " % at most.";
    for (const Value& v : values) {
        const std::string tooltip = v.tooltip + ("\n\n" + badges);
        row(v.label, tooltip.c_str());
        ImGui::BeginDisabled(!custom);
        int shown = custom ? *v.field : difficulty::percent(c.difficulty, v.value);
        bool changed = step_slider(v.id, shown, difficulty::min_percent(v.value), difficulty::max_percent(v.value), 5);
        tip(tooltip.c_str());
        ImGui::SameLine();
        ImGui::PushID(v.id);
        if (ImGui::SmallButton("100 %") && shown != 100) {
            shown = 100;
            changed = true;
        }
        tip("Back to the original.");
        ImGui::PopID();
        if (changed && custom) {
            *v.field = shown;
            settings::changed(v.key);
        }
        ImGui::EndDisabled();
    }
    ImGui::EndTable();
    note(custom ? "The sliders move in steps of 5 %; Ctrl+click one to type any value. Boss rush best times are only "
                  "kept with enemy life energy and damage at 100 %."
                : "Choose Custom to set the four values yourself. Boss rush best times are only kept at Normal "
                  "difficulty.");
    note("A challenge run keeps its badges while enemy life energy and damage are at 100 % or more, EXP and zenny no "
         "higher than the higher one of these two, and random encounters at 100 % or more (or with the rule No random "
         "battles). What counts is what is set when a battle is fought and won, not the order you set it in.");
    if (const int most = challenge::battle_limit(); most >= 0)
        note(("The battle under way counts with the enemies it was fought with so far: won with EXP and zenny at " +
              std::to_string(most) + " % at most it keeps the badges.").c_str());
}

}  // namespace

void scroll_to_gba() { g_scrollGba = 4; }

void closed() {
    if (g_confirmSlot < 0) return;
    g_confirmSlot = -1;
    log_info("quick save: the Load button's confirmation dropped (the menu closed)");
}

void test_load_button(int slot) {
    g_scrollQuick = 4;
    press_load(static_cast<quicksave::Slot>(slot));
}

void draw_gameplay() {
    poll_folder();
    HostConfig& c = host_config();

    ImGui::SeparatorText("Battles, messages and walking");
    if (begin_options("speed")) {
        const char* battleTip = "The game runs this much faster while a battle is on screen, from the encounter to the "
                                "end of the results screen; the sound plays faster too. The battle itself plays as at "
                                "1x, only quicker. The timed presses of Action Triggers and Final Strikes run at 1x "
                                "(from half a second before them), so their timing stays the original one; the rest of "
                                "their scenes is quicker, and holding a direction in a battle menu repeats faster. "
                                "2x and 3x need a fast CPU, which VSync does not hold back: a slower PC runs the "
                                "battle as fast as it can (with VSync it may show fewer pictures; the sound follows "
                                "the speed reached), and mmxcm.log names the reasons. With the fast-forward key held the "
                                "speeds multiply.";
        row("Battle speed", battleTip);
        static const char* const battleSpeeds[] = {"1x (original)", "1.5x", "2x", "3x"};
        static const int percents[] = {100, 150, 200, 300};
        int battle = c.battleSpeed >= 300 ? 3 : c.battleSpeed >= 200 ? 2 : c.battleSpeed >= 150 ? 1 : 0;
        if (combo("##battlespeed", battle, battleSpeeds, 4, battleTip)) {
            c.battleSpeed = percents[battle];
            settings::changed("battle_speed");
        }
        const char* textTip = "How dialogue and message windows write their text. Normal: letter by letter at the "
                              "speed of the game's own Message Speed option. Fast: 3 letters a frame. Instant: the "
                              "whole page at once. A still turns the page (nothing turns by itself); pages the game "
                              "turns on its own keep their timing. Battle messages always show at once.";
        row("Text speed", textTip);
        static const char* const textSpeeds[] = {"Normal (game option)", "Fast", "Instant"};
        if (combo("##textspeed", c.textSpeed, textSpeeds, 3, textTip)) settings::changed("text_speed");
        const char* walkTip = "Mega Man X walks and runs faster in the field; the dash and scripted walks stay. Random "
                              "battles still come after the same distance. Where a countdown, an alarm, guards or a "
                              "conveyor belt run he keeps the original speed; a short notice says so in timed "
                              "sections. A convenience, no cheat: achievements, "
                              "challenge badges and boss rush times keep counting.";
        row("Walking speed", walkTip);
        static const char* const walkSpeeds[] = {"1x (original)", "1.5x", "2x"};
        static const int walkPercents[] = {100, 150, 200};
        int walk = c.walkSpeed >= 200 ? 2 : c.walkSpeed >= 150 ? 1 : 0;
        if (combo("##walkspeed", walk, walkSpeeds, 3, walkTip)) {
            c.walkSpeed = walkPercents[walk];
            settings::changed("walk_speed");
        }
        if (const char* held = c.walkSpeed != 100 ? game_state::walk_speed_held() : nullptr) {
            ImGui::SameLine();
            ImGui::TextDisabled("1x here");
            ImGui::SetItemTooltip("The original speed here: %s.", held);
        }
        const char* infoTip = "Enemy information in a small row under each enemy, in the game's font. Life "
                              "energy: a short bar and the value, as the battle counts it (difficulty and "
                              "cheats included). With weak points: also the elements that hurt it more or less, "
                              "once you have defeated that enemy type at least once (the enemy lexicon's count); "
                              "others show ???. Hidden while a battle menu, an Action Trigger, a Final Strike or "
                              "the results are on screen.";
        row("Enemy info", infoTip);
        static const char* const infoModes[] = {"Off", "Life energy", "Life energy and weak points"};
        if (combo("##battleinfo", c.battleInfo, infoModes, 3, infoTip)) settings::changed("battle_info");
        const char* whoTip = "Which enemies the enemy info shows. Target: only the enemy the party aims at, while "
                             "a command is chosen and while it plays. All: every enemy.";
        row("Enemy info for", whoTip);
        static const char* const whoModes[] = {"Target", "All enemies"};
        if (combo("##battleinfowho", c.battleInfoAll, whoModes, 2, whoTip)) settings::changed("battle_info_enemies");
        ImGui::EndTable();
    }

    draw_difficulty(c);

    ImGui::SeparatorText("Fast-forward");
    if (begin_options("fastforward")) {
        const char* modeTip = "Hold: the game runs faster while the key is held. Toggle: one press switches "
                              "fast-forward on, the next one off. Keys and a controller button: Controls, Hotkeys.";
        row("Fast-forward key", modeTip);
        static const char* const modes[] = {"Hold", "Toggle"};
        if (combo("##ffmode", c.ffMode, modes, 2, modeTip)) settings::changed("ff_mode");
        const std::string keys = hotkey_text(input::kHotkeyFastForward);
        ImGui::SameLine();
        if (ImGui::CalcTextSize(keys.c_str()).x > ImGui::GetContentRegionAvail().x) ImGui::NewLine();  // (with a button: below)
        ImGui::TextDisabled("%s", keys.c_str());
        const char* speedTip = "Unlimited runs as fast as the computer can (the sound skips). 2x to 4x keep a "
                               "steady speed and play the sound faster.";
        row("Fast-forward speed", speedTip);
        static const char* const speeds[] = {"Unlimited", "2x", "3x", "4x"};
        int speed = c.ffSpeed < 2 ? 0 : c.ffSpeed - 1;
        if (combo("##ffspeed", speed, speeds, 4, speedTip)) {
            c.ffSpeed = speed == 0 ? 0 : speed + 1;
            settings::changed("ff_speed");
        }
        ImGui::EndTable();
    }

    ImGui::SeparatorText("Pause");
    if (begin_options("pause")) {
        const char* keyTip = "Pauses the game and continues it. Keys and a controller button: Controls, Hotkeys.";
        row("Pause key", keyTip);
        ImGui::TextUnformatted(hotkey_text(input::kHotkeyPause).c_str());
        tip(keyTip);
        checkbox("Pause in the background", "##pausebg", c.pauseOnFocusLoss, "pause_on_focus_loss",
                 "The game pauses while another window has the focus and continues when its window is in "
                 "front again.");
        checkbox("Extras in the field menu", "##pauseextras", c.pauseMenuExtras, "pause_menu_extras",
                 "The field menu (Y) gets one more entry at the end of its list, Extras, with pages of the port "
                 "in the game's own windows, font and language, turned with L and R: the next objective, ten "
                 "save slots with a picture of the scene, more options (battle and text speed, enemy info, "
                 "random encounters, difficulty), auto battle (its mode and boss battles), hints and markers "
                 "(the dispatch notice, the load recap, the chest markers, the Challenges window), the "
                 "challenge rules and badges, a checklist of the treasure chests, "
                 "equipment sets (three per character, kept with the saves), statistics, chapters and records, "
                 "the Mettaur dispatch times, the Force Metal recipes, the enemy lexicon and achievements (in a "
                 "randomized game also the randomizer). Off: the original menu. Applies the next time the menu "
                 "opens.");
        ImGui::EndTable();
    }

    draw_quicksave(c);

    ImGui::SeparatorText("Screenshots");
    if (begin_options("screenshots")) {
        const char* keyTip = "Saves the game picture (without the brightness and gamma of the window) as a PNG "
                             "file. Keys and a controller button: Controls, Hotkeys.";
        row("Screenshot key", keyTip);
        ImGui::TextUnformatted(hotkey_text(input::kHotkeyScreenshot).c_str());
        tip(keyTip);
        const char* folderTip = "Where the screenshot key saves its pictures (MMXCM_PC_<date>_<time>.png).";
        row("Folder", folderTip);
        ImGui::TextWrapped("%s", utf8(host_screenshot_dir()).c_str());
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(1);
        bool waiting = false;
        {
            std::lock_guard<std::mutex> lock(g_dialog.mutex);
            waiting = g_dialog.open;
        }
        ImGui::BeginDisabled(waiting);
        if (ImGui::Button("Change...")) choose_folder();
        ImGui::EndDisabled();
        ImGui::SetItemTooltip("Choose another folder.");
        ImGui::SameLine();
        if (ImGui::Button("Open##shots")) open_folder(host_screenshot_dir());
        ImGui::SetItemTooltip("Shows the folder.");
        ImGui::SameLine();
        ImGui::BeginDisabled(c.screenshotFolder.empty());
        if (ImGui::Button("Default##shots")) settings::reset("screenshot_folder");
        ImGui::EndDisabled();
        ImGui::SetItemTooltip("The folder screenshots next to MMXCM_PC.exe.");
        const char* sizeTip = "The internal resolution keeps every rendered pixel (the console's 640x448 is a little "
                              "wider than 4:3 in pixels); 4:3 (with native widescreen its shape: 16:9, 21:9 or 32:9) "
                              "scales the width to the shape the window shows.";
        row("Picture size", sizeTip);
        const bool wide = gx_widescreen();
        const int efbW = gx_efb_width(), scale = gx_scale(), w = efbW * scale, h = 448 * scale;
        char internal[64], shown[64];
        std::snprintf(internal, sizeof(internal), "Internal (%d x %d)", w, h);
        if (wide)
            std::snprintf(shown, sizeof(shown), "%s (%d x %d)", host_wide_shape(efbW).c_str(),
                          h * 4 * efbW / (3 * 640), h);
        else
            std::snprintf(shown, sizeof(shown), "4:3 (%d x %d)", h * 4 / 3, h);
        const char* const sizes[] = {internal, shown};
        int size = c.screenshot43 ? 1 : 0;
        if (combo("##shotsize", size, sizes, 2, sizeTip)) {
            c.screenshot43 = size == 1;
            settings::changed("screenshot_43");
        }
        ImGui::EndTable();
    }

    ImGui::SeparatorText("Window and on-screen display");
    if (begin_options("window")) {
        checkbox("Show frame rate", "##fps", c.showFps, "show_fps",
                 "Frames per second, frame time and game speed in the top left corner.");
        checkbox("Notifications", "##notify", c.notifications, "notifications",
                 "Short messages at the bottom left (screenshot saved, controller connected...) and the "
                 "fast-forward mark at the top right.");
        checkbox("Hide mouse cursor", "##cursor", c.hideCursor, "hide_cursor",
                 "The mouse cursor disappears over the game after 2 seconds without movement.");
        checkbox("Remember window", "##remember", c.rememberWindow, "remember_window",
                 "The window opens at the size and position it had when the game was closed, and in fullscreen "
                 "if it was closed in fullscreen.");
        ImGui::EndTable();
    }

    ImGui::SeparatorText("Game");
    if (begin_options("game")) {
        const char* languageTip = "The console's system language, which the game's text and voices follow. "
                                  "Applies the next time you start the game.";
        row("Language", languageTip);
        static const char* const languages[] = {"English", "German", "French"};
        int language = std::atoi(settings::next("language").c_str());
        if (combo("##language", language, languages, 3, languageTip))
            settings::set("language", std::to_string(language));
        const bool languageNext = settings::next("language") != settings::get("language");
        tag(Apply::Restart, languageNext);
        const char* dvdTip = "Loading takes as long as on the console: disc drive, memory card and sound uploads. "
                             "Off, loading is near instant. Applies the next time you start the game.";
        row("Console loading times", dvdTip);
        bool dvd = settings::next("dvd_timing") == "1";
        if (ImGui::Checkbox("##dvdtiming", &dvd)) settings::set("dvd_timing", dvd ? "1" : "0");
        tip(dvdTip);
        const bool dvdNext = settings::next("dvd_timing") != settings::get("dvd_timing");
        tag(Apply::Restart, dvdNext);
        if (languageNext || dvdNext) warning_row("Applies the next time you start the game.");
        ImGui::EndTable();
    }

    ImGui::SeparatorText("Discord");
    if (begin_options("discord")) {
        const char* presenceTip = "While Discord runs on this PC, your Discord profile shows what you do in the game: "
                                  "area, chapter, party, battles and cutscenes, with the time since the game started.";
        row("Rich Presence", presenceTip);
        if (ImGui::Checkbox("##discord", &c.discordPresence)) {
            settings::changed("discord_presence");
            discord_presence::apply_settings();  // connects or disconnects at once
        }
        tip(presenceTip);
        const char* namesTip = "The language of the area, character and boss names and the chapter titles: English, or "
                               "the language the game runs in. The other words stay English.";
        row("Names", namesTip);
        static const char* const names[] = {"English", "Game language"};
        if (combo("##discordnames", c.discordNames, names, 2, namesTip)) settings::changed("discord_names");
        const char* statusTip = "Connected: Discord shows the presence. Discord not running: the game connects as soon "
                                "as Discord starts.";
        row("Status", statusTip);
        const ImVec4 green(0.45f, 0.85f, 0.45f, 1.0f);
        if (discord_presence::connected()) ImGui::TextColored(green, "%s", discord_presence::status_text());
        else ImGui::TextUnformatted(discord_presence::status_text());
        tip(statusTip);
        ImGui::EndTable();
    }
    note("Visible on your Discord profile while activity sharing is on (Discord: User Settings, Activity Privacy, "
         "Share my activity). Turn Rich Presence off here to hide it.");

    draw_gba(c);
}

void reset_gameplay() {
    if (!challenge::blocks(challenge::kNoRandomBattles)) reset_keys({"encounter_rate"});  // (fixed: it stays as it is)
    reset_keys({"battle_speed", "text_speed", "walk_speed", "battle_info", "battle_info_enemies", "difficulty", "enemy_hp", "enemy_damage", "exp",
                "zenny", "ff_mode", "ff_speed", "pause_on_focus_loss", "pause_menu_extras", "autosave",
                "autosave_interval", "quick_load_position", "screenshot_folder", "screenshot_43", "show_fps",
                "notifications", "hide_cursor", "remember_window", "language", "dvd_timing", "discord_presence",
                "discord_names", "gba_radar", "gba_port", "gba_overlay_corner",
                "gba_overlay_scale", "gba_overlay_opacity", "gba_overlay_anchor", "gba_overlay_field_only",
                "gba_window_on_top", "gba_sound", "gba_volume"});
    discord_presence::apply_settings();
    gba::apply_settings();
}

// ---- About

void draw_about() {
    poll_folder();
    const HostConfig& c = host_config();
    ImGui::Text("MMXCM_PC %s", MMXCM_VERSION);
    note("A native PC port of Mega Man X Command Mission (GameCube, PAL release GXRP08): the game's code "
         "reconstructed in C++, not an emulator.");

    ImGui::SeparatorText("System");
    if (begin_options("system")) {
        auto text_row = [](const char* label, const char* text) {
            row(label, nullptr);
            ImGui::TextWrapped("%s", text);
        };
        const char* renderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
        const char* version = reinterpret_cast<const char*>(glGetString(GL_VERSION));
        text_row("Graphics card", renderer ? renderer : "?");
        text_row("OpenGL", version ? version : "?");
        char line[96];
        std::snprintf(line, sizeof(line), "%dx (up to %dx on this graphics card)%s%s", gx_scale(),
                      gx_max_scale(gx_efb_width()), gx_widescreen() ? ", native " : "",
                      gx_widescreen() ? host_wide_shape(gx_efb_width()).c_str() : "");
        text_row("Internal resolution", line);
        if (gx_msaa() > 1)
            std::snprintf(line, sizeof(line), "%dx MSAA (up to %dx on this graphics card)", gx_msaa(), gx_caps().maxMsaa);
        else if (gx_caps().maxMsaa >= 2)
            std::snprintf(line, sizeof(line), "Off (MSAA up to %dx on this graphics card)", gx_caps().maxMsaa);
        else
            std::snprintf(line, sizeof(line), "Off (not supported on this graphics card)");
        text_row("Anti-aliasing", line);
        const int sdl = SDL_GetVersion();
        std::snprintf(line, sizeof(line), "SDL %d.%d.%d, Dear ImGui %s", SDL_VERSIONNUM_MAJOR(sdl),
                      SDL_VERSIONNUM_MINOR(sdl), SDL_VERSIONNUM_MICRO(sdl), IMGUI_VERSION);
        text_row("Libraries", line);
        ImGui::EndTable();
    }

    ImGui::SeparatorText("Folders");
    if (begin_options("folders")) {
        path_row("Game data", c.gameRoot, true, "The extracted game (path= in settings.ini).");
        path_row("Saves", host_save_dir(), true,
                 "Memory card saves: cardA holds the files of memory card slot A, quick the quick save and the "
                 "autosave.");
        path_row("Screenshots", host_screenshot_dir(), true, "Pictures of the screenshot key.");
        path_row("Log", host_log_dir(), true,
                 "mmxcm.log: what the game does in this run; mmxcm.previous.log: the run before; mmxcm_crash.dmp "
                 "and mmxcm_crash.log: the last crash or hang (a minidump and the log up to it). Please include "
                 "them in a bug report.");
        const std::filesystem::path ini = settings::file();
        std::error_code ec;
        if (std::filesystem::exists(ini, ec)) path_row("Settings", ini, false, "settings.ini in a text editor.");
        else path_row("Settings", host_exe_dir(), true, "settings.ini is created there when a setting is saved.");
        ImGui::EndTable();
    }
    note("settings.ini can also be edited with a text editor while the game is closed. Edits made while it runs "
         "take effect at the next start (the menu rewrites only the options it changed).");

    ImGui::SeparatorText("Controls");
    draw_controls_overview();
    note("Change them in the Controls tab.");

    ImGui::SeparatorText("Legal");
    note("Mega Man X Command Mission is (c) Capcom. This project is not affiliated with or endorsed by Capcom or "
         "Nintendo and contains none of their code or assets. Third-party licenses: THIRD_PARTY_NOTICES.txt "
         "next to MMXCM_PC.exe.");
}

}  // namespace settings_tabs
