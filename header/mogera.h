#pragma once
#include "botom_enemy.h"
#include "mogera_child.h"

class Mogera : public BotomEnemy {
private:
    static const int MAX_CHILDREN = 3;
    MogeraChild* children[MAX_CHILDREN];

    int spawnTimer = 0;
    int spawnCooldown = 180;
    float directionX = 1.0f;
    float speed = 0.8f;

public:
    Mogera(double x = 300, double y = 200)
        : BotomEnemy(x, y, 0.8f, 0.25f, 0.25f)
    {
        texture.loadFromFile("assets/mogera.png");
        sprite.setTexture(texture, true);
        setLife(100);

        for (int i = 0; i < MAX_CHILDREN; i++)
            children[i] = nullptr;
    }

    ~Mogera() {
        for (int i = 0; i < MAX_CHILDREN; i++) {
            delete children[i];
            children[i] = nullptr;
        }
    }

    int getScoreValue() override { return 5000; }

    void addSnowLayer() override {
        if (getIsDying()) return;

        setLife(getLife() - 10);

        if (getLife() <= 0) {
            triggerDeathArc();
        }
    }

    Enemy* checkCollision(sf::FloatRect b) override {
        for (int i = 0; i < MAX_CHILDREN; i++) {
            if (children[i] && children[i]->getLife() > 0) {
                Enemy* hit = children[i]->checkCollision(b);
                if (hit) return hit;
            }
        }
        if (getLife() > 0 && !getIsDying() && getBounds().intersects(b)) {
            return this;
        }
        return nullptr;
    }

    void spawnChild(Entity* player)
    {
        for (int i = 0; i < MAX_CHILDREN; i++) {
            if (children[i] == nullptr || children[i]->getLife() <= 0) {

                float dir = (rand() % 2 == 0) ? -1.0f : 1.0f;

                sf::FloatRect eb = getBounds();
                float spawnX = getX() + eb.width / 2.0f;
                float spawnY = getY() + eb.height / 2.0f;

                if (children[i] != nullptr) {
                    delete children[i];
                }
                children[i] = new MogeraChild(spawnX, spawnY, dir);
                break;
            }
        }
    }

    void move(platform* plat, int size,
              LevelConfig* level,
              Entity* player = nullptr) override
    {
        Enemy** other = level->getEnemies();
        int esize = level->getEnemyCount();

        for (int i = 0; i < MAX_CHILDREN; i++) {
            if (children[i] && (children[i]->getLife() > 0 || children[i]->getIsDying())) {
                children[i]->move(plat, size, level, player);
                
                if (children[i]->getIsSliding() && !children[i]->getIsRebounding()) {
                    sf::FloatRect eb = children[i]->getBounds();
                    for (int j = 0; j < MAX_CHILDREN; j++) {
                        if (i == j || !children[j] || children[j]->getLife() <= 0 || children[j]->getIsRebounding()) continue;
                        if (eb.intersects(children[j]->getBounds())) {
                            float myCx = children[i]->getX() + eb.width / 2.0f;
                            float otherCx = children[j]->getX() + children[j]->getBounds().width / 2.0f;
                            
                            float myDir = (myCx <= otherCx) ? -1.0f : 1.0f;
                            float otherDir = -myDir;

                            children[i]->triggerRebound(15.0f * myDir);
                            children[j]->triggerRebound(15.0f * otherDir);
                        }
                    }
                }
            }
        }

        if (getIsDying()) {
            updateDeathArc(player);
            return;
        }

        if (getLife() <= 0) return;

        updateFreeze();

        if (snowLevel == 0) {
            applyGravity(plat, size);
            
            setX(getX() + directionX * speed);
            setPosition(getX(), getY());
            sf::FloatRect eb = getBounds();
            float rightBound = 800.0f - eb.width;
            if (rightBound <= 0.0f) rightBound = 700.0f;
            if (getX() <= 0) {
                setX(0);
                directionX = 1.0f;
                setPosition(getX(), getY());
                eb = getBounds();
            } else if (getX() >= rightBound) {
                setX(rightBound);
                directionX = -1.0f;
                setPosition(getX(), getY());
                eb = getBounds();
            }

            spawnTimer++;
            if (spawnTimer >= spawnCooldown) {
                spawnChild(player);
                spawnTimer = 0;
            }
            
            float baseScaleX = abs(sprite.getScale().x);
            float baseScaleY = sprite.getScale().y;
            if (directionX < 0) {
                sprite.setScale(baseScaleX, baseScaleY);
                sprite.setOrigin(0, 0);
            } else if (directionX > 0) {
                sprite.setScale(-baseScaleX, baseScaleY);
                sprite.setOrigin(sprite.getLocalBounds().width, 0);
            }
        }
    }

    void draw_enemy(sf::RenderWindow& window) override
    {
        if (getLife() > 0 || getIsDying()) {
            Enemy::draw_enemy(window);
        }

        for (int i = 0; i < MAX_CHILDREN; i++) {
            if (children[i] && children[i]->getLife() > 0) {
                children[i]->draw_enemy(window);
            }
        }
    }

    void updateDeathArc(Entity* player = nullptr) override {
        if (!getIsDying()) return;

        if (getY() <= 700) {
            dyingVelocityY += getGravity();
            setY(getY() + dyingVelocityY);
            setPosition(getX(), getY());
        }

        bool childrenActive = false;
        for (int i = 0; i < MAX_CHILDREN; i++) {
            if (children[i] && children[i]->getLife() > 0) {
                childrenActive = true;
                break;
            }
        }

        if (getY() > 600 && !childrenActive) {
            setLife(0);
            isDying = false; 
        } else {
            isDying = true;
        }
    }
};
