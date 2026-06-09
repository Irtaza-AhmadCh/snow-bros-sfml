#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "entity.h"
#include "controller.h"

struct ShopItem {
    std::string name;
    int cost;
    std::string description;
    std::string iconPath;
    sf::Texture texture;
};

class ShopUI : public Entity {
private:
    sf::Font font;

    static const int itemCount = 5;
    ShopItem items[itemCount];

    int selectedIndex = 0;
    std::string feedbackMsg = "";
    sf::Color feedbackColor = sf::Color::White;

    sf::RectangleShape tile;

public:
    ShopUI() : Entity("assets/gbg.png", 0, 0, 1.0f, 1.0f) {
        if (!font.loadFromFile("fonts/font.ttf")) {
            std::cerr << "Error loading font fonts/font.ttf" << std::endl;
        }

        items[0] = {"Extra Life", 50, "Adds one permanent life", "assets/life.png"};
        items[1] = {"Speed Boost", 30, "Increases movement speed", "assets/speedup.png"};
        items[2] = {"Ice Power", 40, "Increases freeze duration", "assets/ice.png"};
        items[3] = {"Distance", 35, "Increases throwing range", "assets/arrow.png"};
        items[4] = {"Balloon", 60, "Allows vertical movement", "assets/baloon.png"};

        for (int i = 0; i < itemCount; i++) {
            if (!items[i].texture.loadFromFile(items[i].iconPath)) {
                std::cerr << "Error loading icon: " << items[i].iconPath << std::endl;
            }
        }

        tile.setSize({180.f, 160.f});
        tile.setFillColor(sf::Color(0, 0, 0, 200));
        tile.setOutlineThickness(2.f);
        tile.setOutlineColor(sf::Color::White);
    }

    void drawUI(sf::RenderWindow& window, int playerGems, bool isP2 = false) {
        drawEntity(window);

        sf::Text shopperText;
        shopperText.setFont(font);
        shopperText.setString(isP2 ? "Player 2 Shop" : "Player 1 Shop");
        shopperText.setCharacterSize(35);
        shopperText.setFillColor(isP2 ? sf::Color::Cyan : sf::Color::Green);
        shopperText.setOutlineColor(sf::Color::Black);
        shopperText.setOutlineThickness(2.f);
        shopperText.setPosition(50, 30);
        window.draw(shopperText);

        sf::Text gemsText;
        gemsText.setFont(font);
        gemsText.setString("Gems: " + std::to_string(playerGems));
        gemsText.setCharacterSize(30);
        gemsText.setFillColor(sf::Color::Yellow);
        gemsText.setOutlineColor(sf::Color::Black);
        gemsText.setOutlineThickness(1.f);
        gemsText.setPosition(600, 30);
        window.draw(gemsText);

        for (int i = 0; i < itemCount; i++) {
            float x = 100 + (i % 3) * 210;
            float y = 100 + (i / 3) * 200;

            if (i >= 3) x += 105;

            tile.setPosition(x, y);
            if (i == selectedIndex) {
                tile.setOutlineColor(sf::Color::Cyan);
                tile.setOutlineThickness(4.f);
            } else {
                tile.setOutlineColor(sf::Color::White);
                tile.setOutlineThickness(2.f);
            }
            window.draw(tile);

            sf::Sprite icon;
            icon.setTexture(items[i].texture);
            float s = 60.f / (float)items[i].texture.getSize().y;
            icon.setScale(s, s);
            icon.setPosition(x + 90 - (items[i].texture.getSize().x * s) / 2.0f, y + 20);
            window.draw(icon);

            sf::Text nameText;
            nameText.setFont(font);
            nameText.setString(items[i].name);
            nameText.setCharacterSize(20);
            sf::FloatRect nameBounds = nameText.getLocalBounds();
            nameText.setOrigin(nameBounds.left + nameBounds.width / 2.0f, 0);
            nameText.setPosition(x + 90, y + 90);
            window.draw(nameText);

            sf::Text costText;
            costText.setFont(font);
            costText.setString(std::to_string(items[i].cost) + " Gems");
            costText.setCharacterSize(16);
            costText.setFillColor(sf::Color::Yellow);
            sf::FloatRect costBounds = costText.getLocalBounds();
            costText.setOrigin(costBounds.left + costBounds.width / 2.0f, 0);
            costText.setPosition(x + 90, y + 120);
            window.draw(costText);

            if (i == selectedIndex) {
                sf::Text descText;
                descText.setFont(font);
                descText.setString(items[i].description);
                descText.setCharacterSize(20);
                descText.setFillColor(sf::Color::Cyan);
                sf::FloatRect descBounds = descText.getLocalBounds();
                descText.setOrigin(descBounds.left + descBounds.width / 2.0f, 0);
                descText.setPosition(400, 520);
                window.draw(descText);
            }
        }

        if (!feedbackMsg.empty()) {
            sf::Text fb;
            fb.setFont(font);
            fb.setString(feedbackMsg);
            fb.setCharacterSize(25);
            fb.setFillColor(feedbackColor);
            sf::FloatRect fbBounds = fb.getLocalBounds();
            fb.setOrigin(fbBounds.left + fbBounds.width / 2.0f, 0);
            fb.setPosition(400, 480);
            window.draw(fb);
        }

        sf::Text hint;
        hint.setFont(font);
        hint.setString("ARROWS: select | ENTER: buy | TAB: switch player | P/ESC: Resume");
        hint.setCharacterSize(16);
        hint.setFillColor(sf::Color::White);
        sf::FloatRect hintBounds = hint.getLocalBounds();
        hint.setOrigin(hintBounds.left + hintBounds.width / 2.0f, 0);
        hint.setPosition(400, 550);
        window.draw(hint);
    }

    int handleEvent(sf::Event& event, int& playerGems) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Up) {
                if (selectedIndex >= 3) selectedIndex -= 3;
                feedbackMsg = "";
            } else if (event.key.code == sf::Keyboard::Down) {
                if (selectedIndex < 3 && selectedIndex + 3 < itemCount) selectedIndex += 3;
                else if (selectedIndex < 3) selectedIndex = 3;
                feedbackMsg = "";
            } else if (event.key.code == sf::Keyboard::Left) {
                selectedIndex = (selectedIndex - 1 + itemCount) % itemCount;
                feedbackMsg = "";
            } else if (event.key.code == sf::Keyboard::Right) {
                selectedIndex = (selectedIndex + 1) % itemCount;
                feedbackMsg = "";
            } else if (event.key.code == sf::Keyboard::Enter) {
                if (playerGems >= items[selectedIndex].cost) {
                    playerGems -= items[selectedIndex].cost;
                    feedbackMsg = "Purchased: " + items[selectedIndex].name;
                    feedbackColor = sf::Color::Green;
                    return selectedIndex;
                } else {
                    feedbackMsg = "Not enough gems!";
                    feedbackColor = sf::Color::Red;
                }
            } else if (event.key.code == sf::Keyboard::Escape || 
                       event.key.code == sf::Keyboard::P) {
                feedbackMsg = "";
                return -2;
            }
        }
        return -1;
    }
};