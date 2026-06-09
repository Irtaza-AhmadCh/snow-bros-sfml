#pragma once
#include <fstream>
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <iomanip>
#include "entity.h"
#include "controller.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <ctime>


using namespace std; 

struct User {
  long created_at;
  string email;
  string username;
  string password_hash;
  int user_id;

};


class UserManager {
private:
    User* users;
    int count = 0;


public:
    UserManager() {
       readUsersCount();
        users = new User[count];
        readUsers();
    }

    ~UserManager() {
    delete[] users;
}

string hashPassword(const string& password ) {
    string combined = password + "rayyan";
   unsigned long long hash = 53;

   for (char c : combined) {
        hash = (hash * 33)  + c;
    }

    string hashed = to_string(hash);

    return hashed;
}

 bool verifyPassword(const string& password,
   const string& storedHash) {
    return hashPassword(password) == storedHash;
}

   void readUsersCount() {
    count = 0;
        ifstream fin("users.txt");
    if (!fin.is_open()) {
        return;
    }

    string line;
    while (getline(fin, line)) {
        count++;
    }
        fin.close();
}



    void readUsers() {
            ifstream fin("users.txt");
    
        if (!fin.is_open()) {
            return;
        }
int i =0;
        string line;
        while ( getline(fin, line) && i < count) {
        
            stringstream ss(line);
            string temp;

            getline(ss, temp, '|');
            users[i].user_id = stoi(temp);

            getline(ss, users[i].username, '|');

            getline(ss, users[i].email, '|');

            getline(ss, users[i].password_hash, '|');

            getline(ss, temp, '|');
            users[i].created_at = stoi(temp);
i++;
         
        }
        fin.close();
    }



    void addUser(string username, string password ,  string email = "") {
      

        string password_hash = hashPassword(password);
       ofstream fout("users.txt", ios::app);
       if (!fout.is_open()) {
           return;
       }
       fout << count << "|" << username << "|" << email << "|" 
       << password_hash << "|" << time(0) << endl;
       fout.close();
       count++;

       delete[] users;
       users = new User[count];
        readUsers();
    }


     User* getUserByUsername(const string& username) {
        for (int i = 0; i < count; i++) {
            if (users[i].username == username) {
                return &users[i];
            }
        }
        return nullptr;
    }


    bool login(const string& username, const string& password) {
        User* user = getUserByUsername(username);
        if (user == nullptr) {
            return false;
        }
        return verifyPassword(password, user->password_hash);
    }
};



class AuthUI : public Entity {
private:
    UserManager um;
int activeField = 0;
    sf::Font font;

    string usernameInput = "";
    string passwordInput = "";
    string emailInput = "";

    bool isLoginScreen = true;
    bool showError = false;
    string errorMsg = "";

    bool activeUsername = true;
    bool activePassword = false;
    bool activeEmail = false;

    string currentUsername = "";
    int currentUserId = -1;

public:
    AuthUI()
        : Entity("assets/gbg.png", 0, 0, 1.0f, 1.0f) {

        font.loadFromFile("fonts/font.ttf");
    }

    void handleInput(sf::Event& event) {
        if (event.type == sf::Event::TextEntered) {
            char c = static_cast<char>(event.text.unicode);

            if (c == '\b') {
                if (activeUsername && !usernameInput.empty())
                    usernameInput.pop_back();
                else if (activePassword && !passwordInput.empty())
                    passwordInput.pop_back();
                else if (activeEmail && !emailInput.empty())
                    emailInput.pop_back();
            }
            else if (c >= 32 && c <= 126) {
                if (activeUsername)
                    usernameInput += c;
                else if (activePassword)
                    passwordInput += c;
                else if (!isLoginScreen && activeEmail)
                    emailInput += c;
            }
        }
    }

