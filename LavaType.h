#ifndef LAVATYPE_H
#define LAVATYPE_H

#include "FireType.h"  // LavaType is a specialized form of FireType Creature

// LavaType.h
// Defines the LavaType Creature class, which inherits from the FireType class

class LavaType : public FireType {
public:
    // Constructor to initialize LavaType Creature with a name
    LavaType(const std::string& name) : FireType(name) {}

    // Reported as its own type so the type chart's Lava rows apply
    std::string getType() const override { return "Lava"; }

    // LavaType's special ultimate attack message
    // Note: This does not override the FireType's ultimate because the function signature is different
    void ultimate() {
        std::cout << name << " summons a blazing Lava Eruption!\n";
    }
};

#endif
