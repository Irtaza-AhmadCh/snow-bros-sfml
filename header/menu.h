#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "entity.h"
#include "controller.h"

class MenuUI : public Entity {
private:
    sf::Font font;
    static const int optionCount = 5;
    std::string options[optionCount];
    sf::Text textOptions[optionCount];
    int selectedIndex;

public:
    MenuUI() : Entity("assets/gbg.png", 0, 0, 1.0f, 1.0f) {
        font.loadFromFile("fonts/font.ttf");
        options[0] = "1 Player Game";
        options[1] = "2 Player Game";
        options[2] = "Leaderboard";
        options[3] = "Settings";
        options[4] = "Exit";

        selectedIndex = 0;

        for (int i = 0; i < optionCount; i++) {
            textOptions[i].setFont(font);
            textOptions[i].setString(options[i]);
            textOptions[i].setCharacterSize(50);
            
            sf::FloatRect textRect = textOptions[i].getLocalBounds();
            textOptions[i].setOrigin(textRect.left + textRect.width / 2.0f,
                           textRect.top + textRect.height / 2.0f);
            
            textOptions[i].setPosition(sf::Vector2f(800.0f / 2.0f, 600.0f / 2.0f - 120 + i * 70));
        }
    }

    void drawUI(sf::RenderWindow& window) {
        drawEntity(window);

        for (int i = 0; i < optionCount; i++) {
            if (i == selectedIndex) {
                textOptions[i].setFillColor(sf::Color::Yellow);
                textOptions[i].setStyle(sf::Text::Bold);
            } else {
                textOptions[i].setFillColor(sf::Color::White);
                textOptions[i].setStyle(sf::Text::Regular);
            }
            window.draw(textOptions[i]);
        }
    }

    Input handleEvent(sf::Event& event) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Up) {
                selectedIndex--;
                if (selectedIndex < 0) {
                    selectedIndex = optionCount - 1;
                }
            } else if (event.key.code == sf::Keyboard::Down) {
                selectedIndex++;
                if (selectedIndex >= optionCount) {
                    selectedIndex = 0;
                }
            } else if (event.key.code == sf::Keyboard::Enter) {
                switch (selectedIndex) {
                    case 0: return PLAY_1P_CLICK;
                    case 1: return PLAY_2P_CLICK;
                    case 2: return LEADERBOARD_CLICK;
                    case 3: return SETTINGS_CLICK;
                    case 4: return EXIT_CLICK;
                }
            }
        }
        return NONE;
    }
};
