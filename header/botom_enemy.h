#pragma once
#include "enemy.h"

class BotomEnemy : public Enemy {
protected:
    double yVelocity = 0;
    bool isOnGround = false;
    int jumpTimer = 0;

    void applyGravity(platform* plat, int size) {
        isOnGround = false;

        yVelocity += getGravity();
        setY(getY() + yVelocity);
        setPosition(getX(), getY());

        sf::FloatRect eb = getBounds();

        for (int i = 0; i < size; i++) {
            sf::FloatRect pb = plat[i].getbounds();

            if (eb.intersects(pb)) {
                if (yVelocity > 0 &&
                    (eb.top + eb.height - yVelocity) <= pb.top)
                {
                    setY(pb.top - eb.height);
                    yVelocity = 0;
                    isOnGround = true;
                }
            }
        }

        if (getY() >= 550 - eb.height) {
            setY(550 - eb.height);
            yVelocity = 0;
            isOnGround = true;
        }

        setPosition(getX(), getY());
    }

    void moveHorizontal() {
        setX(getX() + getVelocity());
        setPosition(getX(), getY());

        sf::FloatRect eb = getBounds();

        if (getX() >= 800 - eb.width) {
            setX(800 - eb.width);
            setVelocity(-abs(getVelocity()));
            setPosition(getX(), getY());
            eb = getBounds();
        }
        else if (getX() <= 0) {
            setX(0);
            setVelocity(abs(getVelocity()));
            setPosition(getX(), getY());
            eb = getBounds();
        }
    }

    void updateFacingDirection() {
        float baseScaleX = abs(sprite.getScale().x);
        float baseScaleY = sprite.getScale().y;

        if (getVelocity() < 0) {
            sprite.setScale(baseScaleX, baseScaleY);
            sprite.setOrigin(0, 0);
        } else if (getVelocity() > 0) {
            sprite.setScale(-baseScaleX, baseScaleY);
            sprite.setOrigin(sprite.getLocalBounds().width, 0);
        }
    }

public:
    BotomEnemy(double a = 400, double b = 300, double vel = 5, double w = 1.0f, double h = 0.8f)
        : Enemy(a, b, w, h, vel, "assets/Botom_Pink_1.png") {
        }

    int getScoreValue() override { return 100; }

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

        applyGravity(plat, size);

        if (isOnGround) {
            if (jumpTimer > 0) jumpTimer--;

            sf::FloatRect eb = getBounds();
            bool hitWall = (getX() <= 0 || getX() >= 800 - eb.width);
            
            if ((hitWall || (rand() % 150 == 0)) && jumpTimer <= 0) {
                yVelocity = -12.0;
                isOnGround = false;
                jumpTimer = 60;
            }
        }

        moveHorizontal();
        updateFacingDirection();
    }
};
