#ifndef POKEMON_SELECTION_SCREEN_H
#define POKEMON_SELECTION_SCREEN_H

#include <SFML/Graphics.hpp>
#include "Assets.h"
#include "Effects.h"
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// Function to select 3 Pokemon types by clicking text buttons
std::vector<std::string> selectPokemon(sf::RenderWindow& window, sf::Font& font) {
    // Load background image for selection screen
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile(SELECTION_BG)) {
        std::cerr << "Failed to load " << SELECTION_BG << std::endl;
    }
    sf::Sprite bgSprite(bgTexture);
    bgSprite.setScale(
        (float)window.getSize().x / bgTexture.getSize().x,
        (float)window.getSize().y / bgTexture.getSize().y
    );

    // Pokemon types (including Tsunami and Lava)
    std::vector<std::string> types = {
        "Fire", "Water", "Earth", "Electric", "Air",
        "Cyberpunk", "Shadow", "Magic", "Ice", "Scorpion",
        "Tsunami", "Lava"
    };

    // Create text objects for each type
    std::vector<sf::Text> typeTexts;
    for (std::size_t i = 0; i < types.size(); ++i) {
        sf::Text text(types[i], font, 28);  // Increased font size for clarity
        text.setFillColor(sf::Color(20, 20, 20));  // Dark gray text
        text.setStyle(sf::Text::Bold);  // Bold for visibility
        text.setPosition(100 + (i % 3) * 200, 100 + (i / 3) * 60);  // 3 columns layout
        typeTexts.push_back(text);
    }

    std::vector<std::string> chosen;  // Stores selected Pokemon types

    // Continue button setup
    sf::RectangleShape continueButton(sf::Vector2f(200, 50));
    continueButton.setFillColor(sf::Color(100, 250, 100)); // Green color
    continueButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y - 80);


    Sparkles sparkles(sf::Vector2f(window.getSize()), 40, sf::Color(170, 240, 255));
    sf::Clock clock;

    // Main input loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return {}; // Exit if window closed
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                // Check if player clicked on a Pokemon type
                for (std::size_t i = 0; i < typeTexts.size(); ++i) {
                    if (typeTexts[i].getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                        // If already chosen, deselect it
                        auto it = std::find(chosen.begin(), chosen.end(), types[i]);
                        if (it != chosen.end()) {
                            chosen.erase(it);
                            typeTexts[i].setFillColor(sf::Color(20, 20, 20));  // Reset color
                        } else if (chosen.size() < 3) {
                            // If less than 3, add to chosen
                            chosen.push_back(types[i]);
                            typeTexts[i].setFillColor(sf::Color(20, 20, 20));  // Selected boxes are tinted below
                        }
                    }
                }

                // Check if player clicked Continue button (only if 3 chosen)
                if (chosen.size() == 3 && continueButton.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    window.close();
                    return chosen; // Return chosen Pokemon types
                }
            }
        }

        // Rendering phase
        sparkles.update(clock.restart().asSeconds());
        sf::Vector2i mouse = sf::Mouse::getPosition(window);
        window.clear(sf::Color::White);

        // Draw background first
        window.draw(bgSprite);
        sparkles.draw(window);

        // Draw Pokemon type options with semi-transparent box behind text
        for (std::size_t i = 0; i < typeTexts.size(); ++i) {
            const sf::Text& text = typeTexts[i];
            sf::FloatRect textBounds = text.getGlobalBounds();
            bool picked = std::find(chosen.begin(), chosen.end(), types[i]) != chosen.end();
            bool hovered = textBounds.contains((float)mouse.x, (float)mouse.y);
            sf::RectangleShape box(sf::Vector2f(textBounds.width + 12, textBounds.height + 12));
            box.setPosition(text.getPosition().x - 6, text.getPosition().y - 6);
            sf::Color fill = picked ? typeColor(types[i]) : sf::Color(255, 255, 255, hovered ? 245 : 200);
            if (picked) fill.a = 235;
            box.setFillColor(fill);  // Chosen types take their type colour
            box.setOutlineThickness(picked || hovered ? 3.f : 0.f);
            box.setOutlineColor(sf::Color(255, 255, 255, 230));
            window.draw(box);
            window.draw(text);
        }

        // Draw Continue button if player has chosen 3 Pokemon
        if (chosen.size() == 3) {
            drawButton(window, continueButton.getGlobalBounds(), "Continue", font, sf::Color(100, 250, 100),
                       continueButton.getGlobalBounds().contains((float)mouse.x, (float)mouse.y), 24);
        }

        window.display(); // Update display
    }

    return {}; // Window closed unexpectedly → return empty
}

#endif
