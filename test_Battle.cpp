// Tests for the battle rules (GameManager), the creature factory and name
// cleaning, and the type chart. No SFML needed.
#include <iostream>
#include <memory>
#include <vector>
#include "CreatureFactory.h"
#include "GameManager.h"

static int failures = 0;
#define CHECK(cond)                                                                    \
    do {                                                                               \
        if (!(cond)) {                                                                 \
            std::cerr << "FAIL line " << __LINE__ << ": " #cond << std::endl;          \
            ++failures;                                                                \
        }                                                                              \
    } while (0)

static std::vector<std::unique_ptr<Creature>> team(const char* a, const char* b, const char* c) {
    std::vector<std::unique_ptr<Creature>> t;
    t.push_back(makeCreature(a, "A"));
    t.push_back(makeCreature(b, "B"));
    t.push_back(makeCreature(c, "C"));
    return t;
}

static void testFactory() {
    const char* types[] = {"Fire", "Water", "Earth", "Electric", "Air", "Cyberpunk",
                           "Shadow", "Magic", "Ice", "Scorpion", "Tsunami", "Lava"};
    for (const char* t : types) {
        auto c = makeCreature(t, "x");
        CHECK(c != nullptr);
        if (c) CHECK(c->getType() == t);  // every type reports the name the type chart uses
    }
    CHECK(makeCreature("fire", "x") != nullptr);   // case does not matter
    CHECK(makeCreature("Grass", "x") == nullptr);  // unknown type
    CHECK(makeCreature("", "x") == nullptr);
}

static void testCleanName() {
    CHECK(cleanName("  Rex  ") == "Rex");
    CHECK(cleanName("") == "Unnamed");
    CHECK(cleanName("   ") == "Unnamed");
    CHECK(cleanName("a\nb\tc\x01") == "abc");
    CHECK(cleanName("caf\xC3\xA9") == "caf");  // non-ASCII bytes dropped
    CHECK(cleanName(std::string(500, 'z')).size() == MAX_NAME_LENGTH);
    CHECK(makeCreature("Fire", std::string(500, 'z'))->getName().size() == MAX_NAME_LENGTH);
}

static void testTeamValidation() {
    bool threw = false;
    try {
        std::vector<std::unique_ptr<Creature>> two;
        two.push_back(makeCreature("Fire", "a"));
        two.push_back(makeCreature("Fire", "b"));
        GameManager g(std::move(two), team("Fire", "Water", "Air"));
    } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw);

    threw = false;
    try {
        std::vector<std::unique_ptr<Creature>> holes = team("Fire", "Water", "Air");
        holes[1].reset();
        GameManager g(std::move(holes), team("Fire", "Water", "Air"));
    } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw);
}

// Damage is 25..40 before the type multiplier, and ultimate doubles it.
static void testDamageRanges() {
    GameManager g(team("Air", "Air", "Air"), team("Shadow", "Shadow", "Shadow"), 42);
    for (int i = 0; i < 200; ++i) {
        Creature* cpu = g.getCpuCreature();
        cpu->heal(1000);
        int before = cpu->getHP();
        g.playerAttack(false);
        int dmg = before - cpu->getHP();
        CHECK(dmg >= 25 * 1 && dmg <= 40 * 1);  // Air vs Shadow has no multiplier: 1.0
    }
    Creature* cpu = g.getCpuCreature();
    cpu->heal(1000);
    int before = cpu->getHP();
    g.playerAttack(true);
    int dmg = before - cpu->getHP();
    CHECK(dmg >= 50 && dmg <= 80);
    CHECK(g.isPlayerUltimateUsed());

    // A second "ultimate" with the same creature is just a normal attack
    cpu->heal(1000);
    before = cpu->getHP();
    g.playerAttack(true);
    CHECK(before - cpu->getHP() <= 40);
    g.nextPlayer();
    CHECK(!g.isPlayerUltimateUsed());
}

static void testTypeMultiplierApplied() {
    // Fire hits Ice at 1.5x: damage 37..60
    GameManager g(team("Fire", "Fire", "Fire"), team("Ice", "Ice", "Ice"), 7);
    for (int i = 0; i < 100; ++i) {
        Creature* cpu = g.getCpuCreature();
        cpu->heal(1000);
        int before = cpu->getHP();
        g.playerAttack(false);
        int dmg = before - cpu->getHP();
        CHECK(dmg >= 37 && dmg <= 60);
    }
    // Lava and Tsunami now use their own rows of the chart
    TypeEffectiveness te;
    CHECK(te.getMultiplier("Lava", "Ice") > 1.5f);
    CHECK(makeCreature("Lava", "l")->getType() == "Lava");
    CHECK(te.getMultiplier("Nonexistent", "Fire") == 1.0f);
}

// Play whole battles with different seeds: they always end, never go out of
// range, and the result matches who ran out of creatures first.
static void testFullBattlesTerminate() {
    for (unsigned seed = 1; seed <= 300; ++seed) {
        GameManager g(team("Fire", "Water", "Earth"), team("Fire", "Water", "Electric"), seed);
        int turns = 0;
        while (!g.isBattleOver()) {
            CHECK(g.getPlayerCreature() != nullptr && g.getCpuCreature() != nullptr);
            g.playerAttack(turns % 3 == 0);
            if (g.isCpuFainted()) g.nextCpu();
            if (!g.isBattleOver()) {
                g.cpuAttack();
                if (g.isPlayerFainted()) g.nextPlayer();
            }
            if (++turns > 1000) { CHECK(false); break; }
        }
        std::string r = g.getResult();
        CHECK(r == "You Win!" || r == "You Lose!");
        CHECK((r == "You Win!") == !g.hasCpuRemaining());
    }
}

static void testAfterBattleIsSafe() {
    GameManager g(team("Fire", "Fire", "Fire"), team("Air", "Air", "Air"), 3);
    CHECK(g.getResult().empty());
    CHECK(!g.isBattleOver());
    for (int i = 0; i < 10; ++i) g.nextCpu();  // extra calls must not run past the end
    CHECK(g.isBattleOver());
    CHECK(g.getResult() == "You Win!");
    CHECK(g.getCpuCreature() == nullptr);
    CHECK(!g.isCpuFainted());
    g.playerAttack(false);  // no effect, no crash
    g.cpuAttack();
    for (int i = 0; i < 10; ++i) g.nextPlayer();
    CHECK(g.getPlayerCreature() == nullptr);
    CHECK(g.getResult() == "You Lose!");  // losing is checked first, like before
}

static void testLoseScreenResult() {
    // The player's three creatures all faint: the result is the one the end screen shows as "BETTER LUCK NEXT TIME!"
    GameManager g(team("Air", "Air", "Air"), team("Air", "Air", "Air"), 5);
    for (int i = 0; i < 3; ++i) {
        g.getPlayerCreature()->takeDamage(10000);
        CHECK(g.isPlayerFainted());
        g.nextPlayer();
    }
    CHECK(g.isBattleOver());
    CHECK(g.getResult() == "You Lose!");
}

int main() {
    testFactory();
    testCleanName();
    testTeamValidation();
    testDamageRanges();
    testTypeMultiplierApplied();
    testFullBattlesTerminate();
    testAfterBattleIsSafe();
    testLoseScreenResult();
    if (failures) {
        std::cerr << failures << " check(s) failed" << std::endl;
        return 1;
    }
    std::cout << "Battle tests passed." << std::endl;
    return 0;
}
