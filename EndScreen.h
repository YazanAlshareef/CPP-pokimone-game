#ifndef END_SCREEN_H
#define END_SCREEN_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Assets.h"
#include "Effects.h"

// Function to display the end screen of the game with result message and play again button
// Returns true if the player wants to play again, false otherwise
bool showEndScreen(sf::RenderWindow& window, const std::string& result, sf::Font& font) {
    // Create the final message based on the game result
    std::string finalMessage;
    if (result == "You Win!") {
        finalMessage = "CONGRATULATIONS! \n" + result + "\nYou are an Element Master!";
    } else if (result == "You Lose!") {
        finalMessage = "BETTER LUCK NEXT TIME! \n" + result + "\nTrain harder and try again!";
    } else {
        finalMessage = result;  // For any other message
    }

    // Create SFML text object to display the result
    sf::Text resultText(finalMessage, font, 32);  // Slightly smaller font for multiline display
    resultText.setFillColor(sf::Color::White);  // White text
    resultText.setStyle(sf::Text::Bold);  // Bold text
    resultText.setOutlineThickness(2);  // Outline thickness
    resultText.setOutlineColor(sf::Color::Black);  // Black outline for better visibility

    // Center the result text within the window
    sf::FloatRect textRect = resultText.getLocalBounds();
    resultText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    resultText.setPosition(window.getSize().x / 2, window.getSize().y / 3);

    // Create "Play Again" button
    sf::RectangleShape playAgainButton(sf::Vector2f(200, 50));  // Size: 200x50
    playAgainButton.setPosition(window.getSize().x / 2 - 100, 300);  // Centered horizontally
    playAgainButton.setFillColor(sf::Color(100, 250, 100)); // Green button

    // Same night-sky background as the nickname screen, with drifting sparkles
    sf::Texture bgTexture;
    bgTexture.loadFromFile(NICKNAME_BG);
    sf::Sprite bgSprite(bgTexture);
    bgSprite.setScale((float)window.getSize().x / bgTexture.getSize().x,
                      (float)window.getSize().y / bgTexture.getSize().y);
    Sparkles sparkles(sf::Vector2f(window.getSize()), 60);
    sf::Clock clock;

    // Main display loop for end screen
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            // Handle window close event
            if (event.type == sf::Event::Closed) {
                window.close();
                return false; // Player closed the window
            }
            // Handle "Play Again" button click
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (playAgainButton.getGlobalBounds().contains((float)mousePos.x, (float)mousePos.y)) {
                    return true; // Player clicked "Play Again"
                }
            }
        }

        // Render the end screen
        sparkles.update(clock.restart().asSeconds());
        sf::Vector2i mouse = sf::Mouse::getPosition(window);
        window.clear(sf::Color::Black);
        window.draw(bgSprite);
        sparkles.draw(window);
        window.draw(resultText);         // Draw the final result text
        drawButton(window, playAgainButton.getGlobalBounds(), "Play Again", font, sf::Color(100, 250, 100),
                   playAgainButton.getGlobalBounds().contains((float)mouse.x, (float)mouse.y), 24);
        window.display();                // Display everything
    }
    return false;  // If window is closed, return false
}

#endif
