#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#include "Pokemon.h"
#include "TypeEffectiveness.h"

// GameManager.h
// Manages the 3v3 battle logic for the graphical SFML interface. No SFML here,
// so the battle rules can be tested on their own. The manager owns both teams.
class GameManager {
public:
    static const int TEAM_SIZE = 3;

private:
    std::vector<std::unique_ptr<Pokemon>> playerTeam;  // Player's team
    std::vector<std::unique_ptr<Pokemon>> cpuTeam;     // CPU's team
    int playerIndex = 0;               // Index of current active player pokemon
    int cpuIndex = 0;                  // Index of current active CPU pokemon
    bool playerUltimateUsed = false;   // Tracks if player used their ultimate move
    TypeEffectiveness typeChart;       // Type effectiveness chart for damage calculation
    std::mt19937 rng;                  // Random numbers for damage rolls

    static void checkTeam(const std::vector<std::unique_ptr<Pokemon>>& team, const char* who) {
        if (team.size() != TEAM_SIZE)
            throw std::invalid_argument(std::string(who) + " team must have exactly 3 pokemon");
        for (const auto& c : team)
            if (!c) throw std::invalid_argument(std::string(who) + " team has an empty slot");
    }

public:
    // Takes ownership of both teams. Throws std::invalid_argument unless each has exactly 3 pokemon.
    // `seed` makes the damage rolls repeatable (used by tests).
    GameManager(std::vector<std::unique_ptr<Pokemon>> player, std::vector<std::unique_ptr<Pokemon>> cpu,
                unsigned seed = std::random_device{}())
        : playerTeam(std::move(player)), cpuTeam(std::move(cpu)), rng(seed) {
        checkTeam(playerTeam, "Player");
        checkTeam(cpuTeam, "CPU");
    }

    // Checks if player still has pokemon remaining
    bool hasPlayerRemaining() const { return playerIndex < TEAM_SIZE; }

    // Checks if CPU still has pokemon remaining
    bool hasCpuRemaining() const { return cpuIndex < TEAM_SIZE; }

    // The active pokemon, or nullptr once that side has lost all three.
    Pokemon* getPlayerPokemon() { return hasPlayerRemaining() ? playerTeam[playerIndex].get() : nullptr; }
    Pokemon* getCpuPokemon() { return hasCpuRemaining() ? cpuTeam[cpuIndex].get() : nullptr; }

    // Player attacks the CPU pokemon (regular or ultimate attack). Does nothing once the battle is over.
    void playerAttack(bool useUltimate) {
        if (isBattleOver()) return;
        if (useUltimate && playerUltimateUsed) useUltimate = false;  // one ultimate per pokemon
        int base = getRandom(25, 40);  // Random base damage
        int dmg = useUltimate ? base * 2 : base;  // Double damage if ultimate
        float mult = typeChart.getMultiplier(getPlayerPokemon()->getType(), getCpuPokemon()->getType());
        getCpuPokemon()->takeDamage(static_cast<int>(dmg * mult));
        if (useUltimate) playerUltimateUsed = true;  // Mark ultimate as used
    }

    // CPU attacks the player pokemon (always regular attack). Does nothing once the battle is over.
    void cpuAttack() {
        if (isBattleOver()) return;
        int base = getRandom(25, 40);  // Random base damage
        float mult = typeChart.getMultiplier(getCpuPokemon()->getType(), getPlayerPokemon()->getType());
        getPlayerPokemon()->takeDamage(static_cast<int>(base * mult));
    }

    // Returns whether the player has used their ultimate with the current pokemon
    bool isPlayerUltimateUsed() const { return playerUltimateUsed; }

    // Move to the next player pokemon and reset ultimate usage flag
    void nextPlayer() {
        if (playerIndex < TEAM_SIZE) playerIndex++;
        playerUltimateUsed = false;
    }

    // Move to the next CPU pokemon
    void nextCpu() {
        if (cpuIndex < TEAM_SIZE) cpuIndex++;
    }

    // Checks if the current player pokemon has fainted (false once the team is out)
    bool isPlayerFainted() { return hasPlayerRemaining() && !getPlayerPokemon()->isAlive(); }

    // Checks if the current CPU pokemon has fainted (false once the team is out)
    bool isCpuFainted() { return hasCpuRemaining() && !getCpuPokemon()->isAlive(); }

    // Checks if battle is over (when either team has lost all 3 pokemon)
    bool isBattleOver() const { return !hasPlayerRemaining() || !hasCpuRemaining(); }

    // Returns the result of the battle as a string ("You Win!" or "You Lose!"), "" while it is running
    std::string getResult() const {
        if (!hasPlayerRemaining()) return "You Lose!";
        if (!hasCpuRemaining()) return "You Win!";
        return "";
    }

private:
    // Generates a random integer between min and max (inclusive)
    int getRandom(int min, int max) {
        return std::uniform_int_distribution<int>(min, max)(rng);
    }
};

#endif
