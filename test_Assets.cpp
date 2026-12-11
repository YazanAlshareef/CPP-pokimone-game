// Checks that every asset path in Assets.h points at a real file.
// Run from the repository folder (make test does).
#include <cassert>
#include <fstream>
#include <iostream>
#include "Assets.h"

static bool exists(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return f.good();
}

int main() {
    assert(exists(FONT_PATH));
    assert(typeImageFiles().size() == 12);
    for (const auto& entry : typeImageFiles()) {
        if (!exists(entry.second)) {
            std::cerr << "Missing image for " << entry.first << ": " << entry.second << std::endl;
            return 1;
        }
    }
    assert(typeImageFile("Fire") == "assets/fire.png");
    assert(typeImageFile("Grass").empty());
    std::cout << "Asset tests passed." << std::endl;
    return 0;
}
