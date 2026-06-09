#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "entity.h"
#include "controller.h"
#include "sound_manager.h"

class PauseUI : public Entity {
private:
    sf::Font font;
    static const int optionCount = 4;
    std::string options[optionCount];
    sf::Text textOptions[optionCount];
    int selectedIndex;

    sf::RectangleShape overlay;

public:
    PauseUI() : Entity("assets/gbg.png", 0, 0, 1.0f, 1.0f) {
        font.loadFromFile("fonts/font.ttf");
        
        options[0] = "Resume";
        options[1] = "Shop";
        options[2] = "Settings";
        options[3] = "Quit";

        selectedIndex = 0;

        overlay.setSize(sf::Vector2f(800, 600));
        overlay.setFillColor(sf::Color(0, 0, 0, 150));

        for (int i = 0; i < optionCount; i++) {
            textOptions[i].setFont(font);
            textOptions[i].setString(options[i]);
            textOptions[i].setCharacterSize(50);
            
            sf::FloatRect textRect = textOptions[i].getLocalBounds();
            textOptions[i].setOrigin(textRect.left + textRect.width / 2.0f,
                           textRect.top + textRect.height / 2.0f);
            
            textOptions[i].setPosition(sf::Vector2f(800.0f / 2.0f, 600.0f / 2.0f - 120 + i * 80));
        }
    }

    void drawUI(sf::RenderWindow& window) {
        window.draw(overlay);

        for (int i = 0; i < optionCount; i++) {
            if (i == selectedIndex) {
                textOptions[i].setFillColor(sf::Color::Yellow);
                textOptions[i].setOutlineColor(sf::Color::Black);
                textOptions[i].setOutlineThickness(2);
                textOptions[i].setScale(1.1f, 1.1f);
            } else {
                textOptions[i].setFillColor(sf::Color::White);
                textOptions[i].setOutlineThickness(0);
                textOptions[i].setScale(1.0f, 1.0f);
            }
            window.draw(textOptions[i]);
        }
    }

    Input handleEvent(sf::Event& event) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Up) {
                selectedIndex = (selectedIndex - 1 + optionCount) % optionCount;
            } else if (event.key.code == sf::Keyboard::Down) {
                selectedIndex = (selectedIndex + 1) % optionCount;
            } else if (event.key.code == sf::Keyboard::Enter) {
                switch (selectedIndex) {
                    case 0: return RESUME_CLICK;
                    case 1: return SHOP_CLICK;
                    case 2: return SETTINGS_CLICK;
                    case 3: return QUIT_CLICK;
                }
            } else if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::P) {
                return RESUME_CLICK;
            }
        }
        return NONE;
    }
};

class SettingsUI : public Entity {
private:
    sf::Font font;
    sf::Text title;
    sf::Text muteOption;
    sf::Text backOption;
    int selectedIndex;

    sf::RectangleShape overlay;

public:
    SettingsUI() : Entity("assets/gbg.png", 0, 0, 1.0f, 1.0f) {
        font.loadFromFile("fonts/font.ttf");
        selectedIndex = 0;

        overlay.setSize(sf::Vector2f(800, 600));
        overlay.setFillColor(sf::Color(0, 0, 0, 180));

        title.setFont(font);
        title.setString("Settings");
        title.setCharacterSize(60);
        title.setFillColor(sf::Color::Cyan);
        sf::FloatRect titleRect = title.getLocalBounds();
        title.setOrigin(titleRect.left + titleRect.width / 2.0f, 0);
        title.setPosition(400, 100);

        muteOption.setFont(font);
        muteOption.setCharacterSize(40);
        muteOption.setPosition(400, 300);

        backOption.setFont(font);
        backOption.setString("Back");
        backOption.setCharacterSize(40);
        backOption.setPosition(400, 400);
    }

    void drawUI(sf::RenderWindow& window) {
        window.draw(overlay);
        window.draw(title);

        muteOption.setString(SoundManager::getIsMuted() ? "Audio: MUTED" : "Audio: UNMUTED");
        sf::FloatRect muteRect = muteOption.getLocalBounds();
        muteOption.setOrigin(muteRect.left + muteRect.width / 2.0f, 0);

        sf::FloatRect backRect = backOption.getLocalBounds();
        backOption.setOrigin(backRect.left + backRect.width / 2.0f, 0);

        if (selectedIndex == 0) {
            muteOption.setFillColor(sf::Color::Yellow);
            backOption.setFillColor(sf::Color::White);
        } else {
            muteOption.setFillColor(sf::Color::White);
            backOption.setFillColor(sf::Color::Yellow);
        }

        window.draw(muteOption);
        window.draw(backOption);
    }

    Input handleEvent(sf::Event& event) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::Down) {
                selectedIndex = 1 - selectedIndex;
            } else if (event.key.code == sf::Keyboard::Enter) {
                if (selectedIndex == 0) {
                    SoundManager::toggleMute();
                } else {
                    return BACK_CLICK;
                }
            } else if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Backspace) {
                return BACK_CLICK;
            }
        }
        return NONE;
    }
};
