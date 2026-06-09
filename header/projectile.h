#pragma once
#include <SFML/Graphics.hpp>
#include "entity.h"

class platform;
class Enemy;

class Projectile : public Entity {
protected:
    double       x, y;
    float        speed    = 8.f;
    bool         isactive = false;
    sf::Vector2f direction;

public:
    Projectile(const std::string& texturePath,
               float scaleX = 1.f, float scaleY = 1.f)
        : Entity(texturePath, -200.f, -200.f, scaleX, scaleY),
          x(-200), y(-200)
    {}

    virtual ~Projectile() {}

    virtual void update(platform plat[], int psize,
                        Enemy** enemies, int esize) = 0;
};
