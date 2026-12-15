#include <cassert>
#include <iostream>
#include <sstream>
#include "Game.h"
#include "Trainer.h"
#include "FireType.h"
#include "WaterType.h"
#include "EarthType.h"

// Test adding Pokemon to a Trainer and getting the active Pokemon
void testTrainerAddAndGet() {
    Trainer t("Sam"); // Create a Trainer named Sam
    t.addPokemon(std::make_shared<FireType>("Sparky")); // Add Fire-type Pokemon
    t.addPokemon(std::make_shared<WaterType>("Bubbles"));  // Add Water-type Pokemon
    t.addPokemon(std::make_shared<EarthType>("Pebble")); // Add Earth-type Pokemon

    assert(t.hasAlivePokemon()); // Assert trainer has at least one alive Pokemon
    assert(t.getActivePokemon()->isAlive()); // Assert active Pokemon is alive
}

// Test Pokemon fainting mechanics
void testPokemonFainting() {
    FireType f("FireMon");   // Create Fire-type Pokemon
    EarthType e("EarthMon"); // Create Earth-type Pokemon

    // Fire attacks Earth until Earth faints
    while (e.isAlive()) {
        f.attack(e); // Perform attack
    }

    assert(!e.isAlive()); // Assert Earth-type Pokemon has fainted
}

// The console game must end, not loop forever, when input runs out or is garbage
void testGameSurvivesBadInput() {
    std::streambuf* old = std::cin.rdbuf();
    {
        std::istringstream empty("");              // end of input straight away
        std::cin.rdbuf(empty.rdbuf());
        Game g("P", "E");
        g.getPlayer().addPokemon(std::make_shared<FireType>("a"));
        g.getEnemy().addPokemon(std::make_shared<WaterType>("b"));
        g.start();                                  // must return
        std::cin.clear();
    }
    {
        std::istringstream junk("abc\nxyz\n");     // not numbers, then end of input
        std::cin.rdbuf(junk.rdbuf());
        Game g("P", "E");
        g.getPlayer().addPokemon(std::make_shared<FireType>("a"));
        g.getEnemy().addPokemon(std::make_shared<WaterType>("b"));
        g.start();
        std::cin.clear();
    }
    {
        Trainer none("Nobody");                     // a trainer with no pokemon: no crash
        Trainer other("Other");
        other.addPokemon(std::make_shared<FireType>("a"));
        other.addPokemon(nullptr);                 // empty pointer ignored
        assert(other.getActivePokemon() != nullptr);
        assert(none.getActivePokemon() == nullptr && !none.hasAlivePokemon());
    }
    std::cin.rdbuf(old);
}

int main() {
    std::cout << "=== Running test_Game.cpp ===" << std::endl;

    testTrainerAddAndGet(); // Run add/get test
    std::cout << "✅ testTrainerAddAndGet passed!" << std::endl;

    testPokemonFainting();  // Run fainting test
    std::cout << "✅ testPokemonFainting passed!" << std::endl;

    testGameSurvivesBadInput();
    std::cout << "✅ testGameSurvivesBadInput passed!" << std::endl;

    std::cout << "All Game tests passed!" << std::endl;
    return 0;
}
