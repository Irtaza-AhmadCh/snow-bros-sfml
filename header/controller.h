#pragma once
#include <iostream>
using namespace std;

enum GameState {
    AUTH,
    SPLASH,
    MENU,
    LEVEL_SELECT,
    GAME,
    LEADERBOARD,
    SHOP,
    PAUSE,
    SETTINGS,
    WIN,
    LOSE,
    AUTH_P2
};

enum Input {
    NONE,
    LOGIN_SUCCESS,
    LOGIN_SUCCESS_MULTI,
    LOGIN_SUCCESS_P2,
    LOGIN_CLICK,
    SPLASH_DONE,
    PLAY_1P_CLICK,
    PLAY_2P_CLICK,
    LEADERBOARD_CLICK,
    SHOP_CLICK,
    BACK_CLICK,
    GAME_OVER,
    EXIT_CLICK,
    KEY_L,
    PAUSE_CLICK,
    RESUME_CLICK,
    SETTINGS_CLICK,
    QUIT_CLICK,
    NEW_GAME_CLICK,
    CONTINUE_CLICK,
    LEVEL_SELECTED
};


class GameStateController {
public:
    static GameState currentState;
    static GameState previousState;

    GameStateController() {
        currentState = SPLASH; 
        previousState = SPLASH;
    }

    void updateState(Input input) {
        GameState nextState = currentState;

        switch (currentState) {

            case AUTH:
                if (input == LOGIN_SUCCESS)
                    nextState = LEVEL_SELECT;
                else if (input == LOGIN_SUCCESS_MULTI)
                    nextState = AUTH_P2;
                break;

            case AUTH_P2:
                if (input == LOGIN_SUCCESS_P2)
                    nextState = LEVEL_SELECT;
                break;

            case LEVEL_SELECT:
                if (input == NEW_GAME_CLICK || input == CONTINUE_CLICK || input == LEVEL_SELECTED)
                    nextState = GAME;
                else if (input == BACK_CLICK)
                    nextState = MENU;
                break;

            case SPLASH:
                if (input == SPLASH_DONE)
                    nextState = MENU;
                break;

            case MENU:
                if (input == PLAY_1P_CLICK || input == PLAY_2P_CLICK)
                    nextState = AUTH;
                else if (input == LEADERBOARD_CLICK || input == KEY_L)
                    nextState = LEADERBOARD;
                else if (input == SHOP_CLICK)
                    nextState = SHOP;
                else if (input == SETTINGS_CLICK)
                    nextState = SETTINGS;
                else if (input == EXIT_CLICK)
                    exit(0);
                break;

            case GAME:
                if (input == GAME_OVER)
                    nextState = MENU;
                else if (input == LEADERBOARD_CLICK)
                    nextState = LEADERBOARD;
                else if (input == PAUSE_CLICK)
                    nextState = PAUSE;
                break;

            case PAUSE:
                if (input == BACK_CLICK || input == RESUME_CLICK || input == PAUSE_CLICK)
                    nextState = GAME;
                else if (input == SHOP_CLICK)
                    nextState = SHOP;
                else if (input == SETTINGS_CLICK)
                    nextState = SETTINGS;
                else if (input == QUIT_CLICK)
                    nextState = MENU;
                break;

            case SETTINGS:
                if (input == BACK_CLICK)
                    nextState = previousState;
                break;

            case LEADERBOARD:
                if (input == BACK_CLICK)
                    nextState = MENU;
                break;

            case SHOP:
                if (input == BACK_CLICK) {
                    nextState = previousState;
                    if (nextState == SHOP) nextState = MENU;
                }
                break;

            case WIN:
                if (input == BACK_CLICK || input == PLAY_1P_CLICK || input == PLAY_2P_CLICK)
                    nextState = MENU;
                break;
                
            case LOSE:
                if (input == BACK_CLICK)
                    nextState = MENU;
                break;
        }

        if (nextState != currentState) {
            previousState = currentState;
            currentState = nextState;
        }
    }

    GameState getState() const {
    return currentState;
}

};

GameState GameStateController::currentState = SPLASH;
GameState GameStateController::previousState = SPLASH;
