#pragma once
#include <SFML/Graphics.hpp>
#include "entity.h"
#include "snowbrow.h"
#include <cstdlib>
#include <ctime>

enum BonusType { BONUS_CASH, BONUS_STAR };

class BonusItem : public Entity {
public:
    BonusType type;
    bool active = false;
    float speed = 3.5f;

    BonusItem() : Entity("assets/cash.png", 0, 0, 0.5f, 0.5f) {
        active = false;
    }

    void spawn(float x, BonusType t) {
        type = t;
        active = true;
        setEntityPosition(x, -50);
        if (type == BONUS_STAR) {
            texture.loadFromFile("assets/speedup.png");
        } else {
            texture.loadFromFile("assets/cash.png");
        }
        sprite.setTexture(texture, true);
        
        sprite.setScale(0.15f, 0.15f); 
    }

    void update() {
        if (!active) return;
        setEntityPosition(getEntityPosition().x, getEntityPosition().y + speed);
        if (getEntityPosition().y > 600) active = false;
    }
};

class BonusManager {
private:
    static const int MAX_ITEMS = 30;
    BonusItem items[MAX_ITEMS];
    int spawnTimer = 0;
    int phaseTimer = 0;
    bool isPhaseActive = false;
    int powerupsSpawned = 0;
    int maxPowerups = 2;

public:
    BonusManager() {
        isPhaseActive = false;
    }

    void startBonusPhase() {
        isPhaseActive = true;
        phaseTimer = 480;
        spawnTimer = 0;
        powerupsSpawned = 0;
        maxPowerups = 2 + (rand() % 2);
        
        for(int i=0; i<MAX_ITEMS; i++) items[i].active = false;
    }

    void update(snowbro* player1, snowbro* player2 = nullptr) {
        if (!isPhaseActive) return;

        phaseTimer--;
        if (phaseTimer <= 0) {
            bool anyActive = false;
            for(int i=0; i<MAX_ITEMS; i++) 
            if(items[i].active) 
            anyActive = true;
            
            if(!anyActive) {
                isPhaseActive = false;
            }
        }

        if (phaseTimer > 0) {
            spawnTimer++;
            if (spawnTimer >= 25) {
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (!items[i].active) {
                        float rx = (rand() % 700) + 50;
                        BonusType t = BONUS_CASH;
                        if (powerupsSpawned < maxPowerups) {
                            if (rand() % 100 < 15) {
                                t = BONUS_STAR;
                                powerupsSpawned++;
                            }
                        }
                        items[i].spawn(rx, t);
                        break;
                    }
                }
                spawnTimer = 0;
            }
        }

        for (int i = 0; i < MAX_ITEMS; i++) {
            if (items[i].active) {
                items[i].update();
                snowbro* hitPlayer = nullptr;
                if (items[i].getEntityBounds().intersects(player1->getEntityBounds())) {
                    hitPlayer = player1;
                } else if (player2 && items[i].getEntityBounds().intersects(player2->getEntityBounds())) {
                    hitPlayer = player2;
                }
                
                if (hitPlayer) {
                    items[i].active = false;
                    if (items[i].type == BONUS_CASH) {
                        hitPlayer->setScore(hitPlayer->getScore() + 1000);
                        hitPlayer->setGems(hitPlayer->getGems() + 10);
                    } else {
                        int r = rand() % 5;
                        if (r == 0) {
                            hitPlayer->addLife();
                        } else {
                            hitPlayer->resetPowerUps();
                            if (r == 1) hitPlayer->applySpeedBoost();
                            else if (r == 2) hitPlayer->applySnowballPower();
                            else if (r == 3) hitPlayer->applyDistanceIncrease();
                            else if (r == 4) hitPlayer->enableBalloonMode();
                        }
                    }
                }
            }
        }
    }

    void draw(sf::RenderWindow& window) {
        if (!isPhaseActive) {
             bool anyActive = false;
             for(int i=0; i<MAX_ITEMS; i++) if(items[i].active) anyActive = true;
             if(!anyActive) return;
        }
        
        for (int i = 0; i < MAX_ITEMS; i++) {
            if (items[i].active) {
                items[i].drawEntity(window);
            }
        }
    }

    bool isActive() { return isPhaseActive; }
};
