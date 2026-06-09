#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "entity.h"
#include "platform.h"
#include "enemy.h"
#include "snowball.h"

using namespace std;

class snowbro : public Entity {
private:
    double x, y;
    double moveSpeed = 5;
    double velocity  = 0;
    double gravity   = 0.5;
    double jump      = -15;
    double groundY;
    bool   isOnGround = false;
    bool   isAlive = true;
    double spawnx, spawny;
    int    invincibilityFrames = 180;
    int    score = 0;
    int    lives = 3;
    bool   balloonMode = false;
    int    balloonTimer = 0;
    int    snowballPower = 1;
    int    gems = 0;
    int    playerId = 1;

    sf::Font font;
    sf::Text scoreLabel;
    sf::Text scoreValue;
    sf::Text livesLabel;
    
    bool hasSpeedBoost = false;
    bool hasSnowballPower = false;
    bool hasDistanceIncrease = false;
    bool isBalloonMode = false;
    sf::Text livesValue;

    static const int MAX_BALLS = 20;
    Snowball balls[MAX_BALLS];
    int      nextIndex = 0;

public:
    snowbro(int pid = 1, double a = 150, double b = 486)
        : Entity((pid == 1) ? "assets/player_Blue.png" : "assets/player_Red.png", (float)a, (float)b),
        
          x(a), y(b), spawnx(a), spawny(b), isAlive(true), invincibilityFrames(180), playerId(pid)
    {
        hitbox.setOutlineColor(sf::Color::Green);
        sf::FloatRect bounds = sprite.getLocalBounds();
        sprite.setOrigin(bounds.width / 2.f, 0.f);
        hitbox.setOrigin(bounds.width / 2.f, 0.f);
        groundY = 550 - bounds.height;
        y       = groundY;
        setEntityPosition((float)x, (float)y);

        if (font.loadFromFile("fonts/GrooveMachine.otf")) {
            float startX = (playerId == 1) ? 20.f : 600.f;

            scoreLabel.setFont(font);
            scoreLabel.setString(playerId == 1 ? "P1 SCORE" : "P2 SCORE");
            scoreLabel.setCharacterSize(24);
            scoreLabel.setFillColor(sf::Color::Yellow);
            scoreLabel.setPosition(startX, 20.f);

            scoreValue.setFont(font);
            scoreValue.setString(std::to_string(score));
            scoreValue.setCharacterSize(24);
            scoreValue.setFillColor(sf::Color::White);
            scoreValue.setPosition(startX + 120.f, 20.f);

            livesLabel.setFont(font);
            livesLabel.setString(playerId == 1 ? "P1 LIVES" : "P2 LIVES");
            livesLabel.setCharacterSize(24);
            livesLabel.setFillColor(sf::Color::Red);
            livesLabel.setPosition(startX, 50.f);

            livesValue.setFont(font);
            livesValue.setString(std::to_string(lives));
            livesValue.setCharacterSize(24);
            livesValue.setFillColor(sf::Color::White);
            livesValue.setPosition(startX + 120.f, 50.f);
        }
    }

    void setEntityPosition(float px, float py) {
        Entity::setEntityPosition(px, py);
        x = px;
        y = py;
    }

    void setSpawnPosition(float sx, float sy) {
        spawnx = sx;
        spawny = sy;
        setEntityPosition(sx, sy);
    }

    sf::Vector2f getDirection() {
        return (getEntityScale().x < 0)
               ? sf::Vector2f( 1.f, 0.f)
               : sf::Vector2f(-1.f, 0.f);
    }

    void shoot() {
        sf::FloatRect pb = getEntityBounds();
        sf::Vector2f dir = getDirection();

        float startX = (dir.x > 0) ? pb.left + pb.width : pb.left;
        float startY = pb.top + pb.height * 0.25f;

        balls[nextIndex].activate(startX, startY, dir, snowballPower);
        nextIndex = (nextIndex + 1) % MAX_BALLS;
    }

