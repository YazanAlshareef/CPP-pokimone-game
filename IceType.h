#include "Pokemon.h"
#include "TypeEffectiveness.h"

// IceType.h
// Defines the IceType Pokemon class, which inherits from the abstract base class "Pokemon".

class IceType : public Pokemon {
public:
    // Constructor to initialize IceType Pokemon with specific name, HP (100), and attack power (25)
    IceType(std::string n) : Pokemon(n, 100, 25) {}

    // Returns the Pokemon type as a string ("Ice")
    std::string getType() const override { return "Ice"; }

    // Returns the passive ability of the IceType Pokemon
    std::string getPassive() const override { return "Slows enemy (10% less ATK)"; }

    // Performs a regular attack on the target Pokemon
    void attack(Pokemon& target) override {
        TypeEffectiveness te;  // Create an instance of TypeEffectiveness to get damage multiplier
        float mod = te.getMultiplier("Ice", target.getType());  // Get effectiveness multiplier based on types
        int dmg = static_cast<int>(attackPower * mod);  // Calculate final damage
        std::cout << name << " attacks with Frost Shard!\n";  // Print attack message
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
        float mod = te.getMultiplier("Ice", target.getType());  // Get effectiveness multiplier
        int dmg = static_cast<int>(attackPower * 2.0f * mod);  // Calculate double damage for ultimate
        std::cout << name << " uses Frost Nova!\n";  // Print ultimate attack message
        target.takeDamage(dmg);  // Apply damage to the target Pokemon
        markUltimateUsed();  // Mark that ultimate has been used
    }
};
