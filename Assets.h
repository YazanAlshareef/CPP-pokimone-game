#ifndef ASSETS_H
#define ASSETS_H

// Asset file paths in one place. Paths are relative to the repository folder,
// which is where the game is run from. No SFML here, so tests can include it.

#include <map>
#include <string>
#include <vector>

const std::string MUSIC_PATH = "assets/bgm.ogg";
const std::string FONT_PATH = "assets/LiberationSans-Regular.ttf";

// Screen backgrounds.
const std::string WELCOME_BG = "assets/welcome_bg.png";
const std::string TRAINER_BG = "assets/trainer_bg.png";
const std::string SELECTION_BG = "assets/selection_bg.png";
const std::string NICKNAME_BG = "assets/nickname_bg.png";
const std::string BATTLE_BG = "assets/battle_bg.png";

inline const std::vector<std::string>& backgroundFiles() {
    static const std::vector<std::string> files = {WELCOME_BG, TRAINER_BG, SELECTION_BG, NICKNAME_BG, BATTLE_BG};
    return files;
}

// Image for each Creature type shown on the nickname and battle screens.
inline const std::map<std::string, std::string>& typeImageFiles() {
    static const std::map<std::string, std::string> files = {
        {"Fire", "assets/fire.png"}, {"Water", "assets/water.png"}, {"Earth", "assets/earth.png"},
        {"Electric", "assets/electric.png"}, {"Air", "assets/air.png"}, {"Cyberpunk", "assets/cyberpunk.png"},
        {"Shadow", "assets/shadow.png"}, {"Magic", "assets/magic.png"}, {"Ice", "assets/ice.png"},
        {"Scorpion", "assets/scorpion.png"}, {"Tsunami", "assets/tsunami.png"}, {"Lava", "assets/lava.png"}
    };
    return files;
}

// Path for a type's image, or "" for an unknown type.
inline std::string typeImageFile(const std::string& type) {
    auto it = typeImageFiles().find(type);
    return it == typeImageFiles().end() ? "" : it->second;
}

#endif
