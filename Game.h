#ifndef GAME_H
#define GAME_H

#include <iostream>
#include "Trainer.h"


// Game.h
// Defines the Game class, which manages the main game loop and turns between trainers

class Game {
private:
    Trainer player;  // Player-controlled trainer
    Trainer enemy;   // CPU-controlled trainer
    bool eofReached = false;  // Input ended, so the game stops instead of looping forever

public:
    // Constructor to initialize player and enemy trainers by name
    Game(std::string playerName, std::string enemyName)
        : player(playerName), enemy(enemyName) {}

    // Handles a single turn for a trainer (attacker) against the defender
    void takeTurn(Trainer& attacker, Trainer& defender) {
        auto atkPoke = attacker.getActivePokemon();  // Get active Pokemon for attacker
        auto defPoke = defender.getActivePokemon();  // Get active Pokemon for defender

        // If attacker has no active Pokemon (fainted), skip turn
        if (!atkPoke || !defPoke) {
            return;  // One side has no pokemon left, so there is no turn to take
        }

        // Prompt player for action
        std::cout << "\n" << attacker.getName() << "'s Turn: " << atkPoke->getName() << std::endl;
        std::cout << "1. Attack\n2. Use Ultimate\nChoose: ";
        int choice = 1;
        if (!(std::cin >> choice)) {
            // Bad input or end of input: fall back to a basic attack and clear the error
            if (std::cin.eof()) {
                eofReached = true;
                return;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            choice = 1;
        }

        // If player chooses Ultimate and can use it, perform ultimate attack
        if (choice == 2 && atkPoke->canUseUltimate()) {
            atkPoke->useUltimate(*defPoke);
        } else {  // Otherwise, perform regular attack
            atkPoke->attack(*defPoke);
        }

        // If defender's Pokemon has fainted, announce and switch to next
        if (defPoke->isFainted()) {
            std::cout << defPoke->getName() << " has fainted!\n";
            defender.nextAvailablePokemon();  // Placeholder: can expand to auto-switch logic
        }
    }

    // Starts the main game loop, alternating turns until one trainer is out of Pokemon
    void start() {
        while (!eofReached && player.hasAlivePokemon() && enemy.hasAlivePokemon()) {
            player.displayTeam();  // Show player's team
            enemy.displayTeam();   // Show enemy's team
            takeTurn(player, enemy);  // Player's turn
            if (eofReached || !enemy.hasAlivePokemon()) break;  // End loop if enemy is out or input ended
            takeTurn(enemy, player);  // Enemy's turn
        }

        if (eofReached) {
            std::cout << "\nInput ended. Game stopped.\n";
            return;
        }
        // Print final game result
        std::cout << "\n==== GAME OVER ====\n";
        if (player.hasAlivePokemon())
            std::cout << player.getName() << " wins!\n";
        else
            std::cout << enemy.getName() << " wins!\n";

        // Save player's final team state to file
        if (!player.saveToFile("player_team.txt"))
            std::cerr << "Could not save player_team.txt\n";
    }

    // Accessor methods to get player and enemy trainers
    Trainer& getPlayer() { return player; }
    Trainer& getEnemy() { return enemy; }
};

#endif
