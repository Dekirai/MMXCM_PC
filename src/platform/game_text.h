// The game's own names as text: the dictionaries (chunk type 0x10) of files/data/common{E,F,G}.arc,
// read from the disc files on first use (the Discord presence, the randomizer's spoiler log). Only
// the files are read; game memory is never touched.
#pragma once

#include <string>
#include <vector>

namespace game_text {

// The entries of dictionary `name` ("namenemy", "namitem", "nambuki", ...) of the language's
// common archive (0 English, 1 French, 2 German) as UTF-8 text without the surrounding spaces;
// empty when the file or the dictionary cannot be read. The archive is read once per language.
const std::vector<std::string>& dictionary(int lang, const char* name);

// Entry `index` of a dictionary, empty when there is none.
std::string entry(int lang, const char* name, int index);

}  // namespace game_text
