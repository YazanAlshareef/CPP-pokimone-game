#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm> // for std::transform

// Custom screens and classes
#include "Assets.h"
#include "WelcomeScreen.h"
#include "InputScreens.h"
#include "PokemonSelectionScreen.h"
#include "NicknameScreen.h"
#include "GameManager.h"
#include "EndScreen.h"
#include "Anim.h"
#include "Effects.h"

// Pokémon types
#include "FireType.h"
#include "WaterType.h"
#include "EarthType.h"
#include "ElectricType.h"
#include "AirType.h"
#include "CyberpunkType.h"
#include "ShadowType.h"
#include "MagicType.h"
#include "IceType.h"
#include "ScorpionType.h"
#include "TsunamiWaterType.h"
#include "LavaType.h"

// Everything the battle screen draws, so an attack animation can redraw the
// same scene frame after frame with small changes on top.
struct Scene
{
    sf::Vector2f playerBase{150, 250}, cpuBase{500, 250}; // top-left of each sprite
    sf::Vector2f playerOffset, cpuOffset;                 // lunge and shake
    sf::Color playerTint = sf::Color::White, cpuTint = sf::Color::White;
    sf::Color playerFrame = sf::Color::White, cpuFrame = sf::Color::White; // type colours
    float time = 0.f;                                    // seconds, drives the idle bob
    float shownPlayerHp = 0.f, shownCpuHp = 0.f;         // drain smoothly toward the real HP
    std::string playerLabel, cpuLabel, scoreText;
    int playerHp = 0, cpuHp = 0, playerMaxHp = 100, cpuMaxHp = 100;
    bool showUltimate = true;
    std::vector<std::string> log;

    // Move the shown HP toward the real HP. Snaps when a new creature comes in.
    void update(float dt)
    {
        time += dt;
        shownPlayerHp = anim::approach(shownPlayerHp, (float)playerHp, 70.f, dt);
        shownCpuHp = anim::approach(shownCpuHp, (float)cpuHp, 70.f, dt);
    }
};

static const sf::FloatRect ATTACK_BTN(50, 450, 150, 50);
static const sf::FloatRect ULT_BTN(250, 450, 150, 50);

void drawOutlinedText(sf::RenderWindow &window, sf::Font &font, const std::string &s, unsigned size, float x, float y)
{
    sf::Text t(s, font, size);
    t.setPosition(x, y);
    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Bold);
    t.setOutlineThickness(2);
    t.setOutlineColor(sf::Color::Black);
    window.draw(t);
}

// One side of the arena: a glow under the creature, a framed picture, and a
// slow up-and-down bob. The pad in the background stays put.
void drawCreature(sf::RenderWindow &window, sf::Sprite &sprite, sf::Vector2f base, sf::Vector2f offset,
                  sf::Color tint, sf::Color frameColor, float time, float phase)
{
    float bob = anim::bob(time + phase, 4.f, 2.2f);
    sf::Vector2f pos(base.x + offset.x, base.y + offset.y + bob);
    sf::FloatRect size = sprite.getGlobalBounds();

    sf::CircleShape glow(size.width * 0.75f);
    glow.setOrigin(glow.getRadius(), glow.getRadius());
    glow.setScale(1.f, 0.28f);
    glow.setPosition(base.x + size.width / 2.f, base.y + size.height + 24.f);
    frameColor.a = 90;
    glow.setFillColor(frameColor);
    window.draw(glow);

    sf::RectangleShape frame(sf::Vector2f(size.width + 8, size.height + 8));
    frame.setPosition(pos.x - 4, pos.y - 4);
    frameColor.a = 255;
    frame.setFillColor(frameColor);
    window.draw(frame);

    sprite.setPosition(pos);
    sprite.setColor(tint);
    window.draw(sprite);
}

