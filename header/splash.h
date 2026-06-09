#pragma once
#include <fstream>
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <iomanip>
#include "entity.h"
#include <iostream>
#include <sstream>
#include <ctime>

using namespace std;


class SplashScreen :  public Entity  {
private:
int timer = 200;

public:
    SplashScreen() : Entity("assets/splash.png", 0, 0, 1.0f, 1.0f) {
    };

    bool isDone() const {
        return  timer <=0;
    }

    void show(sf::RenderWindow& window) {
        drawEntity(window);
        timer--;
 }


    ~SplashScreen(){};

   
};