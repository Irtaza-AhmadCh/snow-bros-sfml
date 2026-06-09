#pragma once
#include <SFML/Graphics.hpp>
#include "snowbrow.h"
#include "level_config.h"
#include "botom_enemy.h"
#include "owl_enemy.h"
#include "tornado_enemy.h"
#include "mogera.h"
#include "mogera_child.h"
#include "bombenemy.h"
#include "gamichiki.h"
#include "bouncenemy.h"
#include "controller.h"
#include "bonus.h"

using namespace std;

class Game {
private:
    snowbro* player;
    snowbro* player2;
    bool isMultiplayer;
    LevelConfig* level;

    sf::Texture bgTexture;
    sf::Sprite bgSprite;
    string bg = "";

    int currentLevel;
    sf::Font font;
    sf::Text levelDisplay;
    BonusManager bonusManager;
    bool bonusTriggered = false;

public:
    Game() {
        if (!font.loadFromFile("fonts/font.ttf")) {
            cout << "Error loading font" << endl;
        }
        levelDisplay.setFont(font);
        levelDisplay.setCharacterSize(30);
        levelDisplay.setFillColor(sf::Color::White);
        levelDisplay.setOutlineColor(sf::Color::Black);
        levelDisplay.setOutlineThickness(2);

        player = new snowbro(1);
        player2 = nullptr;
        isMultiplayer = false;

        level = nullptr;
        currentLevel = 1;
        setBG();
        loadLevel(currentLevel);
    }

    void setMultiplayerMode(bool multi) {
        isMultiplayer = multi;
        if (isMultiplayer && !player2) {
            player2 = new snowbro(2);
        } else if (!isMultiplayer && player2) {
            delete player2;
            player2 = nullptr;
        }
    }

    ~Game() {
        delete player;
        if (player2) delete player2;
        delete level;
    }

    void setCurrentLevel(int lvl) {
        currentLevel = lvl;
        setBG();
        loadLevel(currentLevel);
    }


    void setBG(){
        if(currentLevel == 1 || currentLevel == 2){
            bg = "assets/city.png";

        }else if (currentLevel == 3 || currentLevel == 4 || currentLevel == 5) {
            bg = "assets/fire.png";

        }else if(
            currentLevel ==6 || currentLevel ==7 || currentLevel == 8 ){

                        bg = "assets/icebg.png";

        }else{
                        bg = "assets/magic.png";

        }
          bgTexture.loadFromFile(bg);
        bgSprite.setTexture(bgTexture);

    }

    void goToNextLevel(){
        if (bonusManager.isActive()) return; 

        Enemy** enemies = level->getEnemies();
        int numEnemies = level->getEnemyCount();
        bool allDied = true;

        for(int i=0; i<numEnemies; i++){
           if(enemies[i] && (enemies[i]->getLife()>0 || enemies[i]->getIsDying()))
           {
             allDied = false;
             break;
           }
        }

        if(allDied){
            if (!bonusTriggered && (currentLevel == 4 || currentLevel == 9)) {
                bonusManager.startBonusPhase();
                bonusTriggered = true;
            } else if (!bonusManager.isActive()) {
                nextLevel();
            }
        }
    }

    

