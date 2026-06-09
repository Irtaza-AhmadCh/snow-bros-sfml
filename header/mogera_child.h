#pragma once
#include "botom_enemy.h"

class MogeraChild : public BotomEnemy {
private:
    float directionX;
    float speed;

public:
    MogeraChild(float x, float y, float dir)
        : BotomEnemy(x, y, 4.0, 0.3f, 0.3f)
    {
        texture.loadFromFile("assets/aa.png");
        sprite.setTexture(texture, true);
        directionX = dir;
        speed = 4.0f;
    }

    int getScoreValue() override { return 150; }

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

            float rightBound = 800.0f - eb.width;
            if (rightBound <= 0.0f) rightBound = 700.0f;

            if (!isRebounding) {
                if (getX() >= rightBound) {
                    setX(rightBound);
                    slideVelocity = -abs(slideVelocity);
                }
                else if (getX() <= 0) {
                    setX(0);
                    slideVelocity = abs(slideVelocity);
                }

                slideVelocity *= 0.98f;

                for (int i = 0; i < esize; ++i) {
                    if (other[i] == (Enemy*)this || !other[i] || other[i]->getLife() <= 0 || other[i]->getIsRebounding()) continue;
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

        applyGravity(plat, size);

        setX(getX() + directionX * speed);
        setPosition(getX(), getY());

        sf::FloatRect eb = getBounds();

        float rightBound = 800.0f - eb.width;
        if (rightBound <= 0.0f) rightBound = 700.0f;
        if (getX() <= 0) {
            setX(0);
            directionX = 1;
            setPosition(getX(), getY());
            eb = getBounds();
        }
        else if (getX() >= rightBound) {
            setX(rightBound);
            directionX = -1;
            setPosition(getX(), getY());
            eb = getBounds();
        }

        if (player && eb.intersects(player->getEntityBounds())) {
            player->hitByKnife();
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
};