    void handleInput() {
        if (!isAlive) return;

        bool rightPressed = (playerId == 1) ? sf::Keyboard::isKeyPressed(sf::Keyboard::Right) : sf::Keyboard::isKeyPressed(sf::Keyboard::D);
        bool leftPressed = (playerId == 1) ? sf::Keyboard::isKeyPressed(sf::Keyboard::Left) : sf::Keyboard::isKeyPressed(sf::Keyboard::A);

        if (rightPressed) {
            setEntityScale(-1.f, 1.f);
            x += moveSpeed;
        }
        if (leftPressed) {
            setEntityScale(1.f, 1.f);
            x -= moveSpeed;
        }
        
        if (balloonMode) {
            bool upPressed = (playerId == 1) ? sf::Keyboard::isKeyPressed(sf::Keyboard::Up) : sf::Keyboard::isKeyPressed(sf::Keyboard::W);
            bool downPressed = (playerId == 1) ? sf::Keyboard::isKeyPressed(sf::Keyboard::Down) : sf::Keyboard::isKeyPressed(sf::Keyboard::S);
            
            if (upPressed) {
                y -= moveSpeed;
            }
            if (downPressed) {
                y += moveSpeed;
            }
        }
    }

    void handleEvent(sf::Event& event) {
        if (!isAlive || event.type != sf::Event::KeyPressed) return;

        sf::Keyboard::Key jumpKey = (playerId == 1) ? sf::Keyboard::Space : sf::Keyboard::W;
        sf::Keyboard::Key shootKey = (playerId == 1) ? sf::Keyboard::J : sf::Keyboard::F;

        if (event.key.code == jumpKey) {
            if (isOnGround) {
                velocity   = jump;
                isOnGround = false;
            }
            else if (balloonMode) {
                velocity = jump * 0.5;
            }
        }

        if (event.key.code == shootKey) {
            shoot();
        }
    }

    void updateProjectiles(platform plat[], int psize,
                           Enemy** enemies, int esize) {
        for (int i = 0; i < MAX_BALLS; i++)
            balls[i].update(plat, psize, enemies, esize);
    }

    void drawProjectiles(sf::RenderWindow& window) {
        for (int i = 0; i < MAX_BALLS; i++)
            balls[i].draw(window);
    }

    void apply_gravity(platform platt[], int size) {
        if (!isAlive) {
            velocity += gravity;
            y += velocity;
            setEntityPosition((float)x, (float)y);
            if (y > 600) {
                if (lives > 0) {
                    x = spawnx; 
                    y = spawny;
                    isAlive = true;
                    std::string texPath = (playerId == 1) ? "assets/player_Blue.png" : "assets/player_Red.png";
                    texture.loadFromFile(texPath);
                    sprite.setTexture(texture, true);
                    
                    sf::FloatRect bounds = sprite.getLocalBounds();
                    sprite.setOrigin(bounds.width / 2.f, 0.f);
                    setEntityScale(playerId == 1 ? 1.f : -1.f, 1.f);

                    velocity = 0;
                    setEntityPosition((float)x, (float)y);
                    invincibilityFrames = 180;
                    resetPowerUps();
                    sprite.setColor(sf::Color(255, 255, 255, 255));
                }
            }
            return;
        }

        if (invincibilityFrames > 0) {
            invincibilityFrames--;
            if (invincibilityFrames == 0) {
                sprite.setColor(sf::Color(255, 255, 255, 255));
            } else {
                sprite.setColor(sf::Color(255, 255, 255, (invincibilityFrames % 20 < 10) ? 100 : 255));
            }
        }

        if (balloonMode) {
            balloonTimer--;
            if (balloonTimer <= 0) {
                balloonMode = false;
            }
            velocity *= 0.9; 
            y += velocity;
        } else {
            isOnGround = false;
            velocity += gravity;
            y        += velocity;
        }

        setEntityPosition((float)x, (float)y);
        sf::FloatRect pb = getEntityBounds();

        for (int i = 0; i < size; i++) {
            sf::FloatRect platBounds = platt[i].getbounds();
            if (pb.intersects(platBounds)) {
                float playerBottom = pb.top + pb.height;
                float platTop      = platBounds.top;

                if (!balloonMode && velocity > 0 && playerBottom - velocity <= platTop) {
                    y = platTop - pb.height; 
                    velocity = 0; 
                    isOnGround = true;
                    setEntityPosition((float)x, (float)y);
                    pb = getEntityBounds();
                }
            }
        }

        if (y > groundY)            { y = groundY;  velocity = 0; isOnGround = true; }
        if (y < 0)                  { y = 0; velocity = 0; }
        if (pb.left + pb.width > 800) x -= (pb.left + pb.width - 800);
        if (pb.left < 0)              x -= pb.left;

        setEntityPosition((float)x, (float)y);
    }

