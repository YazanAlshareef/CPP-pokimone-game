#ifndef WELCOME_SCREEN_H
#define WELCOME_SCREEN_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include "Assets.h"
#include "Effects.h"

// Function to show the welcome screen with a background and a Continue button
void showWelcomeScreen(sf::RenderWindow& window) {
    // Load background image texture
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile(WELCOME_BG)) {
        std::cout << "Failed to load " << WELCOME_BG << std::endl;
        return; // Exit if background fails to load
    }
    sf::Sprite bgSprite(bgTexture);
    // Scale background to fit the window size
    bgSprite.setScale(
        (float)window.getSize().x / bgTexture.getSize().x,
        (float)window.getSize().y / bgTexture.getSize().y
    );

    // Load font for button text
    sf::Font font;
    if (!font.loadFromFile(FONT_PATH)) {
        std::cout << "Failed to load assets/LiberationSans-Regular.ttf" << std::endl;
        return; // Exit if font fails to load
    }

    // Continue button area; drawn with drawButton so it lights up under the mouse
    sf::RectangleShape continueButton(sf::Vector2f(200, 50));
    continueButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y - 80);

    Sparkles sparkles(sf::Vector2f(window.getSize()), 50);
    sf::Clock clock;


    // Main loop to keep the window open until Continue is clicked or window closed
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close(); // Close window if user requests

            // Detect mouse click on Continue button
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (continueButton.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    return;  // Exit welcome screen function on Continue click
                }
            }
        }

        sparkles.update(clock.restart().asSeconds());
        sf::Vector2i mouse = sf::Mouse::getPosition(window);

        window.clear();               // Clear the window for new frame
        window.draw(bgSprite);        // Draw the background image
        sparkles.draw(window);
        drawButton(window, continueButton.getGlobalBounds(), "Continue", font, sf::Color(255, 214, 140),
                   continueButton.getGlobalBounds().contains((float)mouse.x, (float)mouse.y), 24);
        window.display();             // Display everything on the screen
    }
}

#endif
