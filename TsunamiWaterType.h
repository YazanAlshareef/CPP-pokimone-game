#ifndef TSUNAMIWATERTYPE_H
#define TSUNAMIWATERTYPE_H

#include "WaterType.h"

// TsunamiWaterType class inherits from WaterType and adds a special ultimate move
class TsunamiWaterType : public WaterType {
public:
    // Constructor: forwards name to base WaterType constructor
    TsunamiWaterType(const std::string& name) : WaterType(name) {}

    // Reported as its own type so the type chart's Tsunami rows apply
    std::string getType() const override { return "Tsunami"; }

    // Special ultimate move unique to TsunamiWaterType
    void ultimate()  {
        std::cout << name << " unleashes a massive Tsunami wave!\n";
    }
};

#endif
