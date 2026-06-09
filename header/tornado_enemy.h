#pragma once
#include "owl_enemy.h"
#include "knife.h"

class TornadoEnemy : public OwlEnemy {
private:
    static const int MAX_KNIVES = 5;
    Knife knives[MAX_KNIVES];
    int nextKnife = 0;

    int attackTimer = 0;
    int speedTimer = 0;

public:
    TornadoEnemy(double a = 400, double b = 300, double vel = 3.0)
        : OwlEnemy(a, b, vel)
    {
        texture.loadFromFile("assets/tornado_Blue.png");
        sprite.setTexture(texture, true);
    }

    int getScoreValue() override { return 300; }

    void throwKnife(Entity* player) {
        if (!player) return;

        sf::FloatRect pb = player->getEntityBounds();

        float targetX = pb.left + pb.width / 2;
        float targetY = pb.top + pb.height / 2;

        sf::FloatRect eb = getBounds();

        float startX = getX() + eb.width / 2;
        float startY = getY() + eb.height / 2;

        knives[nextKnife].activate(startX, startY, targetX, targetY);

        nextKnife = (nextKnife + 1) % MAX_KNIVES;
    }

    void move(platform* plat, int size,
              LevelConfig* level,
              Entity* player = nullptr) override
    {
        if (getIsDying()) {
            updateDeathArc(player);
            return;
        }

        if (getLife() <= 0) return;

        Enemy** other = level->getEnemies();
        int esize = level->getEnemyCount();

        speedTimer++;
        if (speedTimer > 120) {
            setVelocity((rand() % 3) + 2);
            speedTimer = 0;
        }

        OwlEnemy::move(plat, size, level, player);

        attackTimer++;
        if (attackTimer > 100) {
            throwKnife(player);
            attackTimer = 0;
        }

        for (int i = 0; i < MAX_KNIVES; i++) {
            knives[i].update(plat, size, other, esize);
            if (knives[i].isActive() && player) {
                if (knives[i].getEntityBounds().intersects(player->getEntityBounds())) {
                    player->hitByKnife();
                    knives[i].deactivate();
                }
            }
        }
    }

    void draw_enemy(sf::RenderWindow& window) {
        Enemy::draw_enemy(window);

        for (int i = 0; i < MAX_KNIVES; i++) {
            knives[i].draw(window);
        }
    }
};
