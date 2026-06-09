#pragma once
#include "enemy.h"
#include "platform.h"
#include "gem.h"

class LevelConfig {
private:
    static const int MAX_ENEMIES = 64;
    static const int MAX_GEMS    = 66;

    Enemy*   enemies[MAX_ENEMIES];
    platform* platforms;

    int initialEnemyCount;
    int totalEnemyCount;
    int numPlatforms;
    Gem gems[MAX_GEMS];

public:
    LevelConfig(int eCount, int pCount)
        : initialEnemyCount(eCount), totalEnemyCount(eCount), numPlatforms(pCount)
    {
        for (int i = 0; i < MAX_ENEMIES; i++)
            enemies[i] = nullptr;

        platforms = new platform[numPlatforms];
    }

    ~LevelConfig() {
        for (int i = 0; i < totalEnemyCount; i++)
            delete enemies[i];
        delete[] platforms;
    }

    void setEnemyOwned(int i, Enemy* e) {
        if (i >= 0 && i < initialEnemyCount) {
            delete enemies[i];
            enemies[i] = e;
        }
    }

    void addDynamicEnemy(Enemy* e) {
        if (totalEnemyCount < MAX_ENEMIES) {
            enemies[totalEnemyCount] = e;
            totalEnemyCount++;
        }
    }

    void setPlatform(int i, const platform& p) {
        if (i >= 0 && i < numPlatforms)
            platforms[i] = p;
    }

    Enemy* getEnemy(int i) const {
        if (i >= 0 && i < totalEnemyCount)
            return enemies[i];
        return nullptr;
    }

    platform& getPlatform(int i) {
        return platforms[i];
    }

    int getEnemyCount()        const { return totalEnemyCount; }
    int getInitialEnemyCount() const { return initialEnemyCount; }
    int getPlatformCount()     const { return numPlatforms; }

    platform* getPlatforms() { return platforms; }
    Enemy**   getEnemies()   { return enemies; }

    Gem* getGemsArray() { return gems; }
};