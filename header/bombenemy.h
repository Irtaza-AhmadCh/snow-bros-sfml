#pragma once
#include "botom_enemy.h"

class BombEnemy : public BotomEnemy {
private:
    float bombTimer;
    bool isExploding = false;
    float explosionDuration = 2.0f;
    
    sf::Texture blastTextures[4];
    int currentBlastFrame = 0;
    float frameTimer = 0.0f;
    const float FRAME_TIME = 0.1f;

public:
    BombEnemy(double a = 400, double b = 300, double vel = 2.0)
        : BotomEnemy(a, b, vel, 0.3f, 0.3f)
    {
        texture.loadFromFile("assets/bomb.png");
        sprite.setTexture(texture, true);
        setLife(50);
        
        blastTextures[0].loadFromFile("assets/blast_1.png");
        blastTextures[1].loadFromFile("assets/blast_2.png");
        blastTextures[2].loadFromFile("assets/blast_3.png");
        blastTextures[3].loadFromFile("assets/blast_4.png");
        
        bombTimer = 3.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX/3.0f));
    }

    int getScoreValue() override { return 150; }
    bool getIsExploding() const override { return isExploding; }
    bool isDeadlyOnTouch() const override { return isExploding; }

    void addSnowLayer() override {
        if (getIsDying() || getLife() <= 0) return;

        setLife(getLife() - 10);
        if (getLife() <= 0) {
            triggerDeathArc();
        }
    }

    void triggerExplosion() {
        if (isExploding) return;
        isExploding = true;
        
        currentBlastFrame = 0;
        sprite.setTexture(blastTextures[currentBlastFrame], true);
        
        sf::FloatRect bounds = sprite.getLocalBounds();
        sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
        sprite.setScale(0.8f, 0.8f); 
        
        setVelocity(0);
    }

    void updateExplosionAnimation() {
        frameTimer += 1.0f / 60.0f;
        if (frameTimer >= FRAME_TIME) {
            frameTimer = 0.0f;
            currentBlastFrame = (currentBlastFrame + 1) % 4;
            sprite.setTexture(blastTextures[currentBlastFrame], true);
            
            sf::FloatRect bounds = sprite.getLocalBounds();
            sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
        }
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

        if (isExploding) {
            updateExplosionAnimation();
            explosionDuration -= 1.0f / 60.0f;

            if (explosionDuration <= 0) {
                setLife(0);
            }
            return;
        }

        bombTimer -= 1.0f / 60.0f;
        if (bombTimer <= 0) {
            triggerExplosion();
            return;
        }

        if (isSliding) {
            BotomEnemy::move(plat, size, level, player);
            return;
        }

        updateFreeze();
        if (snowLevel > 0) return;

        BotomEnemy::move(plat, size, level, player);
    }
};
