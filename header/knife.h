#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include "projectile.h"

class Knife : public Projectile {
private:
    float distanceTravelled = 0;
    float maxDistance = 400;

public:
    Knife() : Projectile("assets/bullet.png", 0.4f, 0.4f) {}

    void activate(float startX, float startY, float targetX, float targetY) {
        x = startX;
        y = startY;

        float dx = targetX - startX;
        float dy = targetY - startY;

        float length = sqrt(dx * dx + dy * dy);

        if (length == 0) return;

        direction.x = dx / length;
        direction.y = dy / length;

        isactive = true;
        distanceTravelled = 0;

        setEntityPosition(x, y);

        float baseScaleX = abs(sprite.getScale().x);
        float baseScaleY = sprite.getScale().y;

        if (direction.x < 0) {
            sprite.setScale(baseScaleX, baseScaleY);
            sprite.setOrigin(0, 0);
        } else {
            sprite.setScale(-baseScaleX, baseScaleY);
            sprite.setOrigin(sprite.getLocalBounds().width, 0);
        }
    }

    void update(platform plat[], int psize,
                Enemy** enemies, int esize) override {

        if (!isactive) return;

        float moveX = direction.x * speed;
        float moveY = direction.y * speed;

        x += moveX;
        y += moveY;

        distanceTravelled += sqrt(moveX * moveX + moveY * moveY);

        setEntityPosition(x, y);

        if (distanceTravelled > maxDistance) {
            isactive = false;
            setEntityPosition(-200, -200);
        }
    }

    void draw(sf::RenderWindow& window) {
        if (isactive)
            drawEntity(window);
    }

    bool isActive() {
        return isactive;
    }

    void deactivate() {
        isactive = false;
        setEntityPosition(-200, -200);
    }
};
