#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
using namespace std;

class Entity {
protected:
    sf::Texture texture;
    sf::Sprite  sprite;
    
    sf::RectangleShape hitbox;

    static bool showHitbox;

   
public:
    Entity(const std::string& texturePath,
           float x = 0.f, float y = 0.f,
           float scaleX = 1.f, float scaleY = 1.f)
    {
        texture.loadFromFile(texturePath);
        sprite.setTexture(texture);

        hitbox.setFillColor(sf::Color::Transparent);
        hitbox.setOutlineColor(sf::Color::Red);
        hitbox.setOutlineThickness(2.f);

        hitbox.setSize({ sprite.getLocalBounds().width, sprite.getLocalBounds().height });

        setEntityPosition(x, y);
        setEntityScale(scaleX, scaleY);
    }

    virtual ~Entity() = default;

    void setEntityPosition(float x, float y) {
        sprite.setPosition(x, y);
        hitbox.setPosition(x, y);
        // cout << sprite.getPosition().x << " " << sprite.getPosition().y << endl;
        // cout << hitbox.getPosition().x << " " << hitbox.getPosition().y << endl;
    }

    void setEntityScale(float x, float y) {
        sprite.setScale(x, y);
        hitbox.setScale(x, y);
    }

    void entityMove(float dx, float dy) {
        sprite.move(dx, dy);
        hitbox.move(dx, dy);
    }

    static void handleHitboxToggle(const sf::Event& event) {
        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::F1)
        {
            showHitbox = !showHitbox;
        }
    }

    void drawEntity(sf::RenderWindow& window) {
        window.draw(sprite);
        if (showHitbox) {
            sf::FloatRect bounds = sprite.getGlobalBounds();
            hitbox.setSize(sf::Vector2f(bounds.width, bounds.height));
            hitbox.setPosition(bounds.left, bounds.top);
            hitbox.setScale(1.f, 1.f);
            hitbox.setOrigin(0.f, 0.f);
            window.draw(hitbox);
        }
    }

    virtual void addScore(int s) {}
    virtual void hitByKnife() {}

    sf::FloatRect getEntityBounds() const {
        return sprite.getGlobalBounds();
    }

    sf::Vector2f getEntityPosition() const {
        return hitbox.getPosition();
    }

    sf::Vector2f getEntityScale() const {
        return sprite.getScale();
    }
};

bool Entity::showHitbox = false;