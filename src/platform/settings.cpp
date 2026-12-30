// settings.ini: the key table, the loader and the writer that keeps the player's file as it is.
#include "platform/settings.h"

#include "common/log.h"
#include "platform/host.h"
#include "platform/new_game_plus.h"
#include "platform/ngplus_enemies.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <sstream>
#include <vector>

namespace settings {
namespace {

using Parse = bool (*)(HostConfig&, const std::string&);
using Format = std::string (*)(const HostConfig&);

struct Entry {
    Def def;
    Parse parse;
    Format format;
    const char* oldKey = nullptr;  // the key's name in an older version: still read, and renamed when it is saved
};

std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
    return s.substr(a, b - a);
}

bool parse_bool(const std::string& v, bool& out) {
    const std::string s = lower(v);
    if (s == "1" || s == "true" || s == "yes" || s == "on") out = true;
    else if (s == "0" || s == "false" || s == "no" || s == "off") out = false;
    else return false;
    return true;
}

bool parse_int(const std::string& v, int& out) {
    if (v.empty()) return false;
    char* end = nullptr;
    const long n = std::strtol(v.c_str(), &end, 10);
    if (*end != '\0') return false;
    out = static_cast<int>(n);
    return true;
}

std::string format_bool(bool b) { return b ? "1" : "0"; }

// One of `names`, or its index as a number.
bool parse_choice(const std::string& v, std::initializer_list<const char*> names, int& out) {
    const std::string s = lower(v);
    int i = 0;
    for (const char* n : names) {
        if (s == n) {
            out = i;
            return true;
        }
        ++i;
    }
    int n = 0;
    if (parse_int(s, n) && n >= 0 && n < static_cast<int>(names.size())) {
        out = n;
        return true;
    }
    return false;
}

const char* const kFilterNames[] = {"bilinear", "nearest", "area"};

// window_x / window_y: a number, or empty for "not set" (centered).
bool parse_position(const std::string& v, int& out) {
    if (v.empty()) {
        out = kNoWindowPos;
        return true;
    }
    int n = 0;
    if (!parse_int(v, n) || n == kNoWindowPos) return false;
    out = n;
    return true;
}

std::string format_position(int v) { return v == kNoWindowPos ? std::string() : std::to_string(v); }

#define BOOL_KEY(field) \
    [](HostConfig& c, const std::string& v) { return parse_bool(v, c.field); }, \
    [](const HostConfig& c) { return format_bool(c.field); }
#define INT_KEY(field) \
    [](HostConfig& c, const std::string& v) { return parse_int(v, c.field); }, \
    [](const HostConfig& c) { return std::to_string(c.field); }
#define RANGE_KEY(field, lo, hi) \
    [](HostConfig& c, const std::string& v) { \
        int n = 0; \
        if (!parse_int(v, n)) return false; \
        c.field = std::clamp(n, lo, hi); \
        return true; \
    }, \
    [](const HostConfig& c) { return std::to_string(c.field); }

// Controls (input.h): key_* (keys of a GameCube input), pad_* (controller inputs), hotkey_* (keys) and
// pad_hotkey_*, pad_gc_hotkey_* (one controller input).
template <int C>
bool parse_key_list(HostConfig& c, const std::string& v) {
    return input::parse_keys(v, c.controls.keys[C].data(), input::kKeySlots);
}
template <int C>
std::string format_key_list(const HostConfig& c) {
    return input::format_keys(c.controls.keys[C].data(), input::kKeySlots);
}
template <int P, int C>
bool parse_pad_list(HostConfig& c, const std::string& v) {
    return input::parse_pad(v, c.controls.profiles[P].pad[C].data(), input::kPadSlots);
}
template <int P, int C>
std::string format_pad_list(const HostConfig& c) {
    return input::format_pad(c.controls.profiles[P].pad[C].data(), input::kPadSlots);
}
template <int H>
bool parse_hotkey_list(HostConfig& c, const std::string& v) {
    return input::parse_keys(v, c.controls.hotkeys[H].data(), input::kHotkeySlots);
}
template <int H>
std::string format_hotkey_list(const HostConfig& c) {
    return input::format_keys(c.controls.hotkeys[H].data(), input::kHotkeySlots);
}
template <int P, int H>
bool parse_hotkey_pad(HostConfig& c, const std::string& v) {
    return input::parse_pad(v, &c.controls.profiles[P].hotkeys[H], 1);
}
template <int P, int H>
std::string format_hotkey_pad(const HostConfig& c) {
    return input::format_pad(&c.controls.profiles[P].hotkeys[H], 1);
}
// The GBA radar's controller layer (input.h GbaPadControl): the layer button (also Back) and the
// inputs that press the GBA's buttons while it is held.
template <int P, int C>
bool parse_gba_pad(HostConfig& c, const std::string& v) {
    auto& row = c.controls.profiles[P].gba[C];
    if (C == input::kGbaLayer) {
        input::PadSource s{};
        if (!input::parse_gba_layer(v, s)) return false;
        row = {};
        row[0] = s;
        return true;
    }
    return input::parse_pad(v, row.data(), input::kPadSlots);
}
template <int P, int C>
std::string format_gba_pad(const HostConfig& c) {
    const auto& row = c.controls.profiles[P].gba[C];
    if (C == input::kGbaLayer) return input::format_gba_layer(row[0]);
    return input::format_pad(row.data(), input::kPadSlots);
}
#define GBAPAD(profile, control, sources, comment) \
    {{input::kGbaPadSettings[input::profile][input::control], sources, comment, Apply::Live, true}, \
     parse_gba_pad<input::profile, input::control>, format_gba_pad<input::profile, input::control>}
#define KEYS(control, keys, comment) \
    {{input::kKeySettings[input::control], keys, comment, Apply::Live, true}, parse_key_list<input::control>, \
     format_key_list<input::control>}
#define PAD(control, sources, comment) \
    {{input::kPadSettings[input::kProfileStandard][input::control], sources, comment, Apply::Live, true}, \
     parse_pad_list<input::kProfileStandard, input::control>, format_pad_list<input::kProfileStandard, input::control>}
#define GCPAD(control, sources, comment) \
    {{input::kPadSettings[input::kProfileGameCube][input::control], sources, comment, Apply::Live, true}, \
     parse_pad_list<input::kProfileGameCube, input::control>, format_pad_list<input::kProfileGameCube, input::control>}
// pad_stick / pad_cstick of a profile: left, right (stick), dpad, none (the C stick only)
template <int P, bool C>
bool parse_stick(HostConfig& c, const std::string& v) {
    input::PadBindings& b = c.controls.profiles[P];
    if (C) return parse_choice(v, {"left", "right", "dpad", "none"}, b.cstick);
    return parse_choice(v, {"left", "right", "dpad"}, b.stick);
}
const char* const kStickNames[] = {"left", "right", "dpad", "none"};
template <int P, bool C>
std::string format_stick(const HostConfig& c) {
    const input::PadBindings& b = c.controls.profiles[P];
    return kStickNames[std::clamp(C ? b.cstick : b.stick, 0, 3)];
}
#define STICK(profile, cstick, value, comment) \
    {{input::kStickSettings[input::profile][cstick ? 1 : 0], value, comment, Apply::Live, true}, \
     parse_stick<input::profile, cstick>, format_stick<input::profile, cstick>}
const char* const kPromptNames[] = {"automatic", "gamecube", "xbox", "playstation", "nintendo", "keyboard"};
#define HOTKEY(hotkey, keys, comment) \
    {{input::kHotkeySettings[input::hotkey], keys, comment, Apply::Live, true}, parse_hotkey_list<input::hotkey>, \
     format_hotkey_list<input::hotkey>}
#define PADHOTKEY(profile, hotkey, comment) \
    {{input::kHotkeyPadSettings[input::profile][input::hotkey], "", comment, Apply::Live, true}, \
     parse_hotkey_pad<input::profile, input::hotkey>, format_hotkey_pad<input::profile, input::hotkey>}

const Entry kEntries[] = {
    {{"path", "", "", Apply::Restart, false},
     [](HostConfig& c, const std::string& v) {
         c.gameRoot = std::filesystem::path(std::u8string(v.begin(), v.end()));
         return true;
     },
     [](const HostConfig& c) { return utf8(c.gameRoot); }},
    {{"scale", "2", "Internal resolution as a multiple of the console's 640x448 (1 = original).", Apply::OnApply, false},
     INT_KEY(renderScale)},
    {{"width", "1280", "Window width at start.", Apply::Live, false}, INT_KEY(windowWidth)},
    {{"height", "960", "Window height at start.", Apply::Live, false}, INT_KEY(windowHeight)},
    {{"fullscreen", "0", "Start in fullscreen (F11 or Alt+Enter switches while playing).", Apply::Live, false},
     BOOL_KEY(fullscreen)},
    {{"fullscreen_mode", "borderless",
      "Fullscreen kind: borderless (desktop resolution) or exclusive (switches the display mode).", Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"borderless", "exclusive"}, c.fullscreenMode); },
     [](const HostConfig& c) { return std::string(c.fullscreenMode == 1 ? "exclusive" : "borderless"); }},
    {{"fullscreen_resolution", "",
      "Exclusive fullscreen mode as WIDTHxHEIGHT@HZ, for example 1920x1080@60 (empty: the desktop mode).",
      Apply::OnApply, true},
     [](HostConfig& c, const std::string& v) {
         if (v.empty()) {
             c.fullscreenRes.clear();
             return true;
         }
         int w = 0, h = 0;
         float hz = 0;
         char rest = 0;
         const int n = std::sscanf(v.c_str(), "%dx%d@%f%c", &w, &h, &hz, &rest);
         if ((n != 2 && n != 3) || w <= 0 || h <= 0 || hz < 0) return false;
         c.fullscreenRes = v;
         return true;
     },
     [](const HostConfig& c) { return c.fullscreenRes; }},
    {{"stretch", "0", "Stretch the picture to the window instead of keeping 4:3.", Apply::Live, false}, BOOL_KEY(stretch)},
    {{"integer_scale", "0", "4:3 picture at a whole multiple of the internal height (sharp scaling; stretch=0 only).",
      Apply::Live, true},
     BOOL_KEY(integerScale)},
    {{"widescreen", "0",
      "Native widescreen (Hor+): 0 (off, 4:3), 1 (16:9), 21:9, 32:9 or auto (the window's shape, 4:3 to 32:9): "
      "more of the scene at the sides; menus and movies stay 4:3 in the centre, the HUD as set by widescreen_hud.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         const int mode = parse_widescreen(v);
         if (mode < 0) return false;
         c.widescreen = mode;
         return true;
     },
     [](const HostConfig& c) {
         // (off and 16:9 keep the 0 / 1 of older versions)
         switch (c.widescreen) {
         case kWide16x9: return std::string("1");
         case kWide21x9: return std::string("21:9");
         case kWide32x9: return std::string("32:9");
         case kWideAuto: return std::string("auto");
         default: return std::string("0");
         }
     }},
    {{"widescreen_hud", "center",
      "HUD with widescreen: center (in the 4:3 centre), edges (battle status and menus, turn order, command "
      "help and minimap at the screen edges) or 16:9 (at the edges of a centred 16:9 area, for 21:9 and 32:9).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"center", "edges", "16:9"}, c.widescreenHud); },
     [](const HostConfig& c) {
         return std::string(c.widescreenHud == 1 ? "edges" : c.widescreenHud == 2 ? "16:9" : "center");
     }},
    {{"screen_filter", "bilinear",
      "Scaling of the picture to the window: bilinear, nearest (sharp pixels) or area (smooth downscaling).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"bilinear", "nearest", "area"}, c.screenFilter); },
     [](const HostConfig& c) { return std::string(kFilterNames[std::clamp(c.screenFilter, 0, 2)]); }},
    {{"brightness", "100", "Picture brightness in percent (50 to 150).", Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         int n = 0;
         if (!parse_int(v, n)) return false;
         c.brightness = std::clamp(n, 50, 150);
         return true;
     },
     [](const HostConfig& c) { return std::to_string(c.brightness); }},
    {{"gamma", "100", "Picture gamma in percent of 1.0 (50 to 200; above 100 brightens dark parts).", Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         int n = 0;
         if (!parse_int(v, n)) return false;
         c.gamma = std::clamp(n, 50, 200);
         return true;
     },
     [](const HostConfig& c) { return std::to_string(c.gamma); }},
    {{"anisotropy", "1", "Anisotropic texture filtering: 1 (off), 2, 4, 8 or 16.", Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         int n = 0;
         if (!parse_int(v, n) || n < 1) return false;
         int p = 1;
         while (p * 2 <= std::min(n, 16)) p *= 2;
         c.anisotropy = p;
         return true;
     },
     [](const HostConfig& c) { return std::to_string(c.anisotropy); }},
    {{"hd_font", "off",
      "HD font: the game's own font redrawn at the internal resolution, so text stays sharp at 2x and above "
      "(same letters, colours and outline): off, on (a texture pack that has its own font wins) or over_pack "
      "(the HD font wins over a texture pack's font).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         bool on = false;
         if (parse_bool(v, on)) c.hdFont = on ? 1 : 0;
         else if (!parse_choice(v, {"off", "on", "over_pack"}, c.hdFont)) return false;
         return true;
     },
     [](const HostConfig& c) { return std::string(c.hdFont == 2 ? "over_pack" : c.hdFont ? "on" : "off"); }},
    {{"texture_pack", "0",
      "HD texture pack: images in Dolphin's custom texture format (tex1_*.png) in texture_folder/GXRP08 (or "
      "GXRE08, GXR) and its subfolders replace the game's textures.",
      Apply::Live, true},
     BOOL_KEY(texturePack)},
    {{"texture_folder", "", "Folder of the texture packs (empty: the folder textures next to MMXCM_PC.exe).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         c.textureFolder = v;
         return true;
     },
     [](const HostConfig& c) { return c.textureFolder; }},
    {{"texture_pack_async", "1",
      "Texture pack images are read in the background (1): the original texture is shown until its image is there. "
      "0: the game waits for each file the first time its texture is drawn (short freezes with large packs).",
      Apply::Live, true},
     BOOL_KEY(texturePackAsync)},
    {{"texture_dump", "0",
      "Texture dumping: every texture the game shows is written once as a PNG with Dolphin's name into "
      "textures_dump/GXRP08 next to MMXCM_PC.exe (to make texture packs).",
      Apply::Live, true},
     BOOL_KEY(textureDump)},
    {{"shader_cache", "1",
      "Compiled shaders are kept in shader_cache.bin next to MMXCM_PC.exe, so they are not compiled again in the "
      "next session (the file can be deleted at any time): 1 on, 0 off.",
      Apply::Restart, true},
     BOOL_KEY(shaderCache)},
    {{"shader_warmup", "1",
      "Shaders are prepared ahead: those the game uses are compiled in the background from the start on, so that no "
      "picture has to wait for one later: 1 on, 0 off (each is compiled when it is drawn with for the first time).",
      Apply::Live, true},
     BOOL_KEY(shaderWarmup)},
    {{"msaa", "1",
      "Multisample anti-aliasing (smooth polygon edges): 1 (off), 2, 4 or 8; limited by the graphics card and "
      "the internal resolution.",
      Apply::OnApply, true},
     [](HostConfig& c, const std::string& v) {
         int n = 0;
         if (!parse_int(v, n) || n < 0) return false;
         int p = 1;
         while (p * 2 <= std::min(n, 8)) p *= 2;
         c.msaa = p;
         return true;
     },
     [](const HostConfig& c) { return std::to_string(c.msaa); }},
    {{"deflicker", "0", "The console's vertical filter on the picture (softer, like on a TV).", Apply::Live, false},
     BOOL_KEY(deflicker)},
    // ---- accessibility (accessibility.h; the defaults are the original presentation)
    {{"color_filter", "off",
      "Colour vision filter of the picture in the window (not in screenshots): off, protanopia, deuteranopia or "
      "tritanopia (colours that look alike to you are shifted apart).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"off", "protanopia", "deuteranopia", "tritanopia"}, c.colorFilter);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "protanopia", "deuteranopia", "tritanopia"};
         return std::string(names[std::clamp(c.colorFilter, 0, 3)]);
     }},
    {{"color_filter_strength", "100", "Strength of the colour vision filter in percent (10 to 100).", Apply::Live,
      true},
     RANGE_KEY(colorFilterStrength, 10, 100)},
    {{"menu_scale", "100",
      "Size of the settings menu and the other on-screen boxes with their text, in percent (100 to 200 in steps of "
      "25) on top of the display's own scale.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         int n = 0;
         if (!parse_int(v, n)) return false;
         // (the menu's steps: another value is rounded to the nearest one, so the menu shows what is used)
         c.menuScale = 100 + (std::clamp(n, 100, 200) - 100 + 12) / 25 * 25;
         return true;
     },
     [](const HostConfig& c) { return std::to_string(c.menuScale); }},
    {{"reduce_flashing", "0",
      "Reduced flashing: the game's full-screen white and coloured flashes may brighten the picture only slowly, "
      "so sudden flashes stay dim (slow fades to white reach full strength; fades to black stay).",
      Apply::Live, true},
     BOOL_KEY(reduceFlashing)},
    {{"action_trigger_time", "off",
      "More time for the timed presses of Action Triggers and Final Strikes: off (original), 1.5 or 2 (times). The "
      "clock slows down while the game waits for your next press (Marino's reels turn slower), so the best result "
      "stays the original one. The boss rush keeps no best times with it on; everything else counts as before.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         std::string s = lower(v);
         if (!s.empty() && s.back() == 'x') s.pop_back();
         if (s == "off" || s == "0" || s == "1" || s == "100" || s == "100%") c.actionTriggerTime = 100;
         else if (s == "1.5" || s == "150" || s == "150%") c.actionTriggerTime = 150;
         else if (s == "2" || s == "200" || s == "200%") c.actionTriggerTime = 200;
         else return false;
         return true;
     },
     [](const HostConfig& c) {
         return std::string(c.actionTriggerTime >= 200 ? "2" : c.actionTriggerTime >= 150 ? "1.5" : "off");
     }},
    {{"vsync", "0", "VSync: 0 off, 1 on, 2 adaptive (the game keeps its own 59.94 Hz timing).", Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"off", "on", "adaptive"}, c.vsync); },
     [](const HostConfig& c) { return std::to_string(c.vsync); }},
    {{"frame_interpolation", "0",
      "Frame interpolation: in-between pictures on displays faster than 60 Hz (smoother motion, about one "
      "frame of added latency; the game still runs at 59.94 Hz).",
      Apply::Live, true},
     BOOL_KEY(frameInterpolation)},
    {{"frame_interpolation_rate", "auto",
      "Most pictures a second with frame_interpolation=1: auto (the display's refresh rate), 120, 144 or 240.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         if (lower(v) == "auto") {
             c.interpRate = 0;
             return true;
         }
         int n = 0;
         if (!parse_int(v, n) || n < 0) return false;
         c.interpRate = n == 0 ? 0 : std::clamp(n, 61, 360);
         return true;
     },
     [](const HostConfig& c) { return c.interpRate > 0 ? std::to_string(c.interpRate) : std::string("auto"); }},
    {{"frame_interpolation_timed_inputs", "off",
      "Frame interpolation during the timed presses of Action Triggers and Final Strikes: off (the game's newest "
      "frame is shown at once there, without the added latency; in-between pictures resume after the presses) or "
      "on.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         int on = 0;
         if (!parse_choice(v, {"off", "on"}, on)) return false;
         c.interpTimedInputs = on == 1;
         return true;
     },
     [](const HostConfig& c) { return std::string(c.interpTimedInputs ? "on" : "off"); }},
    {{"show_fps", "0", "Show the frame rate in the top left corner.", Apply::Live, true}, BOOL_KEY(showFps)},
    {{"notifications", "1", "Short on-screen messages (screenshot saved, controller connected...).", Apply::Live, true},
     BOOL_KEY(notifications)},
    {{"menu_hint", "1", "Show the settings menu hint at start (turns off once the menu was opened).", Apply::Live, true},
     BOOL_KEY(menuHint)},
    // ---- audio
    {{"volume", "100", "Master volume in percent (0 to 100).", Apply::Live, true}, RANGE_KEY(volume, 0, 100)},
    {{"mute_in_background", "0", "No sound while the game window is in the background.", Apply::Live, true},
     BOOL_KEY(muteInBackground)},
    {{"mute_fast_forward", "0", "No sound while fast-forwarding.", Apply::Live, true}, BOOL_KEY(muteFastForward)},
    {{"music_volume", "100", "Music volume in percent (0 to 100, on top of the master volume).", Apply::Live, true},
     RANGE_KEY(musicVolume, 0, 100)},
    {{"sfx_volume", "100", "Sound effects volume in percent (0 to 100).", Apply::Live, true},
     RANGE_KEY(sfxVolume, 0, 100)},
    {{"voice_volume", "100", "Voices volume in percent (0 to 100): the spoken lines of battles and cut scenes.",
      Apply::Live, true},
     RANGE_KEY(voiceVolume, 0, 100)},
    {{"movie_volume", "100", "Movie volume in percent (0 to 100): the sound of the opening and ending movies.",
      Apply::Live, true},
     RANGE_KEY(movieVolume, 0, 100)},
    {{"music_pack", "1",
      "Replacement music: a song whose file is in music_folder (named by its song id, for example 013.ogg, or by "
      "its stream name; see the manual) plays instead of the game's own.",
      Apply::Live, true},
     BOOL_KEY(musicPack)},
    {{"music_folder", "", "Folder of the replacement music (empty: the folder music next to MMXCM_PC.exe).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         c.musicFolder = v;
         return true;
     },
     [](const HostConfig& c) { return c.musicFolder; }},
    {{"sound_pack", "1",
      "Replacement sounds: a sound effect whose file is in sound_folder (named by the sound's number, for example "
      "180.wav; the settings menu's Audio tab shows the numbers of the last sounds) plays instead of the game's own.",
      Apply::Live, true},
     BOOL_KEY(soundPack)},
    {{"sound_folder", "", "Folder of the replacement sounds (empty: the folder sounds next to MMXCM_PC.exe).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         c.soundFolder = v;
         return true;
     },
     [](const HostConfig& c) { return c.soundFolder; }},
    {{"music_shuffle", "0",
      "Shuffle music: areas, battles and the save and dispatch menus play another song of the game. Cut scenes, "
      "the title screen, results and the Sky Room's music list keep theirs.",
      Apply::Live, true},
     BOOL_KEY(musicShuffle)},
    {{"music_shuffle_seed", "0",
      "The number the songs of music_shuffle are drawn with (1 to 999999): the same number gives the same songs. 0: "
      "one is drawn when music_shuffle is switched on.",
      Apply::Live, true},
     RANGE_KEY(musicShuffleSeed, 0, 999999)},
    // ---- controls: the defaults are the original fixed mapping
    KEYS(kStickUp, "Up,W", "Keyboard, control stick up (up to 3 keys, comma-separated; US layout key names)."),
    KEYS(kStickDown, "Down,S", "Keyboard, control stick down."),
    KEYS(kStickLeft, "Left,A", "Keyboard, control stick left."),
    KEYS(kStickRight, "Right,D", "Keyboard, control stick right."),
    KEYS(kWalk, "", "Keyboard, hold to walk: the control stick at half tilt."),
    KEYS(kA, "Return,Space,K", "Keyboard, A button."),
    KEYS(kB, "Backspace,L", "Keyboard, B button."),
    KEYS(kX, "J", "Keyboard, X button."),
    KEYS(kY, "I", "Keyboard, Y button."),
    KEYS(kStart, "Escape", "Keyboard, Start."),
    KEYS(kZ, "Z", "Keyboard, Z button."),
    KEYS(kL, "Q", "Keyboard, L trigger."),
    KEYS(kR, "E", "Keyboard, R trigger."),
    KEYS(kDpadUp, "Keypad 8", "Keyboard, D-pad up."),
    KEYS(kDpadDown, "Keypad 2", "Keyboard, D-pad down."),
    KEYS(kDpadLeft, "Keypad 4", "Keyboard, D-pad left."),
    KEYS(kDpadRight, "Keypad 6", "Keyboard, D-pad right."),
    KEYS(kCStickUp, "T", "Keyboard, C stick up."),
    KEYS(kCStickDown, "G", "Keyboard, C stick down."),
    KEYS(kCStickLeft, "F", "Keyboard, C stick left."),
    KEYS(kCStickRight, "H", "Keyboard, C stick right."),
    STICK(kProfileStandard, false, "left", "Controller: what moves the control stick: left, right (stick) or dpad."),
    STICK(kProfileStandard, true, "right", "Controller: what moves the C stick: right, left (stick), dpad or none."),
    {{"pad_deadzone", "0", "Controller: stick deadzone in percent (0 to 50; the game has a small one of its own).",
      Apply::Live, true},
     RANGE_KEY(controls.deadzone, 0, 50)},
    PAD(kA, "a", "Controller, A button (up to 2 inputs, comma-separated: a b x y = south east west north)."),
    PAD(kB, "b", "Controller, B button."),
    PAD(kX, "x", "Controller, X button."),
    PAD(kY, "y", "Controller, Y button."),
    PAD(kStart, "start", "Controller, Start."),
    PAD(kZ, "rightshoulder", "Controller, Z button."),
    PAD(kL, "lefttrigger", "Controller, L trigger (a trigger stays analog)."),
    PAD(kR, "righttrigger", "Controller, R trigger."),
    PAD(kDpadUp, "dpup", "Controller, D-pad up."),
    PAD(kDpadDown, "dpdown", "Controller, D-pad down."),
    PAD(kDpadLeft, "dpleft", "Controller, D-pad left."),
    PAD(kDpadRight, "dpright", "Controller, D-pad right."),
    {{"nintendo_buttons", "position",
      "Switch Pro, Switch 2 Pro and Wii U Pro controllers: position (GameCube A = the bottom button, as on Xbox) or "
      "label (GameCube A = the button labelled A, on the right).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         int n = 0;
         if (!parse_choice(v, {"position", "label"}, n)) return false;
         c.controls.nintendoByLabel = n == 1;
         return true;
     },
     [](const HostConfig& c) { return std::string(c.controls.nintendoByLabel ? "label" : "position"); }},
    // GameCube controllers (adapter, Mayflash, Switch 2 GameCube controller): 1:1 by label. SDL
    // names the face buttons by position: B is the west one (x), X the east one (b); misc3 and misc4
    // are the clicks at the end of the L and R triggers (the digital L and R).
    STICK(kProfileGameCube, false, "left", "GameCube controllers: what moves the control stick (left, right, dpad)."),
    STICK(kProfileGameCube, true, "right", "GameCube controllers: what moves the C stick (right = the C stick)."),
    GCPAD(kA, "a", "GameCube controllers, A button (a b x y = south east west north: B is x, X is b)."),
    GCPAD(kB, "x", "GameCube controllers, B button."),
    GCPAD(kX, "b", "GameCube controllers, X button."),
    GCPAD(kY, "y", "GameCube controllers, Y button."),
    GCPAD(kStart, "start", "GameCube controllers, Start."),
    GCPAD(kZ, "rightshoulder", "GameCube controllers, Z button."),
    GCPAD(kL, "lefttrigger,misc3", "GameCube controllers, L: the analog trigger and its click (the digital L)."),
    GCPAD(kR, "righttrigger,misc4", "GameCube controllers, R."),
    GCPAD(kDpadUp, "dpup", "GameCube controllers, D-pad up."),
    GCPAD(kDpadDown, "dpdown", "GameCube controllers, D-pad down."),
    GCPAD(kDpadLeft, "dpleft", "GameCube controllers, D-pad left."),
    GCPAD(kDpadRight, "dpright", "GameCube controllers, D-pad right."),
    {{"button_prompts", "automatic",
      "Button images in the game: automatic (the controller or keyboard used last), gamecube (the original), xbox, "
      "playstation, nintendo or keyboard.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"automatic", "gamecube", "xbox", "playstation", "nintendo", "keyboard"},
                             c.controls.prompts);
     },
     [](const HostConfig& c) {
         return std::string(kPromptNames[std::clamp(c.controls.prompts, 0, static_cast<int>(input::kPromptsCount) - 1)]);
     }},
    {{"rumble", "1", "Controller rumble.", Apply::Live, true}, BOOL_KEY(controls.rumble)},
    {{"rumble_strength", "50", "Rumble strength in percent (50 is the original strength).", Apply::Live, true},
     RANGE_KEY(controls.rumbleStrength, 0, 100)},
    {{"pad_lightbar", "1",
      "DualSense / DualShock 4 light bar: the colour of the character in action, gold in Hyper Mode, flashing red "
      "at low life energy.",
      Apply::Live, true},
     BOOL_KEY(controls.lightbar)},
    {{"pad_adaptive_triggers", "1",
      "DualSense adaptive triggers: resistance and clicks where L, R and Z do something, short pulses at a few "
      "moments.",
      Apply::Live, true},
     BOOL_KEY(controls.adaptiveTriggers)},
    {{"pad_trigger_rumble", "1",
      "Xbox One / Series trigger rumble: the triggers' own motors pulse at the same moments (rumble_strength; off "
      "while rumble is off).",
      Apply::Live, true},
     BOOL_KEY(controls.triggerRumble)},
    {{"pad_device", "", "Player 1's controller (an SDL GUID; empty: the one used last).", Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         if (!input::parse_guid(v)) return false;
         c.controls.device = v;
         return true;
     },
     [](const HostConfig& c) { return c.controls.device; }},
    HOTKEY(kHotkeyFastForward, "Tab", "Hotkey: fast-forward, held or switched (ff_mode; up to 2 keys)."),
    HOTKEY(kHotkeyScreenshot, "F12", "Hotkey: screenshot."),
    HOTKEY(kHotkeyFullscreen, "F11", "Hotkey: fullscreen on or off (Alt+Enter always works as well)."),
    HOTKEY(kHotkeyPause, "Pause", "Hotkey: pause and continue the game."),
    HOTKEY(kHotkeyQuickSave, "F5", "Hotkey: quick save (while walking in the field)."),
    HOTKEY(kHotkeyQuickLoad, "F9", "Hotkey: quick load (on the title screen, or in the field after a confirmation)."),
    HOTKEY(kHotkeyPhoto, "F10", "Hotkey: photo mode on and off (the game pauses; a free camera, the HUD hidden)."),
    PADHOTKEY(kProfileStandard, kHotkeyFastForward,
              "Controller, hotkey: fast-forward (one input, e.g. leftstick or rightstick, the stick clicks; empty: "
              "none; an input that a pad_ line above has too does both)."),
    PADHOTKEY(kProfileStandard, kHotkeyScreenshot, "Controller, hotkey: screenshot."),
    PADHOTKEY(kProfileStandard, kHotkeyPause, "Controller, hotkey: pause and continue the game."),
    PADHOTKEY(kProfileStandard, kHotkeyQuickSave, "Controller, hotkey: quick save."),
    PADHOTKEY(kProfileStandard, kHotkeyQuickLoad, "Controller, hotkey: quick load (asks first in the field)."),
    PADHOTKEY(kProfileStandard, kHotkeyPhoto,
              "Controller, hotkey: photo mode (both stick clicks together open it too while neither is bound)."),
    PADHOTKEY(kProfileGameCube, kHotkeyFastForward,
              "GameCube controllers, hotkey: fast-forward (no stick clicks there; e.g. dpup, with pad_gc_dpad_up "
              "empty)."),
    PADHOTKEY(kProfileGameCube, kHotkeyScreenshot, "GameCube controllers, hotkey: screenshot."),
    PADHOTKEY(kProfileGameCube, kHotkeyPause, "GameCube controllers, hotkey: pause and continue the game."),
    PADHOTKEY(kProfileGameCube, kHotkeyQuickSave, "GameCube controllers, hotkey: quick save."),
    PADHOTKEY(kProfileGameCube, kHotkeyQuickLoad, "GameCube controllers, hotkey: quick load."),
    PADHOTKEY(kProfileGameCube, kHotkeyPhoto, "GameCube controllers, hotkey: photo mode."),
    {{"photo_move_speed", "100", "Photo mode: how fast the camera moves, percent (25 to 400).", Apply::Live, true},
     RANGE_KEY(photoMoveSpeed, 25, 400)},
    {{"photo_look_speed", "100", "Photo mode: how fast the camera turns, percent (25 to 400).", Apply::Live, true},
     RANGE_KEY(photoLookSpeed, 25, 400)},
    // ---- encounters and difficulty (these change the game; the defaults are the original one)
    {{"encounter_rate", "100",
      "Random field encounters in percent of the original rate: 0 (none at all), 25, 50, 75, 100 (original), 125, "
      "150, 175 or 200 (any whole number from 0 to 200). Story, event and boss battles are not changed. Below 100 "
      "a challenge run earns no badges (one with the rule No random battles has none anyway and earns them).",
      Apply::Live, true},
     RANGE_KEY(encounterRate, 0, 200)},
    {{"difficulty", "normal",
      "Difficulty: easy (enemy life energy 75 %, enemy damage 50 %, EXP and zenny 150 %), normal (original), hard "
      "(enemy life energy and damage 150 %, EXP and zenny as in the original) or custom (enemy_hp, enemy_damage, "
      "exp and zenny below). Boss rush best times are only kept with original enemy life energy and damage; below "
      "100 the boss feats and the boss rush unlock no achievements.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"easy", "normal", "hard", "custom"}, c.difficulty);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"easy", "normal", "hard", "custom"};
         return std::string(names[std::clamp(c.difficulty, 0, 3)]);
     }},
    {{"enemy_hp", "100",
      "difficulty=custom: the enemies' life energy in percent (25 to 400), from the next battle on.", Apply::Live,
      true},
     RANGE_KEY(customEnemyHp, 25, 400)},
    {{"enemy_damage", "100", "difficulty=custom: the damage enemies deal to the party in percent (25 to 400).",
      Apply::Live, true},
     RANGE_KEY(customEnemyDamage, 25, 400)},
    {{"exp", "100", "difficulty=custom: the EXP of a won battle in percent (0 to 500).", Apply::Live, true},
     RANGE_KEY(customExp, 0, 500)},
    {{"zenny", "100", "difficulty=custom: the zenny of a won battle in percent (0 to 500).", Apply::Live, true},
     RANGE_KEY(customZenny, 0, 500)},
    // ---- the randomizer (randomizer.h: the next new game; a randomized game keeps its tables in its saves)
    {{"randomizer", "0",
      "Randomizer: 1 randomizes the next new game (treasure boxes, shops, prices, enemy drops and random "
      "encounter groups, on request the weapons' values, as the randomizer_* keys below say); a randomized game "
      "stays randomized in its saves. 0: the original game.",
      Apply::Live, true},
     BOOL_KEY(randomizer)},
    {{"run_code", "",
      "The code of a run for the next new game (MMXCMRUN1-..., from the Extras pages or the Extras tab of another "
      "player's game: randomizer, challenge rules, fighter, New Game+ enemies, difficulty, encounter rate). New Game or "
      "New Game+ then opens the Challenges window with what it holds, and only Start there takes it; Start sets the "
      "difficulty, the encounter rate and the New Game+ enemies for your other saves too. A randomizer code "
      "(MMXCMR1-...) goes as well. Stays until you remove it. Empty: none.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         if (v.size() > 80) return false;
         c.runCode = v;
         return true;
     },
     [](const HostConfig& c) { return c.runCode; }},
    {{"randomizer_seed", "",
      "Randomizer: the seed, a number or any text (at most 60 characters, as the Extras tab's field takes "
      "them); empty: a new seed for every new game. The spoiler log is save/randomizer/<flags>.txt.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         if (v.size() > 60) return false;
         c.randomizerSeed = v;
         return true;
     },
     [](const HostConfig& c) { return c.randomizerSeed; }},
    {{"randomizer_chests", "chapter",
      "Randomizer: treasure box contents: off, chapter (shuffled among the boxes of the same or a neighbouring "
      "chapter) or anywhere. Key items and the GBA radar's hidden treasures stay.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"off", "chapter", "anywhere"}, c.randomizerChests);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "chapter", "anywhere"};
         return std::string(names[std::clamp(c.randomizerChests, 0, 2)]);
     }},
    {{"randomizer_chest_colors", "0",
      "Randomizer: 1 and 2 let the colour of a treasure box tell what is inside: blue items, Figure Tokens, zenny "
      "and Force Metal Energy, green weapons, sub weapons and Force Metals, yellow Tank Energy, pink Tank Parts and "
      "key items. 1 shuffles the boxes of each colour by themselves; 2 shuffles all together and gives each box the "
      "colour of what it holds now. 0: the colours stay at their places and tell nothing. With chapter and anywhere. "
      "Part of no preset.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         if (bool b = false; parse_bool(v, b)) {  // (up to 0.6.0 it was a yes or no)
             c.randomizerChestColors = b ? 1 : 0;
             return true;
         }
         return parse_choice(v, {"0", "1", "2"}, c.randomizerChestColors);
     },
     [](const HostConfig& c) { return std::to_string(std::clamp(c.randomizerChestColors, 0, 2)); }},
    {{"randomizer_shops", "1",
      "Randomizer: what the shops sell, drawn anew from what each kind of shop sells within one chapter of where "
      "it was sold; everything that was for sale is still sold somewhere (every item shop keeps Cure One or Cure "
      "All).",
      Apply::Live, true},
     BOOL_KEY(randomizerShops)},
    {{"randomizer_prices", "10", "Randomizer: every price within +- this many percent: 0, 10, 25 or 50.", Apply::Live,
      true},
     [](HostConfig& c, const std::string& v) {
         int n = 0;
         if (!parse_int(v, n) || (n != 0 && n != 10 && n != 25 && n != 50)) return false;
         c.randomizerPrices = n;
         return true;
     },
     [](const HostConfig& c) { return std::to_string(c.randomizerPrices); }},
    {{"randomizer_drops", "1", "Randomizer: the enemies' drops shuffled among them (bosses keep theirs).",
      Apply::Live, true},
     BOOL_KEY(randomizerDrops)},
    {{"randomizer_encounters", "chapter",
      "Randomizer: the enemy groups of random encounters. Whole groups change places; the enemies of a group stay "
      "together. off, chapter (groups of the same chapter, to a place whose group had its strongest enemy within 3 "
      "levels and about as much life energy), wide (a neighbouring chapter's too, 6 levels: some fights are far "
      "harder, already in chapter 1) or level (groups of every chapter, only where the group that was there was "
      "about as strong in level, life energy, power, armor, shield and EXP). Boss and event battles never change; a "
      "few scripted fights that roll their enemies from the area's random encounters get the shuffled groups too.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"off", "chapter", "wide", "level"}, c.randomizerEncounters);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "chapter", "wide", "level"};
         return std::string(names[std::clamp(c.randomizerEncounters, 0, 3)]);
     }},
    {{"randomizer_weapon_stats", "off",
      "Randomizer: power, armor, shield and speed of the characters' main weapons: off, shuffle (a character's "
      "weapons swap their values; the power stays between half and twice the weapon's own), 25 or 50 (every value "
      "within +- this many percent). The starting weapons keep their values (shuffle) or stay within 10 percent. "
      "Part of no preset.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"off", "shuffle", "25", "50"}, c.randomizerWeapons);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "shuffle", "25", "50"};
         return std::string(names[std::clamp(c.randomizerWeapons, 0, 3)]);
     }},
    {{"randomizer_sub_weapons", "off",
      "Randomizer: the numbers of the 43 sub weapons (Weapon Energy cost, power, hit ratio, amounts): off, 25 or 50 "
      "(every number within +- this many percent; a cost stays between 1 and 100). The sub weapons the characters "
      "start with stay within 10 percent. Kind, element, target, hits, status effects and price stay. Part of no "
      "preset.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"off", "25", "50"}, c.randomizerSubWeapons);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "25", "50"};
         return std::string(names[std::clamp(c.randomizerSubWeapons, 0, 2)]);
     }},
    {{"randomizer_force_metals", "off",
      "Randomizer: the Erosion and the amounts of the Force Metals: off, 25 or 50 (every number within +- this many "
      "percent). A Force Metal named by its amount (Power +5) is named by the new one. The Force Metals the "
      "characters start with stay within 10 percent and never erode more. What a Force Metal does, levels, recipes "
      "and prices stay. Part of no preset.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"off", "25", "50"}, c.randomizerForceMetals);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "25", "50"};
         return std::string(names[std::clamp(c.randomizerForceMetals, 0, 2)]);
     }},
    {{"randomizer_start_equipment", "off",
      "Randomizer: the main weapon, sub weapons and Force Metals X starts with and the others bring when they join: "
      "off, similar (one of the character's cheapest weapons in the shops, sub weapons of about the same price, Force "
      "Metals of about the same Erosion, as many as originally) or any (anything the character can equip). Never a "
      "Force Metal Hazard. The original starting weapon, and the Force Metals found nowhere else, are put into the "
      "stock. Equipment carried into a New Game+ stays. Part of no preset.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"off", "similar", "any"}, c.randomizerStartEquipment);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "similar", "any"};
         return std::string(names[std::clamp(c.randomizerStartEquipment, 0, 2)]);
     }},
    {{"randomizer_weaknesses", "off",
      "Randomizer: what the enemies take from fire, water and thunder (weak, resists, absorbs): off, elements (every "
      "enemy keeps its three values, but on other elements) or similar (enemies of similar level swap their values as "
      "well, bosses with bosses). The seven enemies that react to a certain element stay as they are. Attacks without "
      "an element, status effects and the enemies' own attacks stay. Part of no preset.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"off", "elements", "similar"}, c.randomizerWeaknesses);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "elements", "similar"};
         return std::string(names[std::clamp(c.randomizerWeaknesses, 0, 2)]);
     }},
    {{"randomizer_bosses", "off",
      "Randomizer, experimental: off, shuffled (15 of the 18 story boss fights change places) or similar (the same, but "
      "only bosses whose fight at that place was measured to be about as hard as the original one, or easier; some "
      "have less life energy there, Epsilon and Redips stay at their places). Either way a boss takes over the level, "
      "life energy and strength of the one he replaces and gives that one's EXP and zenny (at the two places where the "
      "original fight gives none, he does). The scenes before and after a fight still show the original boss. Botos' "
      "second fight, the last two fights, the rematches, the secret boss and the boss rush stay as they are. Part of no "
      "preset.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"off", "shuffled", "similar"}, c.randomizerBosses); },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "shuffled", "similar"};
         return std::string(names[std::clamp(c.randomizerBosses, 0, 2)]);
     }},
    // ---- gameplay and comfort (presentation only: the game itself is not changed)
    {{"ff_mode", "hold", "Fast-forward key: hold (fast while held) or toggle (press to switch on and off).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"hold", "toggle"}, c.ffMode); },
     [](const HostConfig& c) { return std::string(c.ffMode == 1 ? "toggle" : "hold"); }},
    {{"ff_speed", "0", "Fast-forward speed: 0 (as fast as possible, sound skips), 2, 3 or 4 (times; sound plays faster).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         int n = 0;
         if (lower(v) == "unlimited") n = 0;
         else if (!parse_int(v, n) || (n != 0 && (n < 2 || n > 4))) return false;
         c.ffSpeed = n;
         return true;
     },
     [](const HostConfig& c) { return std::to_string(c.ffSpeed); }},
    {{"battle_speed", "1",
      "Game speed while a battle is on screen (encounter to results): 1 (original), 1.5, 2 or 3 (times; the sound "
      "plays faster). The timed presses of Action Triggers and Final Strikes stay at 1; 2 and 3 need a fast CPU (a "
      "slower PC runs the battle as fast as it can). Works together with fast-forward.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         static const char* const names[] = {"1", "1.5", "2", "3"};
         static const int percents[] = {100, 150, 200, 300};
         std::string s = lower(v);
         if (!s.empty() && s.back() == 'x') s.pop_back();
         for (int i = 0; i < 4; ++i)
             if (s == names[i] || s == std::to_string(percents[i]) + "%") {
                 c.battleSpeed = percents[i];
                 return true;
             }
         return false;
     },
     [](const HostConfig& c) {
         return std::string(c.battleSpeed >= 300 ? "3" : c.battleSpeed >= 200 ? "2" : c.battleSpeed >= 150 ? "1.5" : "1");
     }},
    {{"text_speed", "normal",
      "Message windows: normal (as the game's own Message Speed option), fast (3 letters a frame) or instant (the "
      "whole page at once). A still turns the page; pages that turn by themselves keep their timing.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"normal", "fast", "instant"}, c.textSpeed); },
     [](const HostConfig& c) {
         static const char* const names[] = {"normal", "fast", "instant"};
         return std::string(names[std::clamp(c.textSpeed, 0, 2)]);
     }},
    {{"walk_speed", "1",
      "Mega Man X's walking speed in the field: 1 (original), 1.5 or 2 (times; the dash and scripted walks stay). "
      "Where a countdown, an alarm or guards run it stays 1. A convenience, no cheat.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         std::string s = lower(v);
         if (!s.empty() && s.back() == 'x') s.pop_back();
         if (s == "1" || s == "100" || s == "100%") c.walkSpeed = 100;
         else if (s == "1.5" || s == "150" || s == "150%") c.walkSpeed = 150;
         else if (s == "2" || s == "200" || s == "200%") c.walkSpeed = 200;
         else return false;
         return true;
     },
     [](const HostConfig& c) { return std::string(c.walkSpeed >= 200 ? "2" : c.walkSpeed >= 150 ? "1.5" : "1"); },
     "cheat_walk_speed"},  // (0.1.0, when it was a cheat)
    {{"battle_fighters", "3",
      "How many of the party fight: 3 (original), 2 or 1, from the next battle on: the first ones of the field "
      "menu's formation. The others stay in the party but sit the battle out (no EXP, no Rotation; no Final Strike "
      "below 3, and seven Force Metal recipes that need one ask for something else). Three story battles keep their "
      "own lineup, and the boss rush always fights with 3. No effect on badges and achievements (a challenge run with "
      "the rule Solo battles fights with 1 whatever is set here). Also on the field menu's Extras page More options.",
      Apply::Live, true},
     RANGE_KEY(battleFighters, 1, 3)},
    {{"spider_stays", "off",
      "Spider after chapter 6: off (original: he leaves the party) or on (from chapter 7 on he is back in the "
      "party with his level and equipment, also in a game that is past chapter 6 already). Also on the field "
      "menu's Extras page More options: switched off again there he leaves, and his equipment goes back into the "
      "stock. A loaded save that has him keeps him. No effect on badges and achievements.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_bool(v, c.spiderStays); },
     [](const HostConfig& c) { return std::string(c.spiderStays ? "on" : "off"); }},
    {{"battle_info", "off",
      "Enemy info in battles, a small row under each enemy in the game's font: off, hp (a life energy bar and "
      "value) or full (also the elements that hurt it more or less, for enemy types defeated before; others "
      "show ???). Hidden while a battle menu, an Action Trigger, a Final Strike or the results are on screen. "
      "Also on the field menu's Extras page More options.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"off", "hp", "full"}, c.battleInfo); },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "hp", "full"};
         return std::string(names[std::clamp(c.battleInfo, 0, 2)]);
     }},
    {{"battle_info_enemies", "target",
      "Which enemies the enemy info shows: target (only the one the party aims at: while a command is chosen and "
      "while it plays) or all (every enemy). Also on the field menu's Extras page More options.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"target", "all"}, c.battleInfoAll); },
     [](const HostConfig& c) { return std::string(c.battleInfoAll ? "all" : "target"); }},
    {{"auto_battle", "attack",
      "Auto battle: off, attack (every fighter attacks with its main weapon, the enemy the game's cursor "
      "picks) or repeat (every fighter repeats the last command the player gave it in the battle: its sub "
      "weapons whenever it has the Weapon Energy, the same enemy while it lives; items, menus and Action "
      "Triggers become a plain attack). The C stick turns it on and off in battle (a badge by the command "
      "window; the title screen and loading a save turn it off); it pauses itself "
      "while a fighter's life energy is below 30 %. Also on the field menu's Extras page Auto battle.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"off", "attack", "repeat"}, c.autoBattle); },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "attack", "repeat"};
         return std::string(names[std::clamp(c.autoBattle, 0, 2)]);
     }},
    {{"auto_battle_bosses", "pause",
      "Auto battle in boss battles: pause (the player fights them) or continue. Also on the field menu's "
      "Extras page Auto battle.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         int i = 0;
         if (!parse_choice(v, {"pause", "continue"}, i)) return false;
         c.autoBattleBosses = i == 1;
         return true;
     },
     [](const HostConfig& c) { return std::string(c.autoBattleBosses ? "continue" : "pause"); }},
    {{"pause_menu_extras", "on",
      "The field menu (Y) gets an Extras entry at the end of its list with the port's own pages, in the game's "
      "look and language: on or off (the original menu). Applies the next time the menu opens.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_bool(v, c.pauseMenuExtras); },
     [](const HostConfig& c) { return std::string(c.pauseMenuExtras ? "on" : "off"); }},
    {{"load_recap", "on",
      "After a save was loaded (memory card or quick load), a small window in the game's font shows the "
      "chapter, the place and the next objective for a few seconds (A or B closes it): on or off. Also on "
      "the field menu's Extras page Hints and markers.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_bool(v, c.loadRecap); },
     [](const HostConfig& c) { return std::string(c.loadRecap ? "on" : "off"); }},
    {{"challenge_select", "on",
      "After the title's New Game (also New Game+) a window in the game's look lets you choose challenge "
      "rules for the new playthrough (no items in battle, no Sub Tanks, no Hyper Mode, no running, no shop "
      "purchases, no Force Metals, solo battles, no random battles, Ironman, no EXP; all off by default): on or off "
      "(New Game starts at once, as in the original). Until the first boss the field menu's Extras page Challenges switches "
      "rules on as well. They stay with that playthrough's saves; clearing the game earns "
      "a badge per rule kept on, and one for the fighter of solo battles (no cheats, Normal or harder). Also on the field menu's Extras page Hints and "
      "markers.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_bool(v, c.challengeSelect); },
     [](const HostConfig& c) { return std::string(c.challengeSelect ? "on" : "off"); }},
    {{"ngplus_level_limit", "99",
      "New Game+: the highest level the characters can reach: 99 (the original's) or 150. A running New Game+ "
      "game has the higher one, after its ending only if a character is above level 99; a first game ends at 99 "
      "as ever. A level above 99 needs 65,535 EXP, like every one from level 50 on, and gives about as much as "
      "one in the middle of the game. With 150 the enemies of ngplus_enemies grow up to level 150 too, give more "
      "EXP and are weaker against fewer than three fighters; without them a level takes about 200 battles. EXP "
      "a character at level 99 has gathered beyond it counts: the levels come with the next battle won or when "
      "the character joins. Characters above the limit keep their level. Versions up to 0.3.0 and the original "
      "game are not made for saves with levels above 99. Also on the field menu's Extras page More options "
      "during a New Game+.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         int choice = 0;
         if (!parse_choice(v, {"99", "150"}, choice)) return false;
         c.ngplusLevelLimit = choice ? 150 : 99;
         return true;
     },
     [](const HostConfig& c) { return std::string(c.ngplusLevelLimit > 99 ? "150" : "99"); }},
    {{"ngplus_carry", "everything",
      "New Game+: what comes along from the cleared game: everything, levels (levels, EXP and stats with the "
      "Action Trigger levels and the Hyper gauge; everybody starts with the equipment of a new game) or custom (the "
      "groups of ngplus_custom). The window that opens before a New Game+ starts (challenge_select) asks for it "
      "and keeps the last choice here. The count of cleared games always comes along.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"everything", "levels", "custom"}, c.ngplusCarry); },
     [](const HostConfig& c) {
         static const char* const names[] = {"everything", "levels", "custom"};
         return std::string(names[std::clamp(c.ngplusCarry, 0, 2)]);
     }},
    {{"ngplus_custom", "levels,equipment,items,money,library,mechaniloids",
      "ngplus_carry=custom: the groups that come along, separated by commas (none: nothing): levels, equipment "
      "(weapons, sub weapons, Force Metals and the Force Metal slots), items (with the sub tanks), money (zenny, "
      "Force Metal Energy, vending machine tokens), library (the Data library's records of weapons and Force "
      "Metals), mechaniloids (the units of the Deployment Center with their levels and parts; the boxes of these "
      "parts stay open if they were opened).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         u32 groups = 0;
         std::string s = lower(v);
         std::replace(s.begin(), s.end(), ',', ' ');
         std::istringstream in(s);
         for (std::string word; in >> word;) {
             if (word == "none") continue;
             int g = 0;
             while (g < ngplus::kCarryGroups && word != ngplus::kCarryNames[g]) ++g;
             if (g == ngplus::kCarryGroups) return false;
             groups |= 1u << g;
         }
         c.ngplusCustom = groups;
         return true;
     },
     [](const HostConfig& c) {
         std::string s;
         for (int g = 0; g < ngplus::kCarryGroups; ++g)
             if (c.ngplusCustom >> g & 1) s += (s.empty() ? "" : ",") + std::string(ngplus::kCarryNames[g]);
         return s.empty() ? std::string("none") : s;
     }},
    {{"ngplus_enemies", "off",
      "New Game+: how strong the enemies are: off (the original ones), cycle (every New Game+ makes them "
      "stronger: from level 40 up in cycle 2, then 55, 70, 85 and 99 from cycle 6 on, with ngplus_level_limit=150 "
      "115, 130 and 150 in cycles 7 to 9; raised at least to 25 levels below the party that fights, bosses to 10 "
      "below it) or level (they keep up with the level of that party). One or two fighters face a smaller "
      "increase at limit 150. At 99 this applies only to the party-based minimum in cycle. "
      "Stronger enemies give more EXP and zenny. Only a running New Game+ "
      "game has it, from the next battle on; a first game, a cleared one and the boss rush keep the original "
      "enemies. Asked for in the window that opens before a New Game+ starts, and on the field menu's Extras page "
      "More options during one.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"off", "cycle", "level"}, c.ngplusEnemies); },
     [](const HostConfig& c) { return std::string(ngplus_enemies::mode_name(c.ngplusEnemies)); }},
    {{"chest_markers", "on",
      "The field minimap marks each unopened treasure chest of the area with a diamond in the chest's "
      "colour: blue, green, pink or yellow (the game's own mark is a small cyan square like an open door's): on "
      "or off. Hidden items stay for the GBA Treasure Radar. Also on the field menu's Extras page Hints and markers.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_bool(v, c.chestMarkers); },
     [](const HostConfig& c) { return std::string(c.chestMarkers ? "on" : "off"); }},
    {{"pause_on_focus_loss", "0", "Pause the game while its window is in the background.", Apply::Live, true},
     BOOL_KEY(pauseOnFocusLoss)},
    {{"screenshot_folder", "", "Folder of the screenshot key's pictures (empty: screenshots next to MMXCM_PC.exe).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         c.screenshotFolder = v;
         return true;
     },
     [](const HostConfig& c) { return c.screenshotFolder; }},
    {{"screenshot_43", "0",
      "Screenshot key: scale the picture to the shape shown, 4:3 or the widescreen shape (else the internal "
      "resolution).",
      Apply::Live, true},
     BOOL_KEY(screenshot43)},
    {{"hide_cursor", "0", "Hide the mouse cursor over the game after 2 seconds without movement.", Apply::Live, true},
     BOOL_KEY(hideCursor)},
    {{"remember_window", "0", "Save the window size, position and fullscreen state at exit.", Apply::Live, true},
     BOOL_KEY(rememberWindow)},
    {{"window_x", "", "Window position at start (written with remember_window=1; empty: centered).", Apply::Live,
      true},
     [](HostConfig& c, const std::string& v) { return parse_position(v, c.windowX); },
     [](const HostConfig& c) { return format_position(c.windowX); }},
    {{"window_y", "", "", Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_position(v, c.windowY); },
     [](const HostConfig& c) { return format_position(c.windowY); }},
    // ---- quick save and autosave (quicksave.cpp; separate from the memory card)
    {{"autosave", "off",
      "Autosave: off, or area (the game is saved into the autosave slot when you enter another area and can "
      "walk again).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"off", "area"}, c.autosave); },
     [](const HostConfig& c) { return std::string(c.autosave == 1 ? "area" : "off"); }},
    {{"autosave_interval", "2", "Autosave: at least this many minutes apart (0 to 30; 0: every area).", Apply::Live,
      true},
     RANGE_KEY(autosaveInterval, 0, 30)},
    {{"quick_load_position", "exact",
      "Quick load: Mega Man X starts where he was saved (exact) or at the entrance he came in by (entrance).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"exact", "entrance"}, c.quickLoadPosition); },
     [](const HostConfig& c) { return std::string(c.quickLoadPosition == 1 ? "entrance" : "exact"); }},
    // ---- achievements, statistics and the boss rush (achievements.cpp, bossrush.cpp)
    {{"achievements", "1",
      "Achievements and play statistics, counted while you play (they only watch the game and never change it; "
      "save/achievements.json).",
      Apply::Live, true},
     BOOL_KEY(achievements)},
    {{"achievement_popups", "1", "A small notice for a few seconds when an achievement unlocks.", Apply::Live, true},
     BOOL_KEY(achievementPopups)},
    {{"boss_rush_party", "quick",
      "Boss rush: the party, levels, equipment and items of the quick save slot (quick) or the autosave slot (auto).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"quick", "auto"}, c.bossRushParty); },
     [](const HostConfig& c) { return std::string(c.bossRushParty == 1 ? "auto" : "quick"); }},
    {{"boss_rush_heal", "1", "Boss rush: life and weapon energy refilled between two bosses.", Apply::Live, true},
     BOOL_KEY(bossRushHeal)},
    {{"lexicon_names", "english",
      "Enemy lexicon (Extras tab): the enemy, item and area names in english or game (the language the game runs "
      "in). The lexicon counts the enemies met while achievements=1 (save/lexicon.json).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"english", "game"}, c.lexiconNames); },
     [](const HostConfig& c) { return std::string(c.lexiconNames == 1 ? "game" : "english"); }},
    // ---- the Cheats tab's built-in cheats (cheats.cpp); the one-shot ones are buttons, not keys
    {{"cheat_sub_tanks_full", "0",
      "Cheat: the sub tanks are refilled all the time. Any cheat on locks achievements and boss rush best times.",
      Apply::Live, true},
     BOOL_KEY(cheatSubTanksFull)},
    {{"cheat_invincible", "0",
      "Cheat: party members take no damage and are immune to instant death (healing still works).", Apply::Live,
      true},
     BOOL_KEY(cheatInvincible)},
    {{"cheat_infinite_we", "0",
      "Cheat: Weapon Energy stays at 100 % in battles (Action Triggers and sub weapons always ready).", Apply::Live,
      true},
     BOOL_KEY(cheatInfiniteWe)},
    {{"cheat_unlimited_hyper", "0", "Cheat: Hyper Mode can always be used in battles and does not run out.",
      Apply::Live, true},
     BOOL_KEY(cheatUnlimitedHyper)},
    {{"cheat_damage", "1",
      "Cheat: the party's damage on enemies: 1 (original), 2, 4 or 10 (times, at most 99999 a hit), or kill (every "
      "hit that deals damage defeats the enemy; story bosses still end their fight the story's way).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         std::string s = lower(v);
         if (!s.empty() && s.back() == 'x') s.pop_back();
         if (s == "1" || s == "100") c.cheatPartyDamage = 100;
         else if (s == "2" || s == "200") c.cheatPartyDamage = 200;
         else if (s == "4" || s == "400") c.cheatPartyDamage = 400;
         else if (s == "10" || s == "1000") c.cheatPartyDamage = 1000;
         else if (s == "kill" || s == "0") c.cheatPartyDamage = 0;
         else return false;
         return true;
     },
     [](const HostConfig& c) {
         return c.cheatPartyDamage == 0 ? std::string("kill") : std::to_string(c.cheatPartyDamage / 100);
     }},
    {{"cheat_status_immune", "0",
      "Cheat: virus, bind, freeze, berserk, blind, instant death, drains and stat-down effects no longer affect the "
      "party.",
      Apply::Live, true},
     BOOL_KEY(cheatStatusImmune)},
    {{"cheat_always_escape", "0",
      "Cheat: escaping from a battle always works where the game allows escaping (story and boss battles still "
      "cannot be escaped).",
      Apply::Live, true},
     BOOL_KEY(cheatAlwaysEscape)},
    {{"cheat_no_fm_overload", "0",
      "Cheat: carrying more Force Metal load than a character can bear causes no penalty at the start of a battle.",
      Apply::Live, true},
     BOOL_KEY(cheatNoFmOverload)},
    {{"cheat_rewards", "1",
      "Cheat: EXP, zenny and Force Metal Energy of a battle: 1 (original), 2, 5 or 10 (times; the game's limits "
      "stay). Works on top of the difficulty's EXP and zenny.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         std::string s = lower(v);
         if (!s.empty() && s.back() == 'x') s.pop_back();
         if (s == "1" || s == "100") c.cheatRewards = 100;
         else if (s == "2" || s == "200") c.cheatRewards = 200;
         else if (s == "5" || s == "500") c.cheatRewards = 500;
         else if (s == "10" || s == "1000") c.cheatRewards = 1000;
         else return false;
         return true;
     },
     [](const HostConfig& c) { return std::to_string(c.cheatRewards / 100); }},
    {{"cheat_always_drop", "0", "Cheat: enemies always drop the items they can drop.", Apply::Live, true},
     BOOL_KEY(cheatAlwaysDrop)},
    {{"cheat_always_steal", "0", "Cheat: stealing an item an enemy holds always works.", Apply::Live, true},
     BOOL_KEY(cheatAlwaysSteal)},
    {{"debug_controller2", "off",
      "Controller 2 debug inputs: off (as released: the game never reads controller 2) or on (controller 2 reaches "
      "the developers' test inputs left in the game: L held in battle: every hit takes 75 % of the target's life "
      "energy, R in the field: a battle, A: walk through walls, ...). On counts as a cheat and can break saves.",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_bool(v, c.debugController2); },
     [](const HostConfig& c) { return std::string(c.debugController2 ? "on" : "off"); }},
    // ---- the Mettaur dispatches of the Game tab (dispatch.cpp)
    {{"dispatch_notify", "1",
      "Mettaur dispatches (Game tab): a short notice when a dispatch's time is over while you play.", Apply::Live,
      true},
     BOOL_KEY(dispatchNotify)},
    {{"dispatch_names", "english",
      "Mettaur dispatches (Game tab): the destination and unit names in english or game (the language the game "
      "runs in).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"english", "game"}, c.dispatchNames); },
     [](const HostConfig& c) { return std::string(c.dispatchNames == 1 ? "game" : "english"); }},
    // ---- Discord Rich Presence (discord_presence.cpp)
    {{"discord_presence", "1",
      "Discord Rich Presence: area, chapter and party on your Discord profile while Discord runs and its activity "
      "sharing is on.",
      Apply::Live, true},
     BOOL_KEY(discordPresence)},
    {{"discord_names", "english",
      "Names in the Discord presence (areas, characters, bosses, chapter titles): english or game (the language "
      "the game runs in).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"english", "game"}, c.discordNames); },
     [](const HostConfig& c) { return std::string(c.discordNames == 1 ? "game" : "english"); }},
    // ---- the Game Boy Advance treasure radar (gba.h); off, no GBA is connected
    {{"gba_radar", "off",
      "Game Boy Advance treasure radar: off (no GBA connected), overlay (a picture in a corner of the game) or "
      "window (a second window). Start it in the field menu: Treasure Radar (from chapter 4 on).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"off", "overlay", "window"}, c.gbaRadar); },
     [](const HostConfig& c) {
         static const char* const names[] = {"off", "overlay", "window"};
         return std::string(names[std::clamp(c.gbaRadar, 0, 2)]);
     }},
    {{"gba_port", "2", "GBA radar: the controller socket of the GBA (2, 3 or 4; the game searches them in this order).",
      Apply::Live, true},
     RANGE_KEY(gbaPort, 2, 4)},
    {{"gba_overlay_corner", "top_right",
      "GBA radar picture: its corner (top_left, top_right, bottom_left, bottom_right); in the field a "
      "picture that would cover the minimap moves up above it (or beside it).", Apply::Live, true},
     [](HostConfig& c, const std::string& v) {
         return parse_choice(v, {"top_left", "top_right", "bottom_left", "bottom_right"}, c.gbaCorner);
     },
     [](const HostConfig& c) {
         static const char* const names[] = {"top_left", "top_right", "bottom_left", "bottom_right"};
         return std::string(names[std::clamp(c.gbaCorner, 0, 3)]);
     }},
    {{"gba_overlay_scale", "0",
      "GBA radar picture: its size, 0 (automatic: the largest whole multiple up to a quarter of the picture height, "
      "at least 1x; fitted into the bar beside a 4:3 picture with anchor window) or 1 to 4 times the GBA screen "
      "(240x160 pixels); every size at most half the picture's width and height.",
      Apply::Live, true},
     RANGE_KEY(gbaScale, 0, 4)},
    {{"gba_overlay_opacity", "90", "GBA radar picture: opacity in percent (20 to 100).", Apply::Live, true},
     RANGE_KEY(gbaOpacity, 20, 100)},
    {{"gba_overlay_anchor", "picture",
      "GBA radar picture: in the corner of the game picture (picture) or of the window (window; in the bar beside "
      "a 4:3 picture in a wide window, where the automatic size fits it into the bar, down to half size).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_choice(v, {"picture", "window"}, c.gbaAnchor); },
     [](const HostConfig& c) { return std::string(c.gbaAnchor == 1 ? "window" : "picture"); }},
    {{"gba_overlay_field_only", "1",
      "GBA radar picture: only in the field (hidden in battles, menus and cut scenes, where it shows no items, and "
      "while the field menu sends the program).",
      Apply::Live, true},
     BOOL_KEY(gbaFieldOnly)},
    {{"gba_window_on_top", "0", "GBA radar window: always on top of other windows.", Apply::Live, true},
     BOOL_KEY(gbaWindowOnTop)},
    {{"gba_window_x", "", "GBA radar window: position and size (saved when the window was moved or resized).",
      Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_position(v, c.gbaWindowX); },
     [](const HostConfig& c) { return format_position(c.gbaWindowX); }},
    {{"gba_window_y", "", "", Apply::Live, true},
     [](HostConfig& c, const std::string& v) { return parse_position(v, c.gbaWindowY); },
     [](const HostConfig& c) { return format_position(c.gbaWindowY); }},
    {{"gba_window_width", "480", "", Apply::Live, true}, RANGE_KEY(gbaWindowWidth, 120, 8192)},
    {{"gba_window_height", "320", "", Apply::Live, true}, RANGE_KEY(gbaWindowHeight, 80, 8192)},
    {{"gba_sound", "1", "GBA radar: its beeps (faster and louder near a hidden item) and zoom clicks.", Apply::Live, true},
     BOOL_KEY(gbaSound)},
    {{"gba_volume", "100", "GBA radar: volume of its sounds in percent (0 to 100).", Apply::Live, true},
     RANGE_KEY(gbaVolume, 0, 100)},
    KEYS(kGbaA, "Keypad 3", "Keyboard, GBA radar A button (brighter picture)."),
    KEYS(kGbaB, "Keypad 1", "Keyboard, GBA radar B button (darker picture)."),
    KEYS(kGbaL, "Keypad 7", "Keyboard, GBA radar L button (zoom out)."),
    KEYS(kGbaR, "Keypad 9", "Keyboard, GBA radar R button (zoom in)."),
    GBAPAD(kProfileStandard, kGbaLayer, "back",
           "Controller: held, the GBA radar's buttons below (back: Back then opens the settings menu when released "
           "alone)."),
    GBAPAD(kProfileStandard, kGbaPadA, "a", "Controller, GBA radar A while the layer button is held."),
    GBAPAD(kProfileStandard, kGbaPadB, "b", "Controller, GBA radar B while the layer button is held."),
    GBAPAD(kProfileStandard, kGbaPadL, "leftshoulder,lefttrigger", "Controller, GBA radar L while the layer button is held."),
    GBAPAD(kProfileStandard, kGbaPadR, "rightshoulder,righttrigger",
           "Controller, GBA radar R while the layer button is held."),
    GBAPAD(kProfileGameCube, kGbaLayer, "",
           "GameCube controllers: the GBA radar's layer button (empty: none; the keyboard keys work)."),
    GBAPAD(kProfileGameCube, kGbaPadA, "a", "GameCube controllers, GBA radar A while the layer button is held."),
    GBAPAD(kProfileGameCube, kGbaPadB, "x", "GameCube controllers, GBA radar B while the layer button is held."),
    GBAPAD(kProfileGameCube, kGbaPadL, "lefttrigger", "GameCube controllers, GBA radar L while the layer button is held."),
    GBAPAD(kProfileGameCube, kGbaPadR, "righttrigger", "GameCube controllers, GBA radar R while the layer button is held."),
    {{"dvd_timing", "0",
      "Loading takes as long as on the console: disc drive, memory card, sound uploads (default: near instant).",
      Apply::Restart, false},
     BOOL_KEY(dvdTiming)},
    {{"language", "0", "Console language: 0 English, 1 German, 2 French.", Apply::Restart, false}, INT_KEY(language)},
};
#undef BOOL_KEY
#undef INT_KEY
#undef RANGE_KEY
#undef KEYS
#undef PAD
#undef GCPAD
#undef STICK
#undef HOTKEY
#undef GBAPAD

constexpr size_t kCount = sizeof(kEntries) / sizeof(kEntries[0]);
bool g_dirty[kCount] = {};
// Apply::Restart keys the menu changed: the value for the next start (the running one stays).
bool g_hasNext[kCount] = {};
std::string g_next[kCount];

int index_of(const char* key) {
    for (size_t i = 0; i < kCount; ++i)
        if (std::strcmp(kEntries[i].def.key, key) == 0) return static_cast<int>(i);
    return -1;
}

int index_of_old(const char* key) {
    for (size_t i = 0; i < kCount; ++i)
        if (kEntries[i].oldKey && std::strcmp(kEntries[i].oldKey, key) == 0) return static_cast<int>(i);
    return -1;
}

void apply_default(const Entry& e) {
    if (!e.parse(host_config(), e.def.defaultValue)) log_error("settings: bad default for %s", e.def.key);
}

struct Line {
    std::string key, value;
    bool isKey = false;
};

// key=value of a line; comment lines (; or #) and lines without = are no key lines.
Line split_line(const std::string& raw) {
    Line l;
    const std::string t = trim(raw);
    if (t.empty() || t[0] == ';' || t[0] == '#') return l;
    const size_t eq = t.find('=');
    if (eq == std::string::npos) return l;
    l.key = trim(t.substr(0, eq));
    l.value = trim(t.substr(eq + 1));
    l.isKey = !l.key.empty();
    return l;
}

const char kBom[] = "\xEF\xBB\xBF";

std::string read_file(const std::filesystem::path& path, bool& bom) {
    std::string text;
    std::ifstream in(path, std::ios::binary);
    if (in) text.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    bom = text.compare(0, 3, kBom) == 0;
    if (bom) text.erase(0, 3);
    return text;
}

struct Write {
    std::string key, value, comment;
    std::string oldKey;  // (Entry::oldKey: a line with this name becomes the key's line, unless it has one)
};

bool has_key_line(const std::string& text, const std::string& key) {
    for (size_t pos = 0; pos < text.size();) {
        const size_t end = std::min(text.find('\n', pos), text.size());
        const Line l = split_line(text.substr(pos, end - pos));
        if (l.isKey && l.key == key) return true;
        pos = end + 1;
    }
    return false;
}

// Replaces every key= line of the given keys (keeping each line's own ending), appends the missing
// ones, and writes the file through a temporary file.
bool write_keys(std::vector<Write> keys, std::string& error) {
    const std::filesystem::path path = file();
    bool bom = false;
    const std::string text = read_file(path, bom);
    const std::string eol = text.empty() || text.find("\r\n") != std::string::npos ? "\r\n" : "\n";
    for (Write& w : keys)
        if (!w.oldKey.empty() && has_key_line(text, w.key)) w.oldKey.clear();
    std::vector<bool> found(keys.size(), false);
    std::string out = bom ? kBom : "";
    for (size_t pos = 0; pos < text.size();) {
        const size_t nl = text.find('\n', pos);
        const size_t end = nl == std::string::npos ? text.size() : nl + 1;
        size_t body = end;
        while (body > pos && (text[body - 1] == '\n' || text[body - 1] == '\r')) --body;
        const Line l = split_line(text.substr(pos, body - pos));
        size_t match = keys.size();
        if (l.isKey)
            for (size_t i = 0; i < keys.size(); ++i)
                if (keys[i].key == l.key || (!keys[i].oldKey.empty() && keys[i].oldKey == l.key)) match = i;
        if (match < keys.size()) {
            out += keys[match].key + "=" + keys[match].value;
            out.append(text, body, end - body);
            found[match] = true;
        } else {
            out.append(text, pos, end - pos);
        }
        pos = end;
    }
    bool appended = false;
    for (size_t i = 0; i < keys.size(); ++i) {
        if (found[i]) continue;
        if (!out.empty() && out.back() != '\n') out += eol;
        if (!keys[i].comment.empty()) {
            // a blank line before the appended keys, like the groups in the shipped file
            const std::string blank = eol + eol;
            const bool hasText = out.size() > (bom ? 3u : 0u);
            const bool endsBlank = out.size() >= blank.size() && out.compare(out.size() - blank.size(), blank.size(), blank) == 0;
            if (hasText && !endsBlank && !appended) out += eol;
            out += "; " + keys[i].comment + eol;
        }
        out += keys[i].key + "=" + keys[i].value + eol;
        appended = true;
    }
    std::error_code ec;
    std::filesystem::path temp = path;
    temp += ".tmp";
    {
        std::ofstream o(temp, std::ios::binary | std::ios::trunc);
        o.write(out.data(), static_cast<std::streamsize>(out.size()));
        o.close();
        if (!o) {
            error = "cannot write " + utf8(temp);
            std::filesystem::remove(temp, ec);
            return false;
        }
    }
    std::filesystem::rename(temp, path, ec);
    if (ec) {
        error = "cannot replace " + utf8(path) + ": " + ec.default_error_condition().message();
        std::filesystem::remove(temp, ec);
        return false;
    }
    return true;
}

}  // namespace

std::filesystem::path file() { return host_exe_dir() / "settings.ini"; }

void load() {
    // every key starts at its default (the bindings have no built-in value in HostConfig)
    for (const Entry& e : kEntries) apply_default(e);
    bool bom = false;
    const std::string text = read_file(file(), bom);
    bool named[kCount] = {};  // the key stands in the file under its own name (which wins over an old one)
    size_t pos = 0;
    while (pos < text.size()) {
        const size_t nl = text.find('\n', pos);
        const size_t end = nl == std::string::npos ? text.size() : nl;
        const Line l = split_line(text.substr(pos, end - pos));
        pos = end + 1;
        if (!l.isKey) continue;
        int i = index_of(l.key.c_str());
        if (i >= 0) named[i] = true;
        else if (i = index_of_old(l.key.c_str()); i >= 0 && named[i]) continue;
        if (i < 0) continue;  // unknown keys stay in the file untouched
        const Entry& e = kEntries[i];
        if (!e.parse(host_config(), l.value)) {
            log_warn("settings.ini: invalid value \"%s\" for %s, using %s", l.value.c_str(), e.def.key,
                     e.def.defaultValue[0] ? e.def.defaultValue : "the default");
            apply_default(e);
        }
    }
}

void use_menu_defaults() {
    for (const Entry& e : kEntries)
        if (e.def.menuKey) apply_default(e);
    // (the older keys still apply: the log says which differ, so a changed picture has a reason)
    std::string used;
    for (const Entry& e : kEntries) {
        if (e.def.menuKey || std::strcmp(e.def.key, "path") == 0) continue;
        const std::string value = e.format(host_config());
        if (value != e.def.defaultValue) used += std::string(used.empty() ? "" : " ") + e.def.key + "=" + value;
    }
    if (!used.empty()) log_info("settings: automated run with %s (settings.ini or command line)", used.c_str());
}

const Def* find(const char* key) {
    const int i = index_of(key);
    return i < 0 ? nullptr : &kEntries[i].def;
}

std::string get(const char* key) {
    const int i = index_of(key);
    return i < 0 ? std::string() : kEntries[i].format(host_config());
}

std::string next(const char* key) {
    const int i = index_of(key);
    if (i < 0) return std::string();
    return g_hasNext[i] ? g_next[i] : kEntries[i].format(host_config());
}

bool set(const char* key, const std::string& value) {
    const int i = index_of(key);
    if (i < 0) return false;
    HostConfig copy = host_config();
    if (!kEntries[i].parse(copy, value)) return false;
    if (kEntries[i].def.apply == Apply::Restart) {
        g_next[i] = kEntries[i].format(copy);
        g_hasNext[i] = true;
    } else {
        host_config() = copy;
    }
    g_dirty[i] = true;
    return true;
}

int parse_widescreen(const std::string& value) {
    bool on = false;
    if (parse_bool(value, on)) return on ? kWide16x9 : kWideOff;  // (0 / 1 of older versions)
    int mode = 0;
    if (parse_choice(value, {"off", "16:9", "21:9", "32:9", "auto"}, mode)) return mode;
    return -1;
}

bool apply(const char* key, const std::string& value) {
    const int i = index_of(key);
    return i >= 0 && kEntries[i].parse(host_config(), value);
}

void reset(const char* key) {
    const int i = index_of(key);
    if (i < 0) return;
    if (kEntries[i].def.apply == Apply::Restart) {
        set(key, kEntries[i].def.defaultValue);
        return;
    }
    apply_default(kEntries[i]);
    g_dirty[i] = true;
}

void changed(const char* key) {
    const int i = index_of(key);
    if (i >= 0) g_dirty[i] = true;
    else log_error("settings: unknown key %s", key);
}

void change_all() { std::fill(std::begin(g_dirty), std::end(g_dirty), true); }

bool dirty() { return std::find(std::begin(g_dirty), std::end(g_dirty), true) != std::end(g_dirty); }

bool save(std::string& error) {
    if ((host_config().automated && !host_config().testSave) || !dirty()) return true;
    std::vector<Write> keys;
    for (size_t i = 0; i < kCount; ++i)
        if (g_dirty[i])
            keys.push_back({kEntries[i].def.key, g_hasNext[i] ? g_next[i] : kEntries[i].format(host_config()),
                            kEntries[i].def.comment, kEntries[i].oldKey ? kEntries[i].oldKey : ""});
    if (!write_keys(keys, error)) return false;
    std::fill(std::begin(g_dirty), std::end(g_dirty), false);
    log_info("settings.ini saved (%zu changed keys)", keys.size());
    return true;
}

bool save_path(const std::filesystem::path& root, std::string& error) {
    std::error_code ec;
    std::filesystem::path absolute = std::filesystem::absolute(root, ec);
    if (ec) absolute = root;
    return write_keys({{"path", utf8(absolute), ""}}, error);
}

}  // namespace settings
