#pragma once
#include "enemy.h"

class BouncerEnemy : public Enemy {
private:
    float vx;
    float vy;
    float gravityVal;
    float bouncePower;

public:
    BouncerEnemy(double a = 200, double b = 100)
        : Enemy(a, b, 0.3f, 0.3f, 0, "assets/mogera_child.png")
    {
        vx = (rand() % 2 == 0) ? 3.0f : -3.0f;
        vy = -5.0f;

        gravityVal = 0.4f;
        bouncePower = -9.0f;

        hitbox.setOutlineColor(sf::Color::Magenta);
    }

    void move(platform* plat, int size, LevelConfig* level, Entity* player = nullptr) override {
        if (getIsDying()) {
            updateDeathArc(player);
            return;
        }
        if (getLife() <= 0) return;

        updateFreeze();
        if (snowLevel > 0) return;

        Enemy** other = level->getEnemies();
        int esize = level->getEnemyCount();

        setX(getX() + vx);
        setY(getY() + vy);

        vy += gravityVal;

        setPosition(getX(), getY());
        sf::FloatRect eb = getBounds();

        if (getX() <= 0) {
            setX(0);
            vx = abs(vx);
        }
        else if (getX() >= 800 - eb.width) {
            setX(800 - eb.width);
            vx = -abs(vx);
        }

        if (getY() >= 550 - eb.height) {
            setY(550 - eb.height);
            vy = bouncePower;

            vx *= 1.05f;
        }

        for (int i = 0; i < size; i++) {
            sf::FloatRect pb = plat[i].getbounds();

            if (eb.intersects(pb)) {

                float enemyBottom = eb.top + eb.height;
                float enemyTop = eb.top;

                float platTop = pb.top;
                float platBottom = pb.top + pb.height;

                if (vy > 0 && (enemyBottom - vy) <= platTop) {
                    setY(platTop - eb.height);
                    vy = bouncePower;

                    vx *= 1.05f;
                }
                else if (vy < 0 && (enemyTop - vy) >= platBottom) {
                    setY(platBottom);
                    vy = 0;
                }

                setPosition(getX(), getY());
                eb = getBounds();
            }
        }

        for (int i = 0; i < esize; i++) {
            if (other[i] == this || !other[i]) continue;

            if (eb.intersects(other[i]->getBounds())) {
                vx = -vx;
                vy = bouncePower;
            }
        }

        setPosition(getX(), getY());
    }
};