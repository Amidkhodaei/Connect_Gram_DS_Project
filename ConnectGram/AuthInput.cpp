#include "AuthInput.h"

#include "myvector.h"
#include "UserManager.h"

AuthInput &AuthInput::getInstance() {
    static AuthInput instance;
    return instance;
}

void AuthInput::signup(const string &input) {
    MyVector<string> tokens;
    string token;
    for (int i = 0 ; i < input.length(); i++) {
        if (input[i] == ' ') {
            tokens.push_back(token);
            token.clear();
        }
        else {
            token += input[i];
        }
    }
    if (tokens.size() != 3)
        throw Sign_Up_Exception("Invalid Input! Hint: signup [username] [password]");
    else {
        MyVector<string> data;
        data.push_back(tokens[1]);
        data.push_back(tokens[2]);
        UserManager::getInstance().SignUp(data);
    }
}

LocalUser AuthInput::login(const string &input) {
    MyVector<string> tokens;
    string token;
    for (int i = 0 ; i < input.length(); i++) {
        if (input[i] == ' ') {
            tokens.push_back(token);
            token.clear();
        }
        else {
            token += input[i];
        }
    }
    if (tokens.size() != 3)
        throw Login_Exception("Invalid Input! Hint: login [username] [password]");
    else {
        MyVector<string> data;
        data.push_back(tokens[1]);
        data.push_back(tokens[2]);
        return UserManager::getInstance().Login(data);;
    }
}

MyVector<string> AuthInput::search_user(const string &input) {
    MyVector<string> tokens;
    string token;
    for (int i = 0 ; i < input.length(); i++) {
        if (input[i] == ' ') {
            tokens.push_back(token);
            token.clear();
        }
        else {
            token += input[i];
        }
    }
    if (tokens.size() != 2) {
        throw invalid_argument("Invalid Input! Hint: search_user [prefix]");
    }
    else {
        return UserManager::getInstance().Search_Prefix(tokens[1]);
    }
}
