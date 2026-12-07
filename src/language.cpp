// amped3 - the game's text and voice languages (see language.h).

#include "language.h"

#include <cctype>
#include <string>

#include <rex/cvar.h>
#include <rex/filesystem/vfs.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/runtime.h>

REXCVAR_DEFINE_STRING(text_language, "english", "Amped 3",
                      "The game's language for its menus and text: english, french or german "
                      "(when the game starts)");
REXCVAR_DEFINE_STRING(voice_language, "english", "Amped 3",
                      "The language of the game's voices (dialogue, story scenes and the trail "
                      "map's movie): english, french or german (when the game starts). The "
                      "subtitles shown are this language's");
REXCVAR_DEFINE_BOOL(trace_language, false, "Amped 3/Diagnostics",
                    "Log each time the game asks its language, where from and what it was told");

namespace amped3::language {
namespace {

std::string Known(std::string v) {
  for (auto& c : v) c = char(std::tolower(static_cast<unsigned char>(c)));
  return v == "french" || v == "german" ? v : std::string("english");
}

// The console's language numbers (XGetLanguage): English 1, German 3,
// French 4.
uint32_t Id(const std::string& language) {
  return language == "german" ? 3u : language == "french" ? 4u : 1u;
}

std::string Title(const std::string& language) {
  return language == "german" ? "German" : language == "french" ? "French" : "English";
}

void Answer(PPCRegister& r3, const char* where) {
  const uint32_t id = Id(Text());
  if (REXCVAR_GET(trace_language)) {
    REXLOG_INFO("Language: the game asked at {} (the SDK said {}): told {} ({})", where, r3.u32, id, Text());
  }
  r3.u64 = id;
}

}  // namespace

std::string Text() { return Known(REXCVAR_GET(text_language)); }
std::string Voice() { return Known(REXCVAR_GET(voice_language)); }

void Install(rex::Runtime* runtime) {
  auto* fs = runtime ? runtime->file_system() : nullptr;
  if (!fs) return;
  const std::string voice = Title(Voice());
  REXLOG_INFO("Language: text {}, voices {}", Title(Text()), voice);
  // Every other language's voices pointed at the chosen one's (the game
  // asks by its own language; the links are by prefix, a path matching one
  // rewritten to the other; the chosen language's own has none, so no
  // loop). Under each name the game's files can be reached by: game:, d:
  // and the device itself (game: is itself a link to it, and the links are
  // tried in no set order).
  static const char* kRoots[] = {"game:", "d:", "\\Device\\Harddisk0\\Partition1"};
  for (const char* other : {"English", "French", "German"}) {
    if (voice == other) continue;
    for (const char* root : kRoots) {
      const std::string r = root;
      fs->RegisterSymbolicLink(r + "\\audiobin\\" + other, r + "\\audiobin\\" + voice);
      fs->RegisterSymbolicLink(r + "\\GameInfo\\AmpedWorldMovies\\Trail_Map_" + other,
                               r + "\\GameInfo\\AmpedWorldMovies\\Trail_Map_" + voice);
    }
  }
}

}  // namespace amped3::language

// The game's seven asks for the console's language (right after each
// XGetLanguage call: r3 its answer).
#define AMPED3_LANGUAGE_SITE(addr)                                            \
  void Amped3_Language_##addr(PPCRegister& r3) {                              \
    amped3::language::Answer(r3, "0x" #addr);                                 \
  }
AMPED3_LANGUAGE_SITE(8245612C)
AMPED3_LANGUAGE_SITE(827F5E14)
AMPED3_LANGUAGE_SITE(8248DF98)
AMPED3_LANGUAGE_SITE(824552C0)
AMPED3_LANGUAGE_SITE(822A29EC)
AMPED3_LANGUAGE_SITE(82461418)
AMPED3_LANGUAGE_SITE(822BCA28)
