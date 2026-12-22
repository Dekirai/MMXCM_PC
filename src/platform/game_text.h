// The game's own names as text: the dictionaries (chunk type 0x10) of files/data/common{E,F,G}.arc,
// read from the disc files on first use (the Discord presence, the randomizer's spoiler log). Only
// the files are read; game memory is never touched. And the other way round: the port's own text as
// the game's text codes (encode), drawn in the game's font by port_text.h.
#pragma once

#include "common/types.h"

#include <string>
#include <string_view>
#include <vector>

namespace game_text {

// The entries of dictionary `name` ("namenemy", "namitem", "nambuki", ...) of the language's
// common archive (0 English, 1 French, 2 German) as UTF-8 text without the surrounding spaces;
// empty when the file or the dictionary cannot be read. The archive is read once per language.
const std::vector<std::string>& dictionary(int lang, const char* name);

// Entry `index` of a dictionary, empty when there is none.
std::string entry(int lang, const char* name, int index);

// A name that ends with a number ("Power +5", "LE +1000", "Neutralizer -10") shows `amount` instead from
// now on, in every language and to everyone who asks above; 0 brings the disc's number back. For the
// randomizer's Force Metals (the game's own dictionary in memory is changed there).
void set_amount(const char* name, int index, int amount);
// Entry `index` as the disc has it.
std::string original(int lang, const char* name, int index);

// Our own text (UTF-8) as the game's text codes, the inverse of the decoding above: digits, A-Z,
// a-z, the Latin-1 letters (U+00C0..U+00FF) and oe, the punctuation of the European fonts
// (, . : ; ? ! / \ ~ _ ^ ( ) + - = < > % & * ' " and the degree sign, ellipsis, typographic quotes,
// arrows, stars, note and (R) sign); a space is the game's half-width space. Escapes: {A} {B} {X}
// {Y} {L} {R} {Z} {C} (C stick) {STICK} {START} are the controller icons (drawn for the active
// controller), {c0}..{c7} switch to one of the game's text colours and {/c} back to the line's own.
// A character the fonts lack (# @ $ [ ] { } | euro, guillemets, capital OE ...) becomes '?' and is
// named in the log.
std::vector<u16> encode(std::string_view utf8);
// The codes as text again (icons and colours dropped; the check of encode in port_text.cpp).
std::string decode(const std::vector<u16>& codes);

}  // namespace game_text
