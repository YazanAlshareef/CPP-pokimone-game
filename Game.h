#ifndef GAME_H
#define GAME_H

#include <iostream>
#include "Trainer.h"

using namespace std;

// Game.h
// Defines the Game class, which manages the main game loop and turns between trainers

class Game {
private:
    Trainer player;  // Player-controlled trainer
    Trainer enemy;   // CPU-controlled trainer
    bool eofReached = false;  // Input ended, so the game stops instead of looping forever

public:
    // Constructor to initialize player and enemy trainers by name
    Game(string playerName, string enemyName)
        : player(playerName), enemy(enemyName) {}

    // Handles a single turn for a trainer (attacker) against the defender
    void takeTurn(Trainer& attacker, Trainer& defender) {
        auto atkPoke = attacker.getActiveCreature();  // Get active Creature for attacker
        auto defPoke = defender.getActiveCreature();  // Get active Creature for defender

        // If attacker has no active Creature (fainted), skip turn
        if (!atkPoke || !defPoke) {
            return;  // One side has no creature left, so there is no turn to take
        }

        // Prompt player for action
        cout << "\n" << attacker.getName() << "'s Turn: " << atkPoke->getName() << endl;
        cout << "1. Attack\n2. Use Ultimate\nChoose: ";
        int choice = 1;
        if (!(cin >> choice)) {
            // Bad input or end of input: fall back to a basic attack and clear the error
            if (cin.eof()) {
                eofReached = true;
                return;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 1;
        }

        // If player chooses Ultimate and can use it, perform ultimate attack
        if (choice == 2 && atkPoke->canUseUltimate()) {
            atkPoke->useUltimate(*defPoke);
        } else {  // Otherwise, perform regular attack
            atkPoke->attack(*defPoke);
        }

        // If defender's Creature has fainted, announce and switch to next
        if (defPoke->isFainted()) {
            cout << defPoke->getName() << " has fainted!\n";
            defender.nextAvailableCreature();  // Placeholder: can expand to auto-switch logic
        }
    }

    // Starts the main game loop, alternating turns until one trainer is out of Creature
    void start() {
        while (!eofReached && player.hasAliveCreature() && enemy.hasAliveCreature()) {
            player.displayTeam();  // Show player's team
            enemy.displayTeam();   // Show enemy's team
            takeTurn(player, enemy);  // Player's turn
            if (eofReached || !enemy.hasAliveCreature()) break;  // End loop if enemy is out or input ended
            takeTurn(enemy, player);  // Enemy's turn
        }

        if (eofReached) {
            cout << "\nInput ended. Game stopped.\n";
            return;
        }
        // Print final game result
        cout << "\n==== GAME OVER ====\n";
        if (player.hasAliveCreature())
            cout << player.getName() << " wins!\n";
        else
            cout << enemy.getName() << " wins!\n";

        // Save player's final team state to file
        if (!player.saveToFile("player_team.txt"))
            cerr << "Could not save player_team.txt\n";
    }

    // Accessor methods to get player and enemy trainers
    Trainer& getPlayer() { return player; }
    Trainer& getEnemy() { return enemy; }
};

#endif
