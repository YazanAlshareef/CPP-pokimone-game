#include "Creature.h"
#include "TypeEffectiveness.h"

// CyberpunkType.h
// Defines the CyberpunkType Creature class, which inherits from the abstract base class "Creature".

class CyberpunkType : public Creature {
public:
    // Constructor to initialize CyberpunkType Creature with specific name, HP, and attack power
    CyberpunkType(string n) : Creature(n, 105, 23) {}

    // Returns the Creature type as a string ("Cyberpunk")
    string getType() const override { return "Cyberpunk"; }

    // Returns the passive ability of the CyberpunkType Creature
    string getPassive() const override { return "Random stat boost each turn"; }

    // Performs a regular attack on the target Creature
    void attack(Creature& target) override {
        TypeEffectiveness te;  // Create an instance of TypeEffectiveness to get damage multiplier
        float mod = te.getMultiplier("Cyberpunk", target.getType());  // Get effectiveness multiplier based on types
        int dmg = static_cast<int>(attackPower * mod);  // Calculate final damage
        cout << name << " attacks with Data Surge!\n";  // Print attack message
        target.takeDamage(dmg);  // Apply damage to the target Creature
        cout << "It dealt " << dmg << " damage.\n";  // Print damage dealt
    }

    // Uses the ultimate attack, which deals double damage
    void useUltimate(Creature& target) override {
        if (!canUseUltimate()) {  // Check if ultimate has already been used
            cout << name << " has already used their ultimate!\n";  // Notify user
            return;
        }
        TypeEffectiveness te;  // Create an instance of TypeEffectiveness
        float mod = te.getMultiplier("Cyberpunk", target.getType());  // Get effectiveness multiplier
        int dmg = static_cast<int>(attackPower * 2.0f * mod);  // Calculate double damage for ultimate
        cout << name << " uses Hack Storm!\n";  // Print ultimate attack message
        target.takeDamage(dmg);  // Apply damage to the target Creature
        markUltimateUsed();  // Mark that ultimate has been used
    }
};
