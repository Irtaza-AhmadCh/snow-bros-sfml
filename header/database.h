#pragma once
#include <fstream>
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include "entity.h"
#include <iostream>
#include <sstream>
#include <ctime>

using namespace std;

struct highScore {
    int recorded_at;
    string level_reached;
    string user_id;
    int score;
    int entry_id;
};

class Leaderboard {
protected:
    highScore hs[10];
    int count = 0;

public:
    Leaderboard() {
        readLeaderboard();
    }

    void sortLeaderboard() {
        for (int i = 0; i < count - 1; i++) {
            for (int j = i + 1; j < count; j++) {
                if (hs[j].score > hs[i].score) {
                    swap(hs[i], hs[j]);
                }
            }
        }
    }

    void addToLeaderboard( string level_reached , string user_id ,
         int newScore ,int recorded_at = time(0) ) {
        readLeaderboard(); 

        int existingIndex = -1;
        for (int i = 0; i < count; i++) {
            if (hs[i].user_id == user_id) {
                existingIndex = i;
                break;
            }
        }

        if (existingIndex != -1) {
            if (newScore > hs[existingIndex].score) {
                hs[existingIndex].score = newScore;
                hs[existingIndex].level_reached = level_reached;
                hs[existingIndex].recorded_at = recorded_at;
            }
        } else {
            if (count < 10) {
                hs[count].user_id = user_id;
                hs[count].score = newScore;
                hs[count].recorded_at = recorded_at;
                hs[count].level_reached = level_reached;
                hs[count].entry_id = count;
                count++;
            }
            else if (newScore > hs[count - 1].score) {
                hs[count - 1].user_id = user_id;
                hs[count - 1].entry_id = count;
                hs[count - 1].score = newScore;
                hs[count - 1].recorded_at = recorded_at;
                hs[count - 1].level_reached = level_reached;
            }
        }

        sortLeaderboard();

        ofstream fout("highscores.txt");
        if (fout.is_open()) {
            for (int i = 0; i < count; i++) {
                fout << hs[i].entry_id << "|" << hs[i].user_id << "|" << hs[i].recorded_at << "|" <<
                 hs[i].level_reached << "|" << hs[i].score << endl;
            }
            fout.close();
        }
    }

    void readLeaderboard() {
        count = 0;
        ifstream fin("highscores.txt");
        if (!fin.is_open()) {
            return;
        }

        string line;
        while (count < 10 && getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string temp;

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            hs[count].entry_id = stoi(temp);

            if (!getline(ss, hs[count].user_id, '|')) continue;

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            hs[count].recorded_at = stoi(temp);

            if (!getline(ss, hs[count].level_reached, '|')) continue;

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            hs[count].score = stoi(temp);

            count++;
        }
        fin.close();
    }

    int getCount() { return count; }
    highScore* getHs() { return hs; }
};




class LeaderboardUI :  public Entity {
private:
     Leaderboard lb;
    bool fontLoaded = false;
       sf::Font font;
   
   

public:
   LeaderboardUI() : Entity("assets/lb.png", 0, 0, 1.0f, 1.0f) {
      
    lb.readLeaderboard();
    font.loadFromFile("fonts/font.ttf");

    }

    void drawLeaderboard(sf::RenderWindow& window) {
        drawEntity(window); 
        drawAllScores(window);  
    }

    void drawAllScores(sf::RenderWindow& window) {
    int n = lb.getCount();
    highScore* hsArray = lb.getHs();

    for (int i = 0; i < n; i++) {
        sf::Text text;
        text.setFont(font);
        text.setString(
            to_string(i + 1) + "     " +
            hsArray[i].user_id + "     " +
            to_string(hsArray[i].score) + "     " +
            hsArray[i].level_reached
        );
        text.setCharacterSize(30);
        text.setFillColor(sf::Color::White);
        text.setPosition(100, 150 + i * 40);

        window.draw(text);
    }
}

    void updateLeaderboard(string level, string user, int score) {
        lb.addToLeaderboard(level, user, score);
    }

};
