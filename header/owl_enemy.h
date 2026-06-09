#pragma once
#include "botom_enemy.h"

class OwlEnemy : public BotomEnemy {
private:
    bool isFlying = false;
    int groundTimer = 0;
    int flightTimer = 0;

    float dirX = 1.0f;
    float dirY = 1.0f;

public:
    OwlEnemy(double a = 400, double b = 300, double vel = 2.5)
        : BotomEnemy(a, b, vel, 0.5f, 0.4f)
    {
        texture.loadFromFile("assets/owl.png");
        sprite.setTexture(texture, true);

        dirX = (rand() % 2 == 0) ? 1.0f : -1.0f;
        dirY = (rand() % 2 == 0) ? 1.0f : -1.0f;
    }

    int getScoreValue() override { return 200; }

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

        if (isSliding) {
            setX(getX() + slideVelocity);
            setPosition(getX(), getY());
            sf::FloatRect eb = getBounds();

            if (!isRebounding) {
                if (getX() >= 800 - eb.width) {
                    setX(800 - eb.width);
                    slideVelocity = -abs(slideVelocity);
                }
                else if (getX() <= 0) {
                    setX(0);
                    slideVelocity = abs(slideVelocity);
                }

                slideVelocity *= 0.98f;

                for (int i = 0; i < esize; ++i) {
                    if (other[i] == this || !other[i] || other[i]->getLife() <= 0 || other[i]->getIsRebounding()) continue;
                    if (eb.intersects(other[i]->getBounds())) {
                        float myCx = getX() + eb.width / 2.0f;
                        float otherCx = other[i]->getX() + other[i]->getBounds().width / 2.0f;
                        
                        float myDir = (myCx <= otherCx) ? -1.0f : 1.0f;
                        float otherDir = -myDir;

                        this->triggerRebound(15.0f * myDir);
                        other[i]->triggerRebound(15.0f * otherDir);
                        return;
                    }
                }

                if (abs(slideVelocity) < 1.0f) {
                    isSliding = false;
                    snowLevel = 0;
                }
            } else {
                if (getX() > 900 || getX() < -100) {
                    Entity* scorer = lastKicker ? lastKicker : player;
                    if (getLife() > 0 && scorer) scorer->addScore(getScoreValue());
                    setLife(0);
                    lastKicker = nullptr;
                }
            }
            return;
        }

        updateFreeze();
        if (snowLevel > 0) return;

        if (!isFlying) {
            groundTimer++;

            applyGravity(plat, size);
            moveHorizontal();
            updateFacingDirection();

            if (groundTimer > 180) {
                isFlying = true;
                flightTimer = 0;
            }
        }
        else {
            flightTimer++;

            setX(getX() + dirX * getVelocity());
            setY(getY() + dirY * getVelocity());
            setPosition(getX(), getY());

            sf::FloatRect eb = getBounds();

            if (getX() <= 0 || getX() >= 800 - eb.width)
                dirX *= -1;

            if (getY() <= 0 || getY() >= 600 - eb.height)
                dirY *= -1;

            if (flightTimer > 180) {
                isFlying = false;
                groundTimer = 0;
            }
        }

        if (isFlying) {
            float baseScaleX = abs(sprite.getScale().x);
            float baseScaleY = sprite.getScale().y;
            if (dirX < 0) {
                sprite.setScale(baseScaleX, baseScaleY);
                sprite.setOrigin(0, 0);
            } else {
                sprite.setScale(-baseScaleX, baseScaleY);
                sprite.setOrigin(sprite.getLocalBounds().width, 0);
            }
        }

        setPosition(getX(), getY());
    }
};
