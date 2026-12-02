// settings.ini beside the executable: one table of keys that the loader, the settings menu and
// the writer share. The values live in HostConfig (host.h).
#pragma once

#include <filesystem>
#include <string>

namespace settings {

// When a changed value takes effect.
enum class Apply { Live, OnApply, Restart };

struct Def {
    const char* key;
    const char* defaultValue;
    const char* comment;  // one line, written above the key when the key is appended to the file
    Apply apply;
    // Added with the settings menu: automated runs ignore it (built-in default). The older keys
    // (path, scale, width, height, fullscreen, stretch, deflicker, dvd_timing, language) apply in
    // every run as before the menu: comparison folders set deflicker=1 that way.
    bool menuKey;
};

// Reads settings.ini into host_config() (before the command line is parsed). Unknown keys are
// ignored; an invalid value falls back to the default with a warning.
void load();
// Automated runs: every settings menu key goes back to its built-in default; the older keys that
// differ from their defaults are logged.
void use_menu_defaults();

const Def* find(const char* key);
// The value of `key` as settings.ini writes it.
std::string get(const char* key);
// The value the next start uses: for a key that applies after a restart (Apply::Restart) the one
// the menu set, else get().
std::string next(const char* key);
// Parses `value` into host_config() and marks the key for saving; false (nothing changed) when the
// value is invalid. A key that applies after a restart keeps its running value in host_config():
// the new one is only saved (the game reads language and dvd_timing while it runs).
bool set(const char* key, const std::string& value);
// Parses `value` into host_config() for this run only (a test switch on the command line): the key
// is not marked for saving. False when the key or the value is invalid.
bool apply(const char* key, const std::string& value);
// A value of the widescreen key (0 / 1 of older versions, off, 16:9, 21:9, 32:9, auto) as a
// HostWide mode (host.h); -1 when it is none of them.
int parse_widescreen(const std::string& value);
// Sets the key to its default and marks it for saving (Apply::Restart keys: for the next start).
void reset(const char* key);
// Marks a key whose HostConfig field was changed directly.
void changed(const char* key);
void change_all();  // every key (--test-save-all)
bool dirty();

// Writes the changed keys into settings.ini: the file is read again, every key= line of a changed
// key is replaced, comments and other lines stay, missing keys are appended with their comment.
// Never writes in automated runs (but --test-save ones).
bool save(std::string& error);
// Stores path= (the game data folder, made absolute); also in automated runs and --extract-disc.
bool save_path(const std::filesystem::path& root, std::string& error);

std::filesystem::path file();

}  // namespace settings
