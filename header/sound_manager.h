#pragma once
#include <iostream>
#include <SFML/Audio.hpp>

class SoundManager {
private:
    static bool isMuted;
    static sf::Sound sound;
    static sf::SoundBuffer buffer;
    static sf::Music music;

public:
    static void setMuted(bool mute) {
        isMuted = mute;
        if (isMuted) {
            sound.stop();
            music.stop();
        }
    }

    static bool getIsMuted() {
        return isMuted;
    }

    static void toggleMute() {
        setMuted(!isMuted);
    }

    static void playSound(std::string path, bool play) {
        if (isMuted) return;

        if (play) {
            if (sound.getStatus() == sf::Sound::Playing) return;

            if (buffer.loadFromFile(path)) {
                sound.setBuffer(buffer);
                sound.play();
            }
        } else {
            sound.stop();
        }
    }

    static void playMusic(std::string path, bool loop = true) {
        if (isMuted) return;

        if (music.getStatus() == sf::Music::Playing) return;

        if (music.openFromFile(path)) {
            music.setLoop(loop);
            music.play();
        }
    }

    static void stopMusic() {
        music.stop();
    }
};

bool SoundManager::isMuted = false;
sf::Sound SoundManager::sound;
sf::SoundBuffer SoundManager::buffer;
sf::Music SoundManager::music;
