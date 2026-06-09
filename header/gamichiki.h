#pragma once
#include "bombenemy.h"
#include "level_config.h"

class Gamikichi : public BotomEnemy {
private:
    enum State { ENTERING, STAGNANT };
    State state = ENTERING;

    int spawnTimer = 0;
    const int spawnCooldown = 120;
    
    int spawnCorner = 0;

public:
    Gamikichi(double a = 350, double b = 650, double vel = 0.0)
        : BotomEnemy(a, b, vel, 0.3f, 0.3f)
    {
        texture.loadFromFile("assets/gamakichi.png");
        sprite.setTexture(texture, true);
        setLife(300);
    }

    ~Gamikichi() {
    }

    int getScoreValue() override { return 1000; }

    void addSnowLayer() override {
        if (getIsDying() || getLife() <= 0) return;

        setLife(getLife() - 10);
        if (getLife() <= 0) {
            triggerDeathArc();
        }
    }

    void spawnBomb(LevelConfig* level) {
        sf::FloatRect gb = getBounds();
        float spawnX = 0, spawnY = 0;
        float dir = 1.0f;

        if (spawnCorner == 0) {
            spawnX = gb.left;
            spawnY = gb.top + gb.height;
            dir = -1.0f;
        } 
        else if (spawnCorner == 1) {
            spawnX = gb.left + gb.width;
            spawnY = gb.top + gb.height;
            dir = 1.0f;
        } 
        else if (spawnCorner == 2) {
            spawnX = gb.left + gb.width;
            spawnY = gb.top;
            dir = 1.0f;
        } 
        else if (spawnCorner == 3) {
            spawnX = gb.left;
            spawnY = gb.top;
            dir = -1.0f;
        }

        level->addDynamicEnemy(new BombEnemy(spawnX, spawnY, 2.5f * dir));

        spawnCorner = (spawnCorner + 1) % 4;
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

        updateFreeze();
        if (snowLevel > 0) return;

        if (state == ENTERING) {
            setY(getY() - 2.5f);
            setPosition(getX(), getY());

            if (getY() <= 40) {
                setY(40);
                setPosition(getX(), getY());
                state = STAGNANT;
            }
        }
        else if (state == STAGNANT) {
            spawnTimer++;
            if (spawnTimer >= spawnCooldown) {
                spawnBomb(level);
                spawnTimer = 0;
            }
        }
    }

    void draw_enemy(sf::RenderWindow& window) override {
        BotomEnemy::draw_enemy(window);
    }
};
