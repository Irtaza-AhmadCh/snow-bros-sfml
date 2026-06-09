#pragma once
#include <SFML/Graphics.hpp>
#include "entity.h"

class Gem : public Entity {
private:
    bool isActive;
    float x, y;

public:
    Gem() : Entity("assets/gem.png", -100, -100, 0.5f, 0.5f), isActive(false), x(-100), y(-100) {}

    void spawn(float startX, float startY) {
        x = startX;
        y = startY;
        isActive = true;
        setEntityPosition(x, y);
    }

   

    bool checkCollision(sf::FloatRect playerBounds) {
        if (isActive && getEntityBounds().intersects(playerBounds)) {
            isActive = false;
            setEntityPosition(-100, -100);
            return true;
        }
        return false;
    }

    void setIsActive(bool active) {
        isActive = active;
    }
    bool getIsActive() const { return isActive; }

    void draw_gem(sf::RenderWindow& window) {
        if (isActive) {
            drawEntity(window);
        }
    }
};