void drawScene(sf::RenderWindow &window, sf::Font &font, sf::Sprite &bg, sf::Sprite &playerSprite,
               sf::Sprite &cpuSprite, const Scene &s)
{
    window.draw(bg);
    drawCreature(window, playerSprite, s.playerBase, s.playerOffset, s.playerTint, s.playerFrame, s.time, 0.f);
    drawCreature(window, cpuSprite, s.cpuBase, s.cpuOffset, s.cpuTint, s.cpuFrame, s.time, 1.1f);

    // Names, health bars and HP numbers
    drawOutlinedText(window, font, s.playerLabel, 26, 50, 38);
    drawOutlinedText(window, font, s.cpuLabel, 26, 450, 38);
    drawHpBar(window, 50, 102, 200, 18, s.shownPlayerHp, s.playerMaxHp);
    drawHpBar(window, 550, 102, 200, 18, s.shownCpuHp, s.cpuMaxHp);
    drawOutlinedText(window, font, std::to_string(s.playerHp) + "/" + std::to_string(s.playerMaxHp), 16, 50, 79);
    drawOutlinedText(window, font, std::to_string(s.cpuHp) + "/" + std::to_string(s.cpuMaxHp), 16, 550, 79);

    // Dark strip behind the buttons and the log so the text stays readable
    sf::RectangleShape strip(sf::Vector2f(800, 170));
    strip.setPosition(0, 430);
    strip.setFillColor(sf::Color(10, 8, 30, 150));
    window.draw(strip);

    sf::Vector2i mouse = sf::Mouse::getPosition(window);
    drawButton(window, ATTACK_BTN, "Attack", font, sf::Color(170, 200, 255),
               ATTACK_BTN.contains((float)mouse.x, (float)mouse.y));
    if (s.showUltimate)
        drawButton(window, ULT_BTN, "Ultimate", font, sf::Color(255, 180, 170),
                   ULT_BTN.contains((float)mouse.x, (float)mouse.y));

    sf::Text score(s.scoreText, font, 18);
    score.setStyle(sf::Text::Bold);
    score.setFillColor(sf::Color::White);
    score.setOutlineThickness(2);
    score.setOutlineColor(sf::Color::Black);
    score.setPosition((800 - score.getLocalBounds().width) / 2.0f, 15);
    window.draw(score);

    float logY = 600 - 24.f * s.log.size() - 8;
    for (const auto &line : s.log)
    {
        sf::Text t(line, font, 18);
        t.setStyle(sf::Text::Bold);
        t.setFillColor(sf::Color::White);
        t.setPosition((800 - t.getLocalBounds().width) / 2.0f, logY);
        window.draw(t);
        logY += 24;
    }
}

