#include <cassert>
#include <iostream>
#include <sstream>
#include "Game.h"
#include "Trainer.h"
#include "FireType.h"
#include "WaterType.h"
#include "EarthType.h"

// Test adding Creature to a Trainer and getting the active Creature
void testTrainerAddAndGet() {
    Trainer t("Sam"); // Create a Trainer named Sam
    t.addCreature(std::make_shared<FireType>("Sparky")); // Add Fire-type Creature
    t.addCreature(std::make_shared<WaterType>("Bubbles"));  // Add Water-type Creature
    t.addCreature(std::make_shared<EarthType>("Pebble")); // Add Earth-type Creature

    assert(t.hasAliveCreature()); // Assert trainer has at least one alive Creature
    assert(t.getActiveCreature()->isAlive()); // Assert active Creature is alive
}

// Test Creature fainting mechanics
void testCreatureFainting() {
    FireType f("FireMon");   // Create Fire-type Creature
    EarthType e("EarthMon"); // Create Earth-type Creature

    // Fire attacks Earth until Earth faints
    while (e.isAlive()) {
        f.attack(e); // Perform attack
    }

    assert(!e.isAlive()); // Assert Earth-type Creature has fainted
}

// The console game must end, not loop forever, when input runs out or is garbage
void testGameSurvivesBadInput() {
    std::streambuf* old = std::cin.rdbuf();
    {
        std::istringstream empty("");              // end of input straight away
        std::cin.rdbuf(empty.rdbuf());
        Game g("P", "E");
        g.getPlayer().addCreature(std::make_shared<FireType>("a"));
        g.getEnemy().addCreature(std::make_shared<WaterType>("b"));
        g.start();                                  // must return
        std::cin.clear();
    }
    {
        std::istringstream junk("abc\nxyz\n");     // not numbers, then end of input
        std::cin.rdbuf(junk.rdbuf());
        Game g("P", "E");
        g.getPlayer().addCreature(std::make_shared<FireType>("a"));
        g.getEnemy().addCreature(std::make_shared<WaterType>("b"));
        g.start();
        std::cin.clear();
    }
    {
        Trainer none("Nobody");                     // a trainer with no creatures: no crash
        Trainer other("Other");
        other.addCreature(std::make_shared<FireType>("a"));
        other.addCreature(nullptr);                 // empty pointer ignored
        assert(other.getActiveCreature() != nullptr);
        assert(none.getActiveCreature() == nullptr && !none.hasAliveCreature());
    }
    std::cin.rdbuf(old);
}

int main() {
    std::cout << "=== Running test_Game.cpp ===" << std::endl;

    testTrainerAddAndGet(); // Run add/get test
    std::cout << "✅ testTrainerAddAndGet passed!" << std::endl;

    testCreatureFainting();  // Run fainting test
    std::cout << "✅ testCreatureFainting passed!" << std::endl;

    testGameSurvivesBadInput();
    std::cout << "✅ testGameSurvivesBadInput passed!" << std::endl;

    std::cout << "All Game tests passed!" << std::endl;
    return 0;
}