    bool tryLogin() {
        if (um.login(usernameInput, passwordInput)) {
            User* u = um.getUserByUsername(usernameInput);
            if (u) {
                currentUsername = u->username;
                currentUserId = u->user_id;
            }
            showError = false;
            errorMsg = "Login Success!";
            return true;
        }
        else {
            showError = true;
            errorMsg = "Invalid username or password!";
            return false;
        }
    }

    bool tryRegister() {
        if (usernameInput.empty() || passwordInput.empty()) {
            showError = true;
            errorMsg = "Fields cannot be empty!";
            return false;
        }

          if (um.getUserByUsername(usernameInput) != nullptr) {
            showError = true;
            errorMsg = "User already exists!";
            return false;
        }

        um.addUser(usernameInput, passwordInput, emailInput);
        User* u = um.getUserByUsername(usernameInput);
        if (u) {
            currentUsername = u->username;
            currentUserId = u->user_id;
        }
        showError = false;
        errorMsg = "User Registered Successfully!";
        return true;
    }

    void toggleScreen() {
        isLoginScreen = !isLoginScreen;

        usernameInput = "";
        passwordInput = "";
        emailInput = "";

        showError = false;
        errorMsg = "";
    }

    void drawUI(sf::RenderWindow& window) {
        drawEntity(window);

        sf::Text title;
        title.setFont(font);
        title.setCharacterSize(40);
        title.setFillColor(sf::Color::White);
        title.setPosition(350, 140);

        if (isLoginScreen)
            title.setString("LOGIN");
        else
            title.setString("REGISTER");

        window.draw(title);

        drawField(window, "Username: " + usernameInput, 200);

        string hiddenPass(passwordInput.size(), '*');
        drawField(window, "Password: " + hiddenPass, 260);

        if (!isLoginScreen)
            drawField(window, "Email: " + emailInput, 320);

        if (showError) {
            sf::Text error;
            error.setFont(font);
            error.setCharacterSize(25);
            error.setFillColor(sf::Color::Red);
            error.setString(errorMsg);
            error.setPosition(200, 400);
            window.draw(error);
        }

        sf::Text hint;
        hint.setFont(font);
        hint.setCharacterSize(20);
        hint.setFillColor(sf::Color::Cyan);
        hint.setPosition(200, 500);

        if (isLoginScreen)
            hint.setString("Press TAB to switch to REGISTER | ENTER to Login");
        else
            hint.setString("Press TAB to switch to LOGIN | ENTER to Register");

        window.draw(hint);
    }

    void drawField(sf::RenderWindow& window, string text, float y) {
        sf::Text t;
        t.setFont(font);
        t.setCharacterSize(30);
        t.setFillColor(sf::Color::White);
        t.setPosition(200, y);
        t.setString(text);
        window.draw(t);
    }

    int getCurrentUserId() const { return currentUserId; }
    string getCurrentUsername() const { return currentUsername; }
    Input handleEvent(sf::Event& event) {

        handleInput(event);

        if (event.type == sf::Event::KeyPressed) {

            if (event.key.code == sf::Keyboard::Tab) {
                toggleScreen();
            }
            bool loginSuccess = false, registerSuccess = false;
            if (event.key.code == sf::Keyboard::Enter) {
                if (isLoginScreen)
                   loginSuccess =  tryLogin();
                 
                
                else
                     registerSuccess = tryRegister();
                    
               
                 if (loginSuccess || registerSuccess  ){
                      return LOGIN_SUCCESS;
                  } 
            }

           if (event.key.code == sf::Keyboard::Down) {
    activeField++;
    if (isLoginScreen) {
        activeField %= 2; 
    } else {
        activeField %= 3;
    }
}

if (event.key.code == sf::Keyboard::Up) {
    activeField--;
    if (activeField < 0) {
        activeField = isLoginScreen ? 1 : 2;
    }
}


activeUsername = (activeField == 0);
activePassword = (activeField == 1);
activeEmail    = (activeField == 2 && !isLoginScreen);
        }
        return NONE;
    }
};