    void loadLevel(int lvl) {
        delete level;
        level = nullptr;

     

        if (lvl == 1) {
            player->setSpawnPosition(50, 230);
            if (player2) player2->setSpawnPosition(100, 230);
            level = new LevelConfig(3, 4);
            level->setPlatform(0, platform(50, 230));
            level->setPlatform(1, platform(450, 230));
            level->setPlatform(2, platform(200, 350, 0.4f));
            level->setPlatform(3, platform(0, 550, 1, 0.4f));


            level->setEnemyOwned(0, new BotomEnemy(50, 270, 3));
            level->setEnemyOwned(1, new BotomEnemy(470, 290, 3));
            level->setEnemyOwned(2, new BotomEnemy(250, 300, 3));

            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(50, 200);
            gems[eCount + 1].spawn(480, 200);
        }
        if (lvl == 2) {
            player->setSpawnPosition(50, 230);
            if (player2) player2->setSpawnPosition(100, 230);

            level = new LevelConfig(4, 5);
          
           level->setPlatform(0, platform(0, 140));
            level->setPlatform(1, platform(600, 140));
            level->setPlatform(2, platform(0, 250, 0.7f));
            level->setPlatform(3, platform(200, 380, 0.7f));
            level->setPlatform(4, platform(0, 550, 1, 0.4f));



            level->setEnemyOwned(0, new BotomEnemy(50, 0, 2));
            level->setEnemyOwned(1, new BotomEnemy(470, 0, 3));
            level->setEnemyOwned(2, new BotomEnemy(250, 0, 3));
            level->setEnemyOwned(3,new OwlEnemy(290, 0, 3) );
           

            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(100, 120);
            gems[eCount + 1].spawn(700, 120);
        }
          else if (lvl == 3) {
            player->setSpawnPosition(50, 230);
            if (player2) player2->setSpawnPosition(100, 230);

            level = new LevelConfig(4, 5);
           level->setPlatform(0, platform(0, 240));
            level->setPlatform(1, platform(600, 240));
            level->setPlatform(2, platform(0, 380 , .7f));

            level->setPlatform(4, platform(0, 550, 1, 0.4f));



            level->setEnemyOwned(0, new BotomEnemy(50, 0, 2));
            level->setEnemyOwned(1, new BotomEnemy(470, 0, 3));
            level->setEnemyOwned(2, new OwlEnemy(250, 650, 4));
            level->setEnemyOwned(3, new OwlEnemy(250, 0, 3));
        

            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(100, 90);
            gems[eCount + 1].spawn(700, 90);
        }
          else if (lvl == 4) {
            player->setSpawnPosition(50, 230);
            if (player2) player2->setSpawnPosition(100, 230);

            level = new LevelConfig(7, 5);
            level->setPlatform(1, platform(600, 100));
            level->setPlatform(2, platform(0, 200, 0.7f));
            level->setPlatform(3, platform(200, 310, 0.7f));
           level->setPlatform(0, platform(0, 400));

            level->setPlatform(4, platform(0, 550, 1, 0.4f));



            level->setEnemyOwned(0, new BotomEnemy(50, 0, 2));
            level->setEnemyOwned(1, new BotomEnemy(470, 0, 3));
            level->setEnemyOwned(2, new OwlEnemy(250, 0, 3));
            level->setEnemyOwned(3, new OwlEnemy(550, 0, 3));
            level->setEnemyOwned(4, new BouncerEnemy(400, 500));

            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(700, 90);
            gems[eCount + 1].spawn(100, 170);
          }
          else if(lvl == 5)
          {

             player->setSpawnPosition(50, 230);
             if (player2) player2->setSpawnPosition(100, 230);

            level = new LevelConfig(5, 4);
            level->setPlatform(0, platform(600, 100));
            level->setPlatform(1, platform(0, 200, 0.7f));
            level->setPlatform(2, platform(200, 400, 0.7f));
         

            level->setPlatform(3, platform(0, 550, 1, 0.4f));



            level->setEnemyOwned(0, new BotomEnemy(50, 0, 2));
            level->setEnemyOwned(1, new BotomEnemy(470, 0, 3));
             level->setEnemyOwned(2, new Mogera());
            level->setEnemyOwned(3, new OwlEnemy(250, 0, 3));
            level->setEnemyOwned(4, new OwlEnemy(550, 0, 3));
         
            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(700, 90);
            gems[eCount + 1].spawn(100, 170); 

          }
          else if(lvl == 6)
          {
             player->setSpawnPosition(50, 230);
             if (player2) player2->setSpawnPosition(100, 230);

            level = new LevelConfig(5, 5);
            level->setPlatform(1, platform(600, 100));
            level->setPlatform(2, platform(0, 200, 0.7f));
            level->setPlatform(3, platform(500, 310, 0.3f));
           level->setPlatform(0, platform(100, 400));

            level->setPlatform(4, platform(0, 550, 1, 0.4f));



            level->setEnemyOwned(0, new BotomEnemy(50, 0, 2));
            level->setEnemyOwned(1, new BotomEnemy(470, 0, 3));
            level->setEnemyOwned(2, new OwlEnemy(250, 0, 3));
            level->setEnemyOwned(3, new OwlEnemy(550, 0, 3));
          level->setEnemyOwned(4, new TornadoEnemy());
            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(700, 90);
            gems[eCount + 1].spawn(100, 170); 

          }
          else if(lvl == 7)
          {
           player->setSpawnPosition(50, 230);
           if (player2) player2->setSpawnPosition(100, 230);

            level = new LevelConfig(5, 5);
            level->setPlatform(1, platform(600, 100));
            level->setPlatform(2, platform(0, 200, 0.7f));
            level->setPlatform(3, platform(200, 310, 0.7f));
           level->setPlatform(0, platform(0, 400));

            level->setPlatform(4, platform(0, 550, 1, 0.4f));



            level->setEnemyOwned(0, new BotomEnemy(50, 0, 2));
            level->setEnemyOwned(1, new BotomEnemy(470, 0, 3));
            level->setEnemyOwned(2, new OwlEnemy(250, 0, 3));
            level->setEnemyOwned(3, new OwlEnemy(550, 0, 3));
          level->setEnemyOwned(4, new TornadoEnemy());
            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(700, 90);
            gems[eCount + 1].spawn(100, 170); 

          }
          else if(lvl == 8)
          {

              player->setSpawnPosition(50, 230);
              if (player2) player2->setSpawnPosition(100, 230);

            level = new LevelConfig(6, 5);
            level->setPlatform(1, platform(600, 100));
            level->setPlatform(2, platform(0, 200, 0.7f));
            level->setPlatform(3, platform(500, 350));
           level->setPlatform(0, platform(0, 350));

            level->setPlatform(4, platform(0, 550, 1, 0.4f));



            level->setEnemyOwned(0, new BotomEnemy(50, 0, 4));
            level->setEnemyOwned(1, new BotomEnemy(470, 0, 4));
            level->setEnemyOwned(2, new OwlEnemy(250, 0, 4));
            level->setEnemyOwned(3, new OwlEnemy(550, 0, 4));
          level->setEnemyOwned(4, new TornadoEnemy());
        level->setEnemyOwned(5, new TornadoEnemy(400,0,4));

            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(700, 90);
            gems[eCount + 1].spawn(100, 170); 

          }
          else if(lvl == 9)
          {
            player->setSpawnPosition(50, 230);
            if (player2) player2->setSpawnPosition(100, 230);

            level = new LevelConfig(4, 5);
            level->setPlatform(0, platform(50, 230));
            level->setPlatform(1, platform(450, 230));
            level->setPlatform(2, platform(0, 350, 0.4f));
            level->setPlatform(3, platform(500, 380 , 0.4f));
            level->setPlatform(4, platform(0, 550, 1, 0.4f));




            level->setEnemyOwned(0, new BotomEnemy(50, 0, 4));
            level->setEnemyOwned(1, new BotomEnemy(470, 0, 4));
            level->setEnemyOwned(2, new OwlEnemy(250, 0, 4));
            level->setEnemyOwned(3, new OwlEnemy(550, 0, 4));
          level->setEnemyOwned(4, new TornadoEnemy());
        level->setEnemyOwned(5, new TornadoEnemy(400,0,4));

            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(700, 90);
            gems[eCount + 1].spawn(100, 170); 

          }
          else if(lvl == 10)
          {
            player->setSpawnPosition(50, 230);
            if (player2) player2->setSpawnPosition(100, 230);

            level = new LevelConfig(4, 5);
           level->setPlatform(0, platform(0, 240));
            level->setPlatform(1, platform(600, 240));
            level->setPlatform(2, platform(0, 380));
            level->setPlatform(3, platform(600, 380, 0.7f));

            level->setPlatform(4, platform(0, 550, 1, 0.4f));



            level->setEnemyOwned(0, new BotomEnemy(50, 0, 2));
            level->setEnemyOwned(1, new BotomEnemy(470, 0, 3));
            level->setEnemyOwned(2, new Gamikichi(250, 650, 0));
            level->setEnemyOwned(3, new OwlEnemy(250, 0, 3));
        

            Gem* gems = level->getGemsArray();
            int eCount = level->getEnemyCount();
            gems[eCount].spawn(100, 90);
            gems[eCount + 1].spawn(700, 90);
          }

          else {
              currentLevel = 1;
          }
    }

