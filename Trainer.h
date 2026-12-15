#ifndef TRAINER_H
#define TRAINER_H

#include <iostream>
#include <vector>
#include <memory>
#include "Creature.h"
#include <fstream>

using namespace std;

// Trainer class represents a Creature Trainer with a team of Creature
class Trainer {
private:
    string name;                             // Trainer's name
    vector<shared_ptr<Creature>> team;       // Team of up to 3 Creature (shared pointers)

public:
    // Constructor to initialize trainer name
    Trainer(const string& name) : name(name) {}

    // Getter for trainer's name
    string getName() const {
        return name;
    }

    // Add a Creature to the team if team has less than 3 Creature
    void addCreature(shared_ptr<Creature> creature) {
        if (!creature) return;  // Ignore an empty pointer
        if (team.size() < 3) {
            team.push_back(creature);
        } else {
            cout << "Team is full!" << endl; // Notify if team already full
        }
    }

    // Get the first alive Creature from the team as the active Creature
    shared_ptr<Creature> getActiveCreature() const {
        for (const auto& poke : team) {
            if (poke->isAlive()) {
                return poke;
            }
        }
        return nullptr; // No alive Creature found
    }

    // Check if the trainer has at least one alive Creature
    bool hasAliveCreature() const {
        for (const auto& poke : team) {
            if (poke->isAlive()) {
                return true;
            }
        }
        return false;
    }

    // Placeholder for logic to switch to next available Creature (not implemented yet)
    void nextAvailableCreature() {
        // Could implement forced switch or rotation here
    }

    // Display each Creature's name, type, and current HP; show if fainted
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

    // Save team info to file: name, type, current/max HP for each Creature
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
