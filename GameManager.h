#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#include "Creature.h"
#include "TypeEffectiveness.h"

// GameManager.h
// Manages the 3v3 battle logic for the graphical SFML interface. No SFML here,
// so the battle rules can be tested on their own. The manager owns both teams.
class GameManager {
public:
    static const int TEAM_SIZE = 3;

private:
    std::vector<std::unique_ptr<Creature>> playerTeam;  // Player's team
    std::vector<std::unique_ptr<Creature>> cpuTeam;     // CPU's team
    int playerIndex = 0;               // Index of current active player creature
    int cpuIndex = 0;                  // Index of current active CPU creature
    bool playerUltimateUsed = false;   // Tracks if player used their ultimate move
    TypeEffectiveness typeChart;       // Type effectiveness chart for damage calculation
    std::mt19937 rng;                  // Random numbers for damage rolls

    static void checkTeam(const std::vector<std::unique_ptr<Creature>>& team, const char* who) {
        if (team.size() != TEAM_SIZE)
            throw std::invalid_argument(std::string(who) + " team must have exactly 3 creatures");
        for (const auto& c : team)
            if (!c) throw std::invalid_argument(std::string(who) + " team has an empty slot");
    }

public:
    // Takes ownership of both teams. Throws std::invalid_argument unless each has exactly 3 creatures.
    // `seed` makes the damage rolls repeatable (used by tests).
    GameManager(std::vector<std::unique_ptr<Creature>> player, std::vector<std::unique_ptr<Creature>> cpu,
                unsigned seed = std::random_device{}())
        : playerTeam(std::move(player)), cpuTeam(std::move(cpu)), rng(seed) {
        checkTeam(playerTeam, "Player");
        checkTeam(cpuTeam, "CPU");
    }

    // Checks if player still has creatures remaining
    bool hasPlayerRemaining() const { return playerIndex < TEAM_SIZE; }

    // Checks if CPU still has creatures remaining
    bool hasCpuRemaining() const { return cpuIndex < TEAM_SIZE; }

    // The active creatures, or nullptr once that side has lost all three.
    Creature* getPlayerCreature() { return hasPlayerRemaining() ? playerTeam[playerIndex].get() : nullptr; }
    Creature* getCpuCreature() { return hasCpuRemaining() ? cpuTeam[cpuIndex].get() : nullptr; }

    // Player attacks the CPU creature (regular or ultimate attack). Does nothing once the battle is over.
    void playerAttack(bool useUltimate) {
        if (isBattleOver()) return;
        if (useUltimate && playerUltimateUsed) useUltimate = false;  // one ultimate per creature
        int base = getRandom(25, 40);  // Random base damage
        int dmg = useUltimate ? base * 2 : base;  // Double damage if ultimate
        float mult = typeChart.getMultiplier(getPlayerCreature()->getType(), getCpuCreature()->getType());
        getCpuCreature()->takeDamage(static_cast<int>(dmg * mult));
        if (useUltimate) playerUltimateUsed = true;  // Mark ultimate as used
    }

    // CPU attacks the player creature (always regular attack). Does nothing once the battle is over.
    void cpuAttack() {
        if (isBattleOver()) return;
        int base = getRandom(25, 40);  // Random base damage
        float mult = typeChart.getMultiplier(getCpuCreature()->getType(), getPlayerCreature()->getType());
        getPlayerCreature()->takeDamage(static_cast<int>(base * mult));
    }

    // Returns whether the player has used their ultimate with the current creature
    bool isPlayerUltimateUsed() const { return playerUltimateUsed; }

    // Move to the next player creature and reset ultimate usage flag
    void nextPlayer() {
        if (playerIndex < TEAM_SIZE) playerIndex++;
        playerUltimateUsed = false;
    }

    // Move to the next CPU creature
    void nextCpu() {
        if (cpuIndex < TEAM_SIZE) cpuIndex++;
    }

    // Checks if the current player creature has fainted (false once the team is out)
    bool isPlayerFainted() { return hasPlayerRemaining() && !getPlayerCreature()->isAlive(); }

    // Checks if the current CPU creature has fainted (false once the team is out)
    bool isCpuFainted() { return hasCpuRemaining() && !getCpuCreature()->isAlive(); }

    // Checks if battle is over (when either team has lost all 3 creatures)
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
