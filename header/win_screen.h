#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <cstdlib>
#include "entity.h"
#include "controller.h"

class WinScreenUI : public Entity {
private:
    sf::Font font;
    sf::Text titleText;

    sf::Text winText;
    static const int optionCount = 2;
    std::string options[optionCount];
    sf::Text textOptions[optionCount];
    int selectedIndex;

public:
    WinScreenUI() : Entity("assets/gbg.png", 0, 0, 1.0f, 1.0f) {
        font.loadFromFile("fonts/font.ttf");

        titleText.setFont(font);
        titleText.setString("MESSAGE");
        titleText.setCharacterSize(60);
        titleText.setFillColor(sf::Color::Yellow);
        sf::FloatRect tr = titleText.getLocalBounds();
        titleText.setOrigin(tr.left + tr.width / 2.0f, tr.top + tr.height / 2.0f);
        titleText.setPosition(400.0f, 80.0f);



        winText.setFont(font);
        winText.setString("You Win!\n10 Levels Completed!");
        winText.setCharacterSize(50);
        winText.setFillColor(sf::Color::Green);
        winText.setLineSpacing(1.2f);
        sf::FloatRect wr = winText.getLocalBounds();
        winText.setOrigin(wr.left + wr.width / 2.0f, wr.top + wr.height / 2.0f);
        winText.setPosition(400.0f, 320.0f);

        options[0] = "Go to Menu";
        options[1] = "Exit";

        selectedIndex = 0;

        for (int i = 0; i < optionCount; i++) {
            textOptions[i].setFont(font);
            textOptions[i].setString(options[i]);
            textOptions[i].setCharacterSize(40);
            
            sf::FloatRect textRect = textOptions[i].getLocalBounds();
            textOptions[i].setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
            textOptions[i].setPosition(sf::Vector2f(400.0f, 450.0f + i * 60.0f));
        }
    }

    void reset() {
        selectedIndex = 0;
    }

    void drawUI(sf::RenderWindow& window) {
        drawEntity(window);

        window.draw(titleText);
        window.draw(winText);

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
            if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Backspace) {
                return BACK_CLICK;
            }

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
                    case 0: return BACK_CLICK;
                    case 1: return EXIT_CLICK;
                }
            }
        }
        return NONE;
    }
};