    void check_collision_enemy(Enemy** enemies, int size) {
        if (!isAlive) return;
        sf::FloatRect pb = getEntityBounds();
        for (int i = 0; i < size; i++) {
            if (enemies[i]) {
                Enemy* hit = enemies[i]->checkCollision(pb);
                if (hit) {
                    if (hit->getIsFrozen()) {
                        float dir = (pb.left < hit->getBounds().left) ? 1.f : -1.f;
                        hit->startSliding(dir, this);
                    }
                    else if (!hit->getIsSliding()) {
                        if (invincibilityFrames <= 0 && hit->isDeadlyOnTouch()) {
                            lives--;

                            isAlive = false;
                            texture.loadFromFile((playerId == 1) ? "assets/dead_player.png" : "assets/dead_player_red.png");
                            sprite.setTexture(texture, true);
                            sf::FloatRect deadBounds = sprite.getLocalBounds();
                            sprite.setOrigin(deadBounds.width / 2.f, deadBounds.height / 2.f);
                            setEntityScale(1.f, 1.f);
                            velocity = jump;
                            isOnGround = false;
                            
                            sprite.setColor(sf::Color(255, 255, 255, 255));
                        }
                    }
                    break;
                }
            }
        }
    }

    void addScore(int s) override {
        score += s;
    }

    void hitByKnife() override {
        if (!isAlive || invincibilityFrames > 0) return;
        lives--;
        isAlive = false;
        texture.loadFromFile((playerId == 1) ? "assets/dead_player.png" : "assets/dead_player_red.png");
        sprite.setTexture(texture, true);
        sf::FloatRect deadBounds = sprite.getLocalBounds();
        sprite.setOrigin(deadBounds.width / 2.f, deadBounds.height / 2.f);
        setEntityScale(1.f, 1.f);
        velocity = jump;
        isOnGround = false;
        sprite.setColor(sf::Color(255, 255, 255, 255));
    }

    void player_draw(sf::RenderWindow& window) {
        drawEntity(window);
        scoreValue.setString(std::to_string(score));
        livesValue.setString(std::to_string(lives));
        window.draw(scoreLabel);
        window.draw(scoreValue);
        window.draw(livesLabel);
        window.draw(livesValue);

    }

   void addLife() { lives++; }
    void setLives(int l) { lives = l; }
    int getLives() { return lives; }
    void addGem() { gems += 30; }
    void setGems(int g) { gems = g; }
    int getGems() { return gems; }
    int getScore() { return score; }
    void setScore(int s) { score = s; }
    void applySpeedBoost() { moveSpeed += 2.0; }
    void applySnowballPower() { snowballPower++; }
    void applyDistanceIncrease() { 
        for(int i=0; i<MAX_BALLS; i++) {
            balls[i].increaseRange();
        }
    }
    void enableBalloonMode() {
        balloonMode = true;
        balloonTimer = 800; 
        velocity = 0;
    }

    void resetPowerUps() {
        moveSpeed = 5;
        snowballPower = 1;
        balloonMode = false;
        balloonTimer = 0;
        hasSpeedBoost = false;
        hasSnowballPower = false;
        hasDistanceIncrease = false;
        for (int i = 0; i < MAX_BALLS; i++) {
            balls[i].resetStats();
        }
    }

    void resetPlayer() {
        lives = 3;
        score = 0;
        isAlive = true;
        x = spawnx;
        y = spawny;
        velocity = 0;
        invincibilityFrames = 180;
        setEntityPosition((float)x, (float)y);
        std::string texPath = (playerId == 1) ? "assets/player_Blue.png" : "assets/player_Red.png";
        texture.loadFromFile(texPath);
        sprite.setTexture(texture);
        sprite.setColor(sf::Color(255, 255, 255, 255));
        resetPowerUps();
    }
};
