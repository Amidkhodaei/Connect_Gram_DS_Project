#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H
#include <exception>
#include <string>

using namespace std;

class Sign_Up_Exception : public exception {
    string msg;

public:
    Sign_Up_Exception(string message) : msg(message) {}
    const char* what() const noexcept override {return msg.c_str();}
};

class Login_Exception : public exception {
    string msg;

public:
    Login_Exception(string message) : msg(message) {}
    const char* what() const noexcept override {return msg.c_str();}
};

class Following_Exception : public exception {
    string msg;

public:
    Following_Exception(string message) : msg(message) {}
    const char* what() const noexcept override {return msg.c_str();}
};

class Post_Exception : public exception {
    string msg;

public:
    Post_Exception(string message) : msg(message) {}
    const char* what() const noexcept override {return msg.c_str();}
};

class myvector_exception : public exception {
    string msg;

public:
    myvector_exception(string message) : msg(message) {}
    const char* what() const noexcept override {return msg.c_str();}
};

class myhashtable_exception : public exception {
    string msg;

public:
    myhashtable_exception(string message) : msg(message) {}
    const char* what() const noexcept override {return msg.c_str();}
};
#endif //EXCEPTIONS_H
