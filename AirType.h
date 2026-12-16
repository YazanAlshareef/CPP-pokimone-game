#include "Pokemon.h"
#include "TypeEffectiveness.h"

// AirType.h
// Defines the AirType Pokemon class, which inherits from the abstract base class "Pokemon".

class AirType : public Pokemon {
public:
    // Constructor to initialize AirType Pokemon with specific name, HP, and attack power
    AirType(std::string n) : Pokemon(n, 95, 24) {}

    // Returns the Pokemon type as a string ("Air")
    std::string getType() const override { return "Air"; }

    // Returns the passive ability of the AirType Pokemon
    std::string getPassive() const override { return "10% chance to dodge all attacks"; }

    // Performs a regular attack on the target Pokemon
    void attack(Pokemon& target) override {
        TypeEffectiveness te;  // Create an instance of TypeEffectiveness to get damage multiplier
        float mod = te.getMultiplier("Air", target.getType());  // Get effectiveness multiplier based on types
        int dmg = static_cast<int>(attackPower * mod);  // Calculate final damage
        std::cout << name << " attacks with Wind Cutter!\n";  // Print attack message
        target.takeDamage(dmg);  // Apply damage to the target Pokemon
        std::cout << "It dealt " << dmg << " damage.\n";  // Print damage dealt
    }

    // Uses the ultimate attack, which deals double damage
    void useUltimate(Pokemon& target) override {
        if (!canUseUltimate()) {  // Check if ultimate has already been used
            std::cout << name << " has already used their ultimate!\n";  // Notify user
            return;
        }
        TypeEffectiveness te;  // Create an instance of TypeEffectiveness
        float mod = te.getMultiplier("Air", target.getType());  // Get effectiveness multiplier
        int dmg = static_cast<int>(attackPower * 2.0f * mod);  // Calculate double damage for ultimate
        std::cout << name << " uses Tornado Slash!\n";  // Print ultimate attack message
        target.takeDamage(dmg);  // Apply damage to the target Pokemon
        markUltimateUsed();  // Mark that ultimate has been used
    }
};
