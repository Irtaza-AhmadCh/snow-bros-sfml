#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;

class platform {
private:
    sf::Texture platformTexture;
    sf::Sprite Platform;
    double x, y;
    bool isActive;

public:
    platform() : x(0), y(0), isActive(false) {}

    platform(double a, double b, double w = 0.3f, double h = 0.2f) : x(a), y(b), isActive(true) {
        platformTexture.loadFromFile("assets/Platform_single_asset.png");
        Platform.setTexture(platformTexture);
        Platform.setScale(w, h);
        Platform.setPosition(x, y);
    }

    platform(const platform& other) {
        x = other.x;
        y = other.y;
        isActive = other.isActive;
        if (isActive) {
            platformTexture = other.platformTexture;
            Platform = other.Platform;
            Platform.setTexture(platformTexture);
        }
    }

    platform& operator=(const platform& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
            isActive = other.isActive;
            if (isActive) {
                platformTexture = other.platformTexture;
                Platform = other.Platform;
                Platform.setTexture(platformTexture);
            }
        }
        return *this;
    }

    void draw_platform(sf::RenderWindow& window) {
        if (isActive) {
            window.draw(Platform);
        }
    }

    sf::FloatRect getbounds() {
        if (!isActive) return sf::FloatRect(-1000.f, -1000.f, 0.f, 0.f);
        return Platform.getGlobalBounds();
    }
};
