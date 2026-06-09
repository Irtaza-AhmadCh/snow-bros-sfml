#include <SFML/Graphics.hpp>
#include <iostream> 
#include <cstdlib>
#include <ctime>
#include "header/game.h"
#include "header/database.h"
#include "header/user.h"
#include "header/user_session.h"
#include "header/splash.h"
#include "header/controller.h"
#include "header/menu.h"
#include "header/shop.h"
#include "header/pause.h"
#include "header/user_session.h"
#include "header/level_select.h"
#include "header/win_screen.h"
#include "header/lose_screen.h"
#include "header/sound_manager.h"



using namespace std;

int main() {
    srand((time(0)));


    sf::RenderWindow window(sf::VideoMode(800, 600), "Testing Platform");
    window.setFramerateLimit(60);
    
    Game game;
    LeaderboardUI l;
    AuthUI auth1;
    AuthUI auth2;
    SplashScreen splash;
    MenuUI menu;
    ShopUI shop;
    PauseUI pause;
    SettingsUI settings;
    LevelSelectUI levelSelect;
    WinScreenUI winScreen;
    LoseScreenUI loseScreen;
    ProgressManager pm;
    SoundManager sm;
    sm.setMuted(false);

GameStateController g;
bool isMultiplayerSelect = false;
bool isShopP2 = false;

    while (window.isOpen()) {
        sf::Event event;
        Input input = NONE;

        sm.playMusic("sounds/Sounds/snow_bros_theme_02.ogg", true);
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            
            if (g.getState() == MENU) {
                Input menuInput = menu.handleEvent(event);
                if (menuInput != NONE) {
                    input = menuInput;
                }
            } else if (g.getState() == AUTH) {
                Input authInput = auth1.handleEvent(event);
                if (authInput == LOGIN_SUCCESS && isMultiplayerSelect) {
                    input = LOGIN_SUCCESS_MULTI;
                } else if (authInput != NONE) {
                    input = authInput;
                }
            } else if (g.getState() == AUTH_P2) {
                Input authInput = auth2.handleEvent(event);
                if (authInput == LOGIN_SUCCESS) {
                    input = LOGIN_SUCCESS_P2;
                } else if (authInput != NONE) {
                    input = authInput;
                }
            } else if (g.getState() == LEVEL_SELECT) {
                Input lsInput = levelSelect.handleEvent(event);
                if (lsInput != NONE) {
                    input = lsInput;
                }
            } else if (g.getState() == GAME) {
                game.handleInput(event);
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Backspace) {
                        input = GAME_OVER;
                    }
                    if (event.key.code == sf::Keyboard::P) {
                        input = PAUSE_CLICK;
                    }
                }
            } else if (g.getState() == PAUSE) {
                Input pauseInput = pause.handleEvent(event);
                if (pauseInput != NONE) {
                    input = pauseInput;
                }
            } else if (g.getState() == SETTINGS) {
                Input settingsInput = settings.handleEvent(event);
                if (settingsInput != NONE) {
                    input = settingsInput;
                }
            } else if (g.getState() == WIN) {
                Input winInput = winScreen.handleEvent(event);
                if (winInput != NONE) {
                    input = winInput;
                }
            } else if (g.getState() == LOSE) {
                Input loseInput = loseScreen.handleEvent(event);
                if (loseInput != NONE) {
                    input = loseInput;
                }
            } else if (event.type == sf::Event::KeyPressed) {
                if (g.getState() == SPLASH && event.key.code == sf::Keyboard::Enter) {
                    input = SPLASH_DONE;
                } else if ((g.getState() == LEADERBOARD || g.getState() == SHOP) && (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Backspace)) {
                    input = BACK_CLICK;
                }
            }



            
            if (g.getState() == SHOP) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Tab && isMultiplayerSelect) {
                    isShopP2 = !isShopP2;
                } else {
                    int userId = isShopP2 ? auth2.getCurrentUserId() : auth1.getCurrentUserId();
                    PlayerProgress* p = pm.getByUserId(userId);
                    
                    int dummyGems = 100;
                    int& gemRef = p ? p->gem_count : dummyGems;
                    
                    int result = shop.handleEvent(event, gemRef);
                    if (result >= 0) {
                        if (p) {
                            snowbro* activePlayer = isShopP2 ? game.getPlayer2() : game.getPlayer();
                            if (result == 0) { activePlayer->addLife(); }
                            else if (result == 1) { activePlayer->applySpeedBoost(); }
                            else if (result == 2) { activePlayer->applySnowballPower(); }
                            else if (result == 3) { activePlayer->applyDistanceIncrease(); }
                            else if (result == 4) { activePlayer->enableBalloonMode(); }
                            
                            pm.updateProgress(userId, p->current_level, activePlayer->getLives(), p->gem_count, p->high_score);
                        }
                    } else if (result == -2) {
                        input = BACK_CLICK;
                    }
                }
            }

            if (input == PLAY_1P_CLICK) {
                isMultiplayerSelect = false;
            } else if (input == PLAY_2P_CLICK) {
                isMultiplayerSelect = true;
            }

            if (input == EXIT_CLICK && (g.getState() == WIN || g.getState() == LOSE)) {
                window.close();
            }

            if (input != NONE) {
                if (input == LOGIN_SUCCESS || input == LOGIN_SUCCESS_P2) {
                    int userId1 = auth1.getCurrentUserId();
                    PlayerProgress* p1 = pm.getByUserId(userId1);
                    if (!p1) {
                        pm.createProgress(userId1);
                        p1 = pm.getByUserId(userId1);
                    }
                    if (p1) {
                        game.getPlayer()->setLives(p1->lives_remaining);
                        game.getPlayer()->setGems(p1->gem_count);
                        game.getPlayer()->setScore(p1->high_score); 
                        game.setCurrentLevel(p1->current_level);
                    }

                    if (isMultiplayerSelect && input == LOGIN_SUCCESS_P2) {
                        int userId2 = auth2.getCurrentUserId();
                        PlayerProgress* p2 = pm.getByUserId(userId2);
                        if (!p2) {
                            pm.createProgress(userId2);
                            p2 = pm.getByUserId(userId2);
                        }
                        if (p2 && game.getPlayer2()) {
                            game.getPlayer2()->setLives(p2->lives_remaining);
                            game.getPlayer2()->setGems(p2->gem_count);
                            game.getPlayer2()->setScore(p2->high_score); 
                        }
                    }
                    if (!isMultiplayerSelect || input == LOGIN_SUCCESS_P2) {
                        levelSelect.reset();
                    }
                } else if (input == NEW_GAME_CLICK) {
                    game.setMultiplayerMode(isMultiplayerSelect);
                    game.setCurrentLevel(1);
                    game.getPlayer()->setScore(0);
                    game.getPlayer()->setLives(3);
                    int userId1 = auth1.getCurrentUserId();
                    PlayerProgress* p1 = pm.getByUserId(userId1);
                    int gems1 = p1 ? p1->gem_count : 0;
                    game.getPlayer()->setGems(gems1);
                    pm.resetProgress(userId1, gems1);
                    if (isMultiplayerSelect && game.getPlayer2()) {
                        game.getPlayer2()->setScore(0);
                        game.getPlayer2()->setLives(3);
                        int userId2 = auth2.getCurrentUserId();
                        PlayerProgress* p2 = pm.getByUserId(userId2);
                        int gems2 = p2 ? p2->gem_count : 0;
                        game.getPlayer2()->setGems(gems2);
                        pm.resetProgress(userId2, gems2);
                    }
                } else if (input == CONTINUE_CLICK) {
                    game.setMultiplayerMode(isMultiplayerSelect);
                    int userId = auth1.getCurrentUserId();
                    PlayerProgress* p = pm.getByUserId(userId);
                    if (p) {
                        game.setCurrentLevel(p->current_level);
                        game.getPlayer()->setLives(p->lives_remaining);
                        game.getPlayer()->setGems(p->gem_count);
                        game.getPlayer()->setScore(p->high_score);
                    }
                    if (isMultiplayerSelect && game.getPlayer2()) {
                        int userId2 = auth2.getCurrentUserId();
                        PlayerProgress* p2 = pm.getByUserId(userId2);
                        if (p2) {
                            game.getPlayer2()->setScore(p2->high_score);
                            game.getPlayer2()->setLives(p2->lives_remaining); 
                            game.getPlayer2()->setGems(p2->gem_count);
                        } else {
                            game.getPlayer2()->setScore(0);
                            game.getPlayer2()->setLives(3);
                            game.getPlayer2()->setGems(0);
                        }
                    }
                } else if (input == LEVEL_SELECTED) {
                    game.setMultiplayerMode(isMultiplayerSelect);
                    game.setCurrentLevel(levelSelect.getSelectedLevel());
                    game.getPlayer()->setScore(0);
                    game.getPlayer()->setLives(3);
                    if (isMultiplayerSelect && game.getPlayer2()) {
                        game.getPlayer2()->setScore(0);
                        game.getPlayer2()->setLives(3);
                    }
                }
                g.updateState(input);
                input = NONE; 
            }
        }

        if (g.getState() == SPLASH) {
            if (splash.isDone()) {
                g.updateState(SPLASH_DONE);
            }
        } else if (g.getState() == GAME) {
            int oldLives = game.getPlayer()->getLives();
            int oldGems = game.getPlayer()->getGems();
            int oldScore = game.getPlayer()->getScore();
            
            int oldLives2 = isMultiplayerSelect && game.getPlayer2() ? game.getPlayer2()->getLives() : 0;
            int oldGems2 = isMultiplayerSelect && game.getPlayer2() ? game.getPlayer2()->getGems() : 0;
            int oldScore2 = isMultiplayerSelect && game.getPlayer2() ? game.getPlayer2()->getScore() : 0;

            int oldLevel = game.getCurrentLevel();

            game.update();

            int newLives = game.getPlayer()->getLives();
            int newGems = game.getPlayer()->getGems();
            int newScore = game.getPlayer()->getScore();
            
            int newLives2 = isMultiplayerSelect && game.getPlayer2() ? game.getPlayer2()->getLives() : 0;
            int newGems2 = isMultiplayerSelect && game.getPlayer2() ? game.getPlayer2()->getGems() : 0;
            int newScore2 = isMultiplayerSelect && game.getPlayer2() ? game.getPlayer2()->getScore() : 0;

            int newLevel = game.getCurrentLevel();
            
            if (newLives != oldLives || newGems != oldGems || newScore != oldScore || newLevel != oldLevel) {
                int userId = auth1.getCurrentUserId();
                pm.updateProgress(userId, newLevel, newLives, newGems, newScore);
                
                if (newLevel != oldLevel || input == GAME_OVER || g.getState() == LOSE) {
                    string username = auth1.getCurrentUsername();
                    string levelName = "Level " + to_string(oldLevel);
                    l.updateLeaderboard(levelName, username, newScore);
                }
            }

            if (isMultiplayerSelect && game.getPlayer2()) {
                if (newLives2 != oldLives2 || newGems2 != oldGems2 || newScore2 != oldScore2 || newLevel != oldLevel) {
                    int userId2 = auth2.getCurrentUserId();
                    pm.updateProgress(userId2, newLevel, newLives2, newGems2, newScore2);
                    
                    if (newLevel != oldLevel || input == GAME_OVER || g.getState() == LOSE) {
                        string username2 = auth2.getCurrentUsername();
                        string levelName = "Level " + to_string(oldLevel);
                        l.updateLeaderboard(levelName, username2, newScore2);
                    }
                }
            }
        }
       
        window.clear();

        switch (g.getState()) {
            case AUTH:
                auth1.drawUI(window);
                break;
            case AUTH_P2:
                auth2.drawUI(window);
                break;
            case SPLASH:
                splash.show(window);
                break;
            case MENU:
                menu.drawUI(window);
                break;
            case LEVEL_SELECT:
                levelSelect.drawUI(window);
                break;
            case GAME:
                game.draw(&window);
                break;
            case LEADERBOARD:
                l.drawLeaderboard(window);
                break;
            case SHOP:
                {
                    int userId = isShopP2 ? auth2.getCurrentUserId() : auth1.getCurrentUserId();
                    PlayerProgress* p = pm.getByUserId(userId);
                    int gems = p ? p->gem_count : 100;
                    shop.drawUI(window, gems, isShopP2);
                }
                break;
            case PAUSE:
                game.draw(&window);
                pause.drawUI(window);
                break;
            case SETTINGS:
                settings.drawUI(window);
                break;
            case WIN:
                winScreen.drawUI(window);
                break;
            case LOSE:
                loseScreen.drawUI(window);
                break;
        }

        window.display();    
    }

    return 0;
}