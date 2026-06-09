#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "entity.h"
#include "controller.h"

class LevelSelectUI : public Entity {
private:
    sf::Font font;
    static const int mainOptionCount = 3;
    std::string mainOptions[mainOptionCount];
    sf::Text mainTextOptions[mainOptionCount];
    
    static const int levelOptionCount = 10;
    std::string levelOptions[levelOptionCount];
    sf::Text levelTextOptions[levelOptionCount];

    int selectedIndex;
    bool inLevelSelectMode;
    int selectedLevelValue;

public:
    LevelSelectUI() : Entity("assets/gbg.png", 0, 0, 1.0f, 1.0f) {
        font.loadFromFile("fonts/font.ttf");
        
        mainOptions[0] = "New Game";
        mainOptions[1] = "Continue";
        mainOptions[2] = "Select Level";

        for (int i = 0; i < mainOptionCount; i++) {
            mainTextOptions[i].setFont(font);
            mainTextOptions[i].setString(mainOptions[i]);
            mainTextOptions[i].setCharacterSize(50);
            
            sf::FloatRect textRect = mainTextOptions[i].getLocalBounds();
            mainTextOptions[i].setOrigin(textRect.left + textRect.width / 2.0f,
                           textRect.top + textRect.height / 2.0f);
            
            mainTextOptions[i].setPosition(sf::Vector2f(800.0f / 2.0f, 600.0f / 2.0f - 100 + i * 70));
        }

        for (int i = 0; i < levelOptionCount; i++) {
            levelOptions[i] = "Level " + std::to_string(i + 1);
            levelTextOptions[i].setFont(font);
            levelTextOptions[i].setString(levelOptions[i]);
            levelTextOptions[i].setCharacterSize(40);
            
            sf::FloatRect textRect = levelTextOptions[i].getLocalBounds();
            levelTextOptions[i].setOrigin(textRect.left + textRect.width / 2.0f,
                           textRect.top + textRect.height / 2.0f);
            
            float xPos = (i < 5) ? 300.0f : 500.0f;
            float yPos = 200.0f + (i % 5) * 60;
            levelTextOptions[i].setPosition(sf::Vector2f(xPos, yPos));
        }

        reset();
    }

    void reset() {
        selectedIndex = 0;
        inLevelSelectMode = false;
        selectedLevelValue = 1;
    }

    void drawUI(sf::RenderWindow& window) {
        drawEntity(window);

        if (!inLevelSelectMode) {
            for (int i = 0; i < mainOptionCount; i++) {
                if (i == selectedIndex) {
                    mainTextOptions[i].setFillColor(sf::Color::Yellow);
                    mainTextOptions[i].setStyle(sf::Text::Bold);
                } else {
                    mainTextOptions[i].setFillColor(sf::Color::White);
                    mainTextOptions[i].setStyle(sf::Text::Regular);
                }
                window.draw(mainTextOptions[i]);
            }
        } else {
            for (int i = 0; i < levelOptionCount; i++) {
                if (i == selectedIndex) {
                    levelTextOptions[i].setFillColor(sf::Color::Yellow);
                    levelTextOptions[i].setStyle(sf::Text::Bold);
                } else {
                    levelTextOptions[i].setFillColor(sf::Color::White);
                    levelTextOptions[i].setStyle(sf::Text::Regular);
                }
                window.draw(levelTextOptions[i]);
            }
        }
    }

    Input handleEvent(sf::Event& event) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Backspace) {
                if (inLevelSelectMode) {
                    inLevelSelectMode = false;
                    selectedIndex = 2;
                    return NONE;
                } else {
                    return BACK_CLICK;
                }
            }

            int currentOptionCount = inLevelSelectMode ? levelOptionCount : mainOptionCount;

            if (event.key.code == sf::Keyboard::Up) {
                if (inLevelSelectMode) {
                    if (selectedIndex % 5 == 0) selectedIndex += 4;
                    else selectedIndex--;
                } else {
                    selectedIndex--;
                    if (selectedIndex < 0) selectedIndex = currentOptionCount - 1;
                }
            } else if (event.key.code == sf::Keyboard::Down) {
                if (inLevelSelectMode) {
                    if (selectedIndex % 5 == 4) selectedIndex -= 4;
                    else selectedIndex++;
                } else {
                    selectedIndex++;
                    if (selectedIndex >= currentOptionCount) selectedIndex = 0;
                }
            } else if (event.key.code == sf::Keyboard::Left) {
                if (inLevelSelectMode && selectedIndex >= 5) selectedIndex -= 5;
            } else if (event.key.code == sf::Keyboard::Right) {
                if (inLevelSelectMode && selectedIndex < 5) selectedIndex += 5;
            } else if (event.key.code == sf::Keyboard::Enter) {
                if (!inLevelSelectMode) {
                    switch (selectedIndex) {
                        case 0: return NEW_GAME_CLICK;
                        case 1: return CONTINUE_CLICK;
                        case 2: 
                            inLevelSelectMode = true; 
                            selectedIndex = 0; 
                            return NONE;
                    }
                } else {
                    selectedLevelValue = selectedIndex + 1;
                    return LEVEL_SELECTED;
                }
            }
        }
        return NONE;
    }

    int getSelectedLevel() const {
        return selectedLevelValue;
    }
};
