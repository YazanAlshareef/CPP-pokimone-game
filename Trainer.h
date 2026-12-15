#ifndef TRAINER_H
#define TRAINER_H

#include <iostream>
#include <vector>
#include <memory>
#include "Pokemon.h"
#include <fstream>

using namespace std;

// Trainer class represents a Pokemon Trainer with a team of Pokemon
class Trainer {
private:
    string name;                             // Trainer's name
    vector<shared_ptr<Pokemon>> team;       // Team of up to 3 Pokemon (shared pointers)

public:
    // Constructor to initialize trainer name
    Trainer(const string& name) : name(name) {}

    // Getter for trainer's name
    string getName() const {
        return name;
    }

    // Add a Pokemon to the team if team has less than 3 Pokemon
    void addPokemon(shared_ptr<Pokemon> pokemon) {
        if (!pokemon) return;  // Ignore an empty pointer
        if (team.size() < 3) {
            team.push_back(pokemon);
        } else {
            cout << "Team is full!" << endl; // Notify if team already full
        }
    }

    // Get the first alive Pokemon from the team as the active Pokemon
    shared_ptr<Pokemon> getActivePokemon() const {
        for (const auto& poke : team) {
            if (poke->isAlive()) {
                return poke;
            }
        }
        return nullptr; // No alive Pokemon found
    }

    // Check if the trainer has at least one alive Pokemon
    bool hasAlivePokemon() const {
        for (const auto& poke : team) {
            if (poke->isAlive()) {
                return true;
            }
        }
        return false;
    }

    // Placeholder for logic to switch to next available Pokemon (not implemented yet)
    void nextAvailablePokemon() {
        // Could implement forced switch or rotation here
    }

    // Display each Pokemon's name, type, and current HP; show if fainted
    void displayTeam() const {
        for (const auto& poke : team) {
            cout << poke->getName() << " [" << poke->getType() << "] - HP: "
                 << poke->getHP() << "/" << poke->getMaxHP();
            if (!poke->isAlive()) {
                cout << " (Fainted)";
            }
            cout << endl;
        }
    }

    // Save team info to file: name, type, current/max HP for each Pokemon
    // Returns false if the file could not be written.
    bool saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out) return false;
        for (const auto& poke : team) {
            out << poke->getName() << "," << poke->getType()
                << "," << poke->getHP() << "/" << poke->getMaxHP() << "\n";
        }
        out.close();
        return !out.fail();
    }
};

#endif
