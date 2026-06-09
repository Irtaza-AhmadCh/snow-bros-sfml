#pragma once
#include "projectile.h"
#include "platform.h"
#include "enemy.h"

class Snowball : public Projectile {
private:
    double velocityY   = 0;
    double gravityVal  = 0.3;
    int    gracePeriod = 0;
    int    power       = 1;
    static const int GRACE = 8;

public:
    Snowball() : Projectile("assets/snowball.png", 0.25f, 0.25f) {
        hitbox.setOutlineColor(sf::Color::Green);
    }

    void activate(float startX, float startY, sf::Vector2f dir, int p = 1) {
        x           = startX;
        y           = startY;
        direction   = dir;
        velocityY   = 0;
        isactive    = true;
        gracePeriod = GRACE;
        power       = p;
        setEntityPosition((float)x, (float)y);
    }

    void update(platform plat[], int psize,
                Enemy** enemies, int esize) override {

        if (!isactive) return;

        x += direction.x * speed;

        velocityY += gravityVal;
        y         += velocityY;

        if (x > 800.0) x = 0.0;
        if (x < 0.0)   x = 800.0;

        if (y > 650.0) {
            isactive = false;
            setEntityPosition(-200.f, -200.f);
            return;
        }

        setEntityPosition((float)x, (float)y);

        if (gracePeriod > 0) { gracePeriod--; return; }

        sf::FloatRect bounds = getEntityBounds();

        for (int i = 0; i < psize; i++) {
            if (bounds.intersects(plat[i].getbounds())) {
                isactive = false;
                setEntityPosition(-200.f, -200.f);
                return;
            }
        }

        for (int i = 0; i < esize; i++) {
            if (enemies[i]) {
                Enemy* hit = enemies[i]->checkCollision(bounds);
                if (hit) {
                    for (int p = 0; p < power; p++) {
                        hit->addSnowLayer();
                    }
                    isactive = false;
                    setEntityPosition(-200.f, -200.f);
                    return;
                }
            }
        }
    }

    bool isActive() const { return isactive; }

    void resetStats() {
        speed = 8.f;
        gravityVal = 0.3;
        power = 1;
    }

    void increaseRange() {
        speed += 2.f;
        gravityVal -= 0.1;
        if(gravityVal < 0.1) gravityVal = 0.1;
    }

    void draw(sf::RenderWindow& window) {
        if (!isactive) return;
        drawEntity(window);
    }
};
