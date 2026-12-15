#ifndef CREATURE_FACTORY_H
#define CREATURE_FACTORY_H

// Builds creatures from a type name and cleans player-typed names.
// No SFML here, so tests can include it.

#include <algorithm>
#include <cctype>
#include <memory>
#include <string>

#include "Creature.h"
#include "FireType.h"
#include "WaterType.h"
#include "EarthType.h"
#include "ElectricType.h"
#include "AirType.h"
#include "CyberpunkType.h"
#include "ShadowType.h"
#include "MagicType.h"
#include "IceType.h"
#include "ScorpionType.h"
#include "TsunamiWaterType.h"
#include "LavaType.h"

const std::size_t MAX_NAME_LENGTH = 20;

// Keeps printable ASCII only, trims the ends, cuts to MAX_NAME_LENGTH.
// Returns `fallback` if nothing is left.
inline std::string cleanName(const std::string& raw, const std::string& fallback = "Unnamed") {
    std::string out;
    for (unsigned char c : raw) {
        if (c >= 32 && c < 127) out += static_cast<char>(c);
    }
    std::size_t first = out.find_first_not_of(' ');
    if (first == std::string::npos) return fallback;
    std::size_t last = out.find_last_not_of(' ');
    out = out.substr(first, last - first + 1);
    if (out.size() > MAX_NAME_LENGTH) out.resize(MAX_NAME_LENGTH);
    return out;
}

// Creates a creature of the named type ("Fire", "fire", ...). Returns nullptr
// for an unknown type.
inline std::unique_ptr<Creature> makeCreature(const std::string& type, const std::string& rawName) {
    std::string t = type;
    std::transform(t.begin(), t.end(), t.begin(), [](unsigned char c) { return std::tolower(c); });
    std::string name = cleanName(rawName);

    if (t == "fire") return std::make_unique<FireType>(name);
    if (t == "water") return std::make_unique<WaterType>(name);
    if (t == "earth") return std::make_unique<EarthType>(name);
    if (t == "electric") return std::make_unique<ElectricType>(name);
    if (t == "air") return std::make_unique<AirType>(name);
    if (t == "cyberpunk") return std::make_unique<CyberpunkType>(name);
    if (t == "shadow") return std::make_unique<ShadowType>(name);
    if (t == "magic") return std::make_unique<MagicType>(name);
    if (t == "ice") return std::make_unique<IceType>(name);
    if (t == "scorpion") return std::make_unique<ScorpionType>(name);
    if (t == "tsunami") return std::make_unique<TsunamiWaterType>(name);
    if (t == "lava") return std::make_unique<LavaType>(name);
    return nullptr;
}

#endif
