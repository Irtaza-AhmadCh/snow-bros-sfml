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


struct PlayerProgress {
    int progress_id;
    int user_id;
    int current_level;
    int lives_remaining;
    int gem_count;
    int high_score;
    long last_updated;
};


class ProgressManager {
private:
    PlayerProgress* progressList;
    int count = 0;

public:
    ProgressManager() {
        readCount();
        progressList = new PlayerProgress[count];
        readAll();
    }

    ~ProgressManager() {
        delete[] progressList;
    }

    void readCount() {
        count = 0;
        ifstream fin("player_progress.txt");
        if (!fin.is_open()) return;

        string line;
        while (getline(fin, line)) {
            if (!line.empty())
                count++;
        }
        fin.close();
    }

    void readAll() {
        ifstream fin("player_progress.txt");
        if (!fin.is_open()) return;

        string line;
        int i = 0;

        while (getline(fin, line) && i < count) {
            if (line.empty()) continue;
            stringstream ss(line);
            string temp;

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            progressList[i].progress_id = stoi(temp);

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            progressList[i].user_id = stoi(temp);

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            progressList[i].current_level = stoi(temp);

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            progressList[i].lives_remaining = stoi(temp);

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            progressList[i].gem_count = stoi(temp);

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            progressList[i].high_score = stoi(temp);

            if (!getline(ss, temp, '|') || temp.empty()) continue;
            progressList[i].last_updated = stol(temp);

            i++;
        }

        fin.close();
    }

    void createProgress(int user_id) {
        ofstream fout("player_progress.txt", ios::app);
        if (!fout.is_open()) return;

        int randomId = rand() % 900000 + 100000;
        fout << randomId << "|"
             << user_id << "|"
             << 1 << "|"
             << 3 << "|"
             << 0 << "|"
             << 0 << "|"
             << time(0) << endl;

        fout.close();

        count++;

        delete[] progressList;
        progressList = new PlayerProgress[count];
        readAll();
    }

    PlayerProgress* getByUserId(int user_id) {
        for (int i = 0; i < count; i++) {
            if (progressList[i].user_id == user_id) {
                return &progressList[i];
            }
        }
        return nullptr;
    }

    void updateProgress(int user_id,
                        int level,
                        int lives,
                        int gems,
                        int score) {

        PlayerProgress* p = getByUserId(user_id);
        if (p == nullptr) return;

        p->current_level = level;
        p->lives_remaining = lives;
        p->gem_count = gems;

        if (score > p->high_score)
            p->high_score = score;

        p->last_updated = time(0);

        saveAll();
    }

    void resetProgress(int user_id, int gems) {
        PlayerProgress* p = getByUserId(user_id);
        if (p == nullptr) return;

        p->current_level = 1;
        p->lives_remaining = 3;
        p->gem_count = gems;
        p->high_score = 0;
        p->last_updated = time(0);

        saveAll();
    }

    void saveAll() {
        ofstream fout("player_progress.txt");
        if (!fout.is_open()) return;

        for (int i = 0; i < count; i++) {
            fout << progressList[i].progress_id << "|"
                 << progressList[i].user_id << "|"
                 << progressList[i].current_level << "|"
                 << progressList[i].lives_remaining << "|"
                 << progressList[i].gem_count << "|"
                 << progressList[i].high_score << "|"
                 << progressList[i].last_updated << endl;
        }

        fout.close();
    }
};