// Plays one attack: the attacker lunges, an orb in the attacker's type colour
// flies across, the target flashes and shakes with a burst of sparks, and the
// damage number floats up. The health bar drains while this runs.
// Returns false if the window was closed during the animation.
bool playAttack(sf::RenderWindow &window, sf::Font &font, sf::Sprite &bg, sf::Sprite &playerSprite,
                sf::Sprite &cpuSprite, Scene &scene, bool fromPlayer, sf::Color fx, int damage, bool ultimate)
{
    const float total = ultimate ? 1.5f : 1.1f;
    const float impactAt = 0.5f;
    const float dir = fromPlayer ? 1.f : -1.f;
    sf::Vector2f from = (fromPlayer ? scene.playerBase : scene.cpuBase) + sf::Vector2f(75, 75);
    sf::Vector2f to = (fromPlayer ? scene.cpuBase : scene.playerBase) + sf::Vector2f(75, 75);
    sf::Vector2f &attackerOffset = fromPlayer ? scene.playerOffset : scene.cpuOffset;
    sf::Vector2f &targetOffset = fromPlayer ? scene.cpuOffset : scene.playerOffset;
    sf::Color &targetTint = fromPlayer ? scene.cpuTint : scene.playerTint;

    sf::Clock clock;
    float elapsed = 0.f, last = 0.f;
    while (elapsed < total)
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
                return false;
            }
        }
        elapsed = clock.getElapsedTime().asSeconds();
        scene.update(elapsed - last);
        last = elapsed;

        // Lunge out and back during the first 0.4 s
        attackerOffset = sf::Vector2f(dir * 45.f * anim::pulse(elapsed / 0.4f), 0.f);

        // Shake and flash after the hit
        float since = elapsed - impactAt;
        if (since > 0.f && since < 0.3f)
        {
            float fade = 1.f - since / 0.3f;
            targetOffset = sf::Vector2f(std::sin(since * 70.f) * 9.f * fade, 0.f);
            targetTint = (int)(since * 30) % 2 == 0 ? sf::Color(255, 120, 120) : sf::Color::White;
        }
        else
        {
            targetOffset = sf::Vector2f(0, 0);
            targetTint = sf::Color::White;
        }

        window.clear();
        drawScene(window, font, bg, playerSprite, cpuSprite, scene);

        // Orb with a fading trail
        if (elapsed > 0.15f && elapsed < impactAt)
        {
            float t = (elapsed - 0.15f) / (impactAt - 0.15f);
            for (int k = 5; k >= 0; --k)
            {
                float tk = anim::clamp01(t - k * 0.06f);
                anim::Point p = anim::arcPoint(anim::easeOutCubic(tk), from.x, from.y, to.x, to.y, 40.f);
                float r = (ultimate ? 22.f : 13.f) * (1.f - k * 0.13f);
                sf::CircleShape orb(r);
                orb.setOrigin(r, r);
                orb.setPosition(p.x, p.y);
                sf::Color c = fx;
                c.a = (sf::Uint8)(230 - k * 38);
                orb.setFillColor(c);
                window.draw(orb);
                orb.setScale(0.45f, 0.45f);
                orb.setFillColor(sf::Color(255, 255, 255, c.a));
                window.draw(orb);
            }
        }

        // Burst of sparks at the target
        if (since > 0.f && since < 0.45f)
        {
            float u = since / 0.45f;
            int count = ultimate ? 18 : 10;
            for (int i = 0; i < count; ++i)
            {
                float a = i * anim::PI * 2.f / count;
                float d = anim::easeOutCubic(u) * (ultimate ? 95.f : 65.f);
                sf::CircleShape spark(5.f * (1.f - u) + 1.f);
                spark.setOrigin(spark.getRadius(), spark.getRadius());
                spark.setPosition(to.x + std::cos(a) * d, to.y + std::sin(a) * d);
                sf::Color c = fx;
                c.a = (sf::Uint8)(255 * (1.f - u));
                spark.setFillColor(c);
                window.draw(spark);
            }
            sf::CircleShape ring(anim::easeOutCubic(u) * 55.f);
            ring.setOrigin(ring.getRadius(), ring.getRadius());
            ring.setPosition(to);
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineThickness(4);
            sf::Color rc = fx;
            rc.a = (sf::Uint8)(220 * (1.f - u));
            ring.setOutlineColor(rc);
            window.draw(ring);
        }

        // Damage number floating up
        if (since > 0.f && damage > 0)
        {
            float u = anim::clamp01(since / 0.6f);
            sf::Text t("-" + std::to_string(damage), font, ultimate ? 44 : 34);
            t.setStyle(sf::Text::Bold);
            t.setOutlineThickness(3);
            sf::Color c(255, 240, 200, (sf::Uint8)(255 * (1.f - u * u)));
            t.setFillColor(c);
            t.setOutlineColor(sf::Color(40, 10, 10, c.a));
            sf::FloatRect b = t.getLocalBounds();
            t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
            t.setPosition(to.x, to.y - 60.f - 50.f * anim::easeOutCubic(u));
            window.draw(t);
        }

        window.display();
    }
    attackerOffset = sf::Vector2f(0, 0);
    targetOffset = sf::Vector2f(0, 0);
    targetTint = sf::Color::White;
    return true;
}

