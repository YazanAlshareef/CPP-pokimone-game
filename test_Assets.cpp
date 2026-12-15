// Checks that every asset path in Assets.h points at a real file.
// Run from the repository folder (make test does).
#include <fstream>
#include <iostream>
#include "Assets.h"

static bool exists(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return f.good();
}

int main() {
    // Plain checks, not assert(), so the test still works when built with -DNDEBUG.
    if (!exists(FONT_PATH)) { std::cerr << "Missing font: " << FONT_PATH << std::endl; return 1; }
    if (!exists(MUSIC_PATH)) { std::cerr << "Missing music: " << MUSIC_PATH << std::endl; return 1; }
    for (const auto& path : backgroundFiles()) {
        if (!exists(path)) { std::cerr << "Missing background: " << path << std::endl; return 1; }
    }
    if (typeImageFiles().size() != 12) { std::cerr << "Expected 12 type images" << std::endl; return 1; }
    for (const auto& entry : typeImageFiles()) {
        if (!exists(entry.second)) {
            std::cerr << "Missing image for " << entry.first << ": " << entry.second << std::endl;
            return 1;
        }
    }
    if (typeImageFile("Fire") != "assets/fire.png" || !typeImageFile("Grass").empty()) {
        std::cerr << "typeImageFile lookup is wrong" << std::endl;
        return 1;
    }
    std::cout << "Asset tests passed." << std::endl;
    return 0;
}