    bool skipLevelRequested = false;

    void handleInput(sf::Event& event) {
        Entity::handleHitboxToggle(event);
        player->handleEvent(event);
        if (isMultiplayer && player2) player2->handleEvent(event);

        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::N) {
            skipLevelRequested = true;
        }
    }

    void update() {
        if (skipLevelRequested) {
            skipLevelRequested = false;
            nextLevel();
            return;
        }

        if (!level) return;

        player->handleInput();
        if (isMultiplayer && player2) player2->handleInput();

    platform* p = level->getPlatforms();
    int pCount = level->getPlatformCount();

    Enemy** e  = level->getEnemies();
    int eCount = level->getEnemyCount();

    player->apply_gravity(p, pCount);
    player->check_collision_enemy(e, eCount);
    player->updateProjectiles(p, pCount, e, eCount);

    if (isMultiplayer && player2) {
        player2->apply_gravity(p, pCount);
        player2->check_collision_enemy(e, eCount);
        player2->updateProjectiles(p, pCount, e, eCount);
    }

    for (int i = 0; i < eCount; i++) {
        if (e[i] && (e[i]->getLife() > 0 || e[i]->getIsDying())) {
            e[i]->move(p, pCount, level, player);
        }
    }

    Gem* gems = level->getGemsArray();
    int initialCount = level->getInitialEnemyCount();
    for (int i = 0; i < initialCount; i++) {
        if (e[i]) {
            e[i]->dropGem(gems[i]);
        }
    }

    for (int i = 0; i < initialCount + 2; i++) {
        if (gems[i].getIsActive()) {
            if (gems[i].checkCollision(player->getEntityBounds())) {
                player->addGem();
                gems[i].setIsActive(false);
            } else if (isMultiplayer && player2 && gems[i].checkCollision(player2->getEntityBounds())) {
                player2->addGem();
                gems[i].setIsActive(false);
            }
        }
    }

    goToNextLevel();
    
    bonusManager.update(player, isMultiplayer ? player2 : nullptr); 

    if (isMultiplayer && player2) {
        if (player->getLives() <= 0 && player2->getLives() <= 0) {
            resetGame();
            GameStateController::currentState = LOSE;
        }
    } else {
        if (player->getLives() <= 0) {
            resetGame();
            GameStateController::currentState = LOSE;
        }
    }
}

    void resetGame() {
        currentLevel = 1;
        player->resetPlayer();
        if (player2) player2->resetPlayer();
        setBG();
        loadLevel(currentLevel);
    }

    void draw(sf::RenderWindow* window) {
        if (!level) return;

        window->draw(bgSprite);

        for (int i = 0; i < level->getPlatformCount(); i++)
            level->getPlatform(i).draw_platform(*window);

        for (int i = 0; i < level->getEnemyCount(); i++) {
            Enemy* enemy = level->getEnemy(i);
            if (enemy)
                enemy->draw_enemy(*window);
        }

        Gem* gems = level->getGemsArray();
        for (int i = 0; i < level->getInitialEnemyCount() + 2; i++) {
            gems[i].draw_gem(*window);
        }

        player->drawProjectiles(*window);
        if (isMultiplayer && player2) player2->drawProjectiles(*window);
        
        levelDisplay.setString("Level " + to_string(currentLevel));
        sf::FloatRect textBounds = levelDisplay.getLocalBounds();
        levelDisplay.setOrigin(textBounds.left + textBounds.width / 2.0f, 0);
        levelDisplay.setPosition(400, 10);
        window->draw(levelDisplay);
        
        if (player->getLives() > 0) player->player_draw(*window);
        if (isMultiplayer && player2 && player2->getLives() > 0) player2->player_draw(*window);
        
        if (bonusManager.isActive()) {
            bonusManager.draw(*window);
        }
    }

    void nextLevel() {
        currentLevel++;
        bonusTriggered = false;
        if (currentLevel > 10) {
            GameStateController::currentState = WIN;
            currentLevel = 1;
        }
        setBG();
        loadLevel(currentLevel);
    }

    snowbro* getPlayer() { return player; }
    snowbro* getPlayer2() { return player2; }
    int getCurrentLevel() const { return currentLevel; }
};