int main()
{
    // 🎵 Background music setup
    sf::Music bgMusic;
    if (!bgMusic.openFromFile("assets/bgm.flac"))
    {
        std::cerr << "Failed to load bgm.flac!" << std::endl;
    }
    else
    {
        bgMusic.setLoop(true); // Loop background music
        bgMusic.play();
    }

    // Show welcome screen
    sf::RenderWindow welcomeWindow(sf::VideoMode(800, 600), "Welcome");
    showWelcomeScreen(welcomeWindow);
    welcomeWindow.close();

    // Get player name
    sf::RenderWindow window(sf::VideoMode(800, 600), "Trainer Setup");
    std::string trainerName = getTrainerName(window);
    if (trainerName.empty())
        return 0; // Exit if player cancels

    // Pokémon selection screen
    sf::RenderWindow selectWindow(sf::VideoMode(800, 600), "Choose 3 Pokemon");
    sf::Font font;
    if (!font.loadFromFile(FONT_PATH))
    {
        std::cerr << "Font load failed!" << std::endl;
        return 1;
    }
    std::vector<std::string> chosenTypes = selectPokemons(selectWindow, font);
    if (chosenTypes.empty())
        return 0; // Exit if player cancels

    // Nickname input screen
    sf::RenderWindow nicknameWindow(sf::VideoMode(800, 600), "Nickname Your Pokemon");
    std::vector<std::string> nicknames = getNicknames(nicknameWindow, font, chosenTypes);
    if (nicknames.empty())
        return 0; // Exit if player cancels

    // Create player's Pokémon team based on chosen types
    std::vector<Pokemon *> playerTeam;
    for (int i = 0; i < 3; ++i)
    {
        if (chosenTypes[i] == "Fire")
            playerTeam.push_back(new FireType(nicknames[i]));
        else if (chosenTypes[i] == "Water")
            playerTeam.push_back(new WaterType(nicknames[i]));
        else if (chosenTypes[i] == "Earth")
            playerTeam.push_back(new EarthType(nicknames[i]));
        else if (chosenTypes[i] == "Electric")
            playerTeam.push_back(new ElectricType(nicknames[i]));
        else if (chosenTypes[i] == "Air")
            playerTeam.push_back(new AirType(nicknames[i]));
        else if (chosenTypes[i] == "Cyberpunk")
            playerTeam.push_back(new CyberpunkType(nicknames[i]));
        else if (chosenTypes[i] == "Shadow")
            playerTeam.push_back(new ShadowType(nicknames[i]));
        else if (chosenTypes[i] == "Magic")
            playerTeam.push_back(new MagicType(nicknames[i]));
        else if (chosenTypes[i] == "Ice")
            playerTeam.push_back(new IceType(nicknames[i]));
        else if (chosenTypes[i] == "Scorpion")
            playerTeam.push_back(new ScorpionType(nicknames[i]));
        else if (chosenTypes[i] == "Tsunami")
            playerTeam.push_back(new TsunamiWaterType(nicknames[i]));
        else if (chosenTypes[i] == "Lava")
            playerTeam.push_back(new LavaType(nicknames[i]));
    }

    // Create CPU team
    std::vector<Pokemon *> cpuTeam = {
        new FireType("InfernoBot"),
        new WaterType("AquaBot"),
        new ElectricType("ZappyBot")};
    std::vector<std::string> cpuTypes = {"Fire", "Water", "Electric"};

    // Initialize GameManager with teams
    GameManager game(playerTeam, cpuTeam);

    // Load battle background image
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile(BATTLE_BG)) {
        std::cerr << "Failed to load " << BATTLE_BG << std::endl;
    }
    sf::Sprite bgSprite(bgTexture);
    bgSprite.setScale(800.0f / bgTexture.getSize().x, 600.0f / bgTexture.getSize().y); // Scale to fit window

    // Load initial player and CPU Pokémon images
    sf::Texture playerTexture, cpuTexture;
    playerTexture.loadFromFile(typeImageFile(chosenTypes[0]));
    cpuTexture.loadFromFile(typeImageFile(cpuTypes[0]));
    sf::Sprite playerSprite(playerTexture);
    sf::Sprite cpuSprite(cpuTexture);

    // Scale images to 150x150 for uniform size
    playerSprite.setScale(150.0f / playerSprite.getLocalBounds().width, 150.0f / playerSprite.getLocalBounds().height);
    cpuSprite.setScale(150.0f / cpuSprite.getLocalBounds().width, 150.0f / cpuSprite.getLocalBounds().height);

    // Setup battle window and flags
    sf::RenderWindow battleWindow(sf::VideoMode(800, 600), "3v3 Battle");
    battleWindow.setFramerateLimit(60);
    bool playerTurn = true, playerUsedUltimate = false, battleOver = false;
    std::string result = "";
    int currentPlayerIndex = 0, currentCpuIndex = 0;

    // Drawn state for the battle screen. The shown HP starts at the real HP.
    Scene scene;
    scene.playerBase = sf::Vector2f(125, 245);
    scene.cpuBase = sf::Vector2f(525, 245);
    scene.shownPlayerHp = (float)game.getPlayerPokemon()->getHP();
    scene.shownCpuHp = (float)game.getCpuPokemon()->getHP();
    sf::Clock frameClock;

    while (battleWindow.isOpen())
    {
        // Get active Pokémon
        Pokemon *player = game.getPlayerPokemon();
        Pokemon *cpu = game.getCpuPokemon();

        sf::Event event;
        while (battleWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                battleWindow.close();
                goto cleanup; // Skip to cleanup if window closed
            }

            // Player's turn: handle attack/ultimate button clicks
            if (!battleOver && playerTurn && event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2i mousePos = sf::Mouse::getPosition(battleWindow);
                scene.log.clear(); // Clear log for new turn
                sf::Color fx = typeColor(chosenTypes[currentPlayerIndex]);

                if (ATTACK_BTN.contains(mousePos.x, mousePos.y))
                {
                    int oldCpuHP = cpu->getHP();
                    game.playerAttack(false); // Basic attack
                    int dmgDealt = oldCpuHP - cpu->getHP();
                    scene.cpuHp = cpu->getHP();
                    if (!playAttack(battleWindow, font, bgSprite, playerSprite, cpuSprite, scene, true, fx, dmgDealt, false))
                        goto cleanup;
                    scene.log.push_back(player->getName() + " dealt " + std::to_string(dmgDealt) + " damage!");
                    playerTurn = false;
                }
                else if (!playerUsedUltimate && ULT_BTN.contains(mousePos.x, mousePos.y))
                {
                    int oldCpuHP = cpu->getHP();
                    game.playerAttack(true); // Ultimate attack
                    int dmgDealt = oldCpuHP - cpu->getHP();
                    scene.cpuHp = cpu->getHP();
                    if (!playAttack(battleWindow, font, bgSprite, playerSprite, cpuSprite, scene, true, fx, dmgDealt, true))
                        goto cleanup;
                    scene.log.push_back(player->getName() + " used Ultimate! Dealt " + std::to_string(dmgDealt) + " damage!");
                    playerUsedUltimate = true;
                    playerTurn = false;
                }
            }
        }

        // CPU's turn: decide to attack or use ultimate
        if (!playerTurn && !battleOver)
        {
            int oldHp = player->getHP();
            static bool cpuUsedUltimate = false; // CPU can use ultimate once
            bool usedUlt = false;
            if (!cpuUsedUltimate && rand() % 5 == 0)
            { // 1-in-5 chance to use ultimate
                cpu->useUltimate(*player);
                int dmg = oldHp - player->getHP();
                scene.log.push_back(cpu->getName() + " USED ULTIMATE! DEALT " + std::to_string(dmg) + " DAMAGE!");
                cpuUsedUltimate = true;
                usedUlt = true;
            }
            else
            {
                cpu->attack(*player); // Regular attack
                int dmg = oldHp - player->getHP();
                scene.log.push_back(cpu->getName() + " DEALT " + std::to_string(dmg) + " DAMAGE!");
            }

            scene.playerHp = player->getHP();
            if (!playAttack(battleWindow, font, bgSprite, playerSprite, cpuSprite, scene, false,
                            typeColor(cpuTypes[currentCpuIndex]), oldHp - player->getHP(), usedUlt))
                goto cleanup;
            playerTurn = true;
        }

        // Check if CPU Pokémon fainted
        if (game.isCpuFainted())
        {
            game.nextCpu();
            currentCpuIndex++;
            if (!game.isBattleOver() && currentCpuIndex < cpuTypes.size())
            {
                cpuTexture.loadFromFile(typeImageFile(cpuTypes[currentCpuIndex]));
                cpuSprite.setTexture(cpuTexture);

                // Consistent scaling for next Pokémon
                sf::Vector2u texSize = cpuTexture.getSize();
                cpuSprite.setScale(150.0f / texSize.x, 150.0f / texSize.y);
                scene.shownCpuHp = (float)game.getCpuPokemon()->getHP(); // new creature: full bar at once
            }
        }

        // Check if Player Pokémon fainted
        if (game.isPlayerFainted())
        {
            game.nextPlayer();
            playerUsedUltimate = false; // Reset ultimate usage for next Pokémon
            currentPlayerIndex++;
            if (!game.isBattleOver() && currentPlayerIndex < chosenTypes.size())
            {
                playerTexture.loadFromFile(typeImageFile(chosenTypes[currentPlayerIndex]));
                playerSprite.setTexture(playerTexture);

                // Consistent scaling for next Pokémon
                sf::Vector2u texSizeP = playerTexture.getSize();
                playerSprite.setScale(150.0f / texSizeP.x, 150.0f / texSizeP.y);
                scene.shownPlayerHp = (float)game.getPlayerPokemon()->getHP();
            }
        }

        // If battle over, show result and play again screen
        if (game.isBattleOver())
        {
            battleOver = true;
            result = game.getResult();
            battleWindow.close();

            sf::RenderWindow endWindow(sf::VideoMode(800, 600), "Battle Result");
            bool playAgain = showEndScreen(endWindow, result, font);
            if (playAgain)
            {
                main(); // Restart game
            }
            return 0; // Exit if player chooses not to play again
        }

        // Update what the scene shows for the current creatures
        player = game.getPlayerPokemon();
        cpu = game.getCpuPokemon();
        scene.playerLabel = chosenTypes[currentPlayerIndex] + " (" + player->getName() + ")";
        scene.cpuLabel = cpuTypes[currentCpuIndex] + " (" + cpu->getName() + ")";
        scene.playerHp = player->getHP();
        scene.cpuHp = cpu->getHP();
        scene.playerMaxHp = player->getMaxHP();
        scene.cpuMaxHp = cpu->getMaxHP();
        scene.playerFrame = typeColor(chosenTypes[currentPlayerIndex]);
        scene.cpuFrame = typeColor(cpuTypes[currentCpuIndex]);
        scene.showUltimate = !playerUsedUltimate;
        scene.scoreText = "Your Pokemon: " + std::to_string(currentPlayerIndex) + "/3 fainted, CPU Pokemon: " + std::to_string(currentCpuIndex) + "/3 fainted";
        scene.update(frameClock.restart().asSeconds());

        battleWindow.clear();
        drawScene(battleWindow, font, bgSprite, playerSprite, cpuSprite, scene);
        battleWindow.display(); // Update window
    }

// Cleanup: free memory for Pokémon
cleanup:
    for (auto p : playerTeam)
        delete p;
    for (auto c : cpuTeam)
        delete c;
    return 0;
}
