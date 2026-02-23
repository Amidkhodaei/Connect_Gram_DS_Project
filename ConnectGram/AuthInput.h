#ifndef AUTHINPUT_H
#define AUTHINPUT_H
#include <string>

#include "LocalUser.h"
#include "UserManager.h"

using namespace std;

class AuthInput {
    AuthInput() = default;
    ~AuthInput() = default;

    AuthInput(const AuthInput&) = delete;
    AuthInput& operator=(const AuthInput&) = delete;

public:
    static AuthInput& getInstance();
    static void signup(const string& input);
    static LocalUser login(const string& input);
    static MyVector<string> search_user(const string &input);
};



#endif //AUTHINPUT_H
