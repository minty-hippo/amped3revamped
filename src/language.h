// amped3 - the game's languages, chosen apart: the text (menus, the game's
// own strings and anything else it picks by language) and the voices (the
// dialogue's wave banks and the localized movies). Settings text_language
// and voice_language (English, French or German: the three the disc has
// voices for), kept in amped3.toml; both take effect when the game starts.
//
// The text: the game asks the console's language (XGetLanguage, seven
// places; the SDK always answers English) and these answer the setting
// instead (midasm hooks right after each call, Amped3_Language*).
//
// The voices: the game reads its dialogue from audiobin\<language>\ (and
// the trail map's movie from Trail_Map_<language>.bik) by the language it
// was told; each other language's folder (and movie) is pointed at the
// voice language's with the file system's symbolic links, whichever the
// game asks for.
#pragma once

#include <string>

namespace rex {
class Runtime;
}

namespace amped3::language {

// "english", "french" or "german" (anything else: English).
std::string Text();
std::string Voice();

// The voice links (before the game opens a file).
void Install(rex::Runtime* runtime);

}  // namespace amped3::language
