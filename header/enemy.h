#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include "entity.h"
#include "platform.h"
#include "projectile.h"
#include "knife.h"
#include "gem.h"

class LevelConfig;

using namespace std;

class Enemy : public Entity {
private:
    double x, y;
    double width;
    string path;
    double velocity = 0;
    double gravity = 0.5;
    int life = 100;


protected:
    int snowLevel = 0;
    bool isFrozen = false;
    int freezeTimer = 0;

    bool isSliding = false;
    float slideVelocity = 0.0f;

    bool isRebounding = false;

    bool isDying = false;
    double dyingVelocityY = 0.0;

    int hitStunTimer = 0;

    int freezeCount = 0;
    sf::Texture snowTextures[4];
    sf::Sprite  snowOverlay;
    int snowDecayTimer = 0;
    static const int SNOW_DECAY_FRAMES = 180;
    bool droppedGem = false;
    Entity* lastKicker = nullptr;

public:
    Enemy(double a = 400, double b = 300,
          double w = 1.0f, double h = 1.0f,
          double vel = 0,
          string p = "assets/Botom_Pink_1.png")
        : Entity(p, a, b, w, h),
          x(a), y(b), width(w), path(p), velocity(vel)
    {
        hitbox.setOutlineColor(sf::Color::Red);
        
        snowTextures[0].loadFromFile("assets/snow_1.png");
        snowTextures[1].loadFromFile("assets/snow_2.png");
        snowTextures[2].loadFromFile("assets/snow_3.png");
        snowTextures[3].loadFromFile("assets/snow_4.png");
    }

    double getX() { return x; }
    double getY() { return y; }
    double getVelocity() { return velocity; }
    double getGravity() { return gravity; }
    virtual int getLife() { return life; }

    void setX(double a) { x = a; }
    void setY(double a) { y = a; }
    void setVelocity(double a) { velocity = a; }
    void setLife(int a) { life = a; }

    void setPosition(double a, double b) {
        setEntityPosition(a, b);
    }

    sf::FloatRect getBounds() {
        return getEntityBounds();
    }

    virtual Enemy* checkCollision(sf::FloatRect b) {
        if (life > 0 && !isDying && getBounds().intersects(b)) {
            return this;
        }
        return nullptr;
    }

    virtual void draw_enemy(sf::RenderWindow& window) {
        if (life <= 0 && !isDying) return;
        drawEntity(window);

        if (snowLevel > 0 && snowLevel <= 4) {
            sf::FloatRect eb = getBounds();
            snowOverlay.setTexture(snowTextures[snowLevel - 1]);

            sf::FloatRect ob = snowOverlay.getLocalBounds();
            snowOverlay.setOrigin(0.f, 0.f);

            float scaleX = eb.width / ob.width;
            float scaleY = scaleX;
            float scaledH = ob.height * scaleY;

            float posX = eb.left;
            float posY = (eb.top + eb.height) - scaledH;

            snowOverlay.setScale(scaleX, scaleY);
            snowOverlay.setPosition(posX, posY);

            window.draw(snowOverlay);
        }
    }

    virtual void addSnowLayer() {
        if (isFrozen || isDying) return;
        hitStunTimer = 20;
        snowDecayTimer = SNOW_DECAY_FRAMES;
        snowLevel++;
        if (snowLevel >= 4) {
            snowLevel = 4;
            freezeCount++;
            if (freezeCount >= 2) {
                triggerDeathArc();
            } else {
                isFrozen = true;
                freezeTimer = 300;
            }
        }
    }

    void updateFreeze() {
        if (hitStunTimer > 0) hitStunTimer--;

        if (isFrozen) {
            freezeTimer--;
            if (freezeTimer <= 0) {
                isFrozen = false;
                snowDecayTimer = SNOW_DECAY_FRAMES;
            }
        } else if (snowLevel > 0) {
            snowDecayTimer--;
            if (snowDecayTimer <= 0) {
                snowLevel--;
                if (snowLevel > 0)
                    snowDecayTimer = SNOW_DECAY_FRAMES;
            }
        }
    }

    bool getIsFrozen() const { return isFrozen; }
    bool getIsSliding() const { return isSliding; }

    void triggerRebound(float velocity) {
        isSliding = true;
        isFrozen = false;
        isRebounding = true;
        slideVelocity = velocity;
    }
    bool getIsRebounding() const { return isRebounding; }
    virtual bool getIsExploding() const { return false; }
    virtual bool isDeadlyOnTouch() const { return true; }

    void startSliding(float direction, Entity* kicker = nullptr) {
        if (!isFrozen) return;
        isSliding = true;
        isFrozen = false;
        slideVelocity = 12.0f * direction;
        lastKicker = kicker;
    }

    virtual int getScoreValue() { return 0; }

    void triggerDeathArc() {
        isDying = true;
        dyingVelocityY = -15.0;
        isFrozen = false;
        isSliding = false;
        snowLevel = 0;
    }

    virtual void updateDeathArc(Entity* player = nullptr) {
          if (!isDying) return;

    dyingVelocityY += getGravity();
    setY(getY() + dyingVelocityY);

    setPosition(getX(), getY());

        if (y > 700) {
            Entity* scorer = lastKicker ? lastKicker : player;
            if (life > 0 && scorer) {
                scorer->addScore(getScoreValue());
            }
            life = 0;
            isDying = false;
            lastKicker = nullptr;
        }
    }

    void dropGem(Gem& g) {
        if (life <= 0 && !droppedGem) {
            float spawnX = x;
            float spawnY = y;
            if (spawnX < 0) spawnX = 50;
            if (spawnX > 750) spawnX = 750;
            if (spawnY < 0) spawnY = 50;
            if (spawnY > 550) spawnY = 500;
            g.spawn(spawnX, spawnY);
            droppedGem = true;
        }
    }

    bool getIsDying() const { return isDying; }

    virtual void move(platform* plat, int size,
                      LevelConfig* level,
                      Entity* player) = 0;
};