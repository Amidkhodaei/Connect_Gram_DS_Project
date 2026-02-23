#ifndef LOCALUSER_H
#define LOCALUSER_H
#include <string>
#include "Exceptions.h"
#include "myqueue.h"
#include "myset.h"
#include "myvector.h"
#include "UserManager.h"
//#include "UserManager.h"

using namespace std;

class LocalUser {
    int Id;
    string UserName;

    MySet<int> Following;
    MyQueue SearchHistory;
public:
    LocalUser(int id, string username);
    ~LocalUser() = default;

    void AddFollowing(int username_id);
    void Follow(string username);
    void Unfollow(string username);
    void Post(const string& content);
    void Like(int postid);
    void Unlike(int postid);
    MyVector<pair<pair<string, double>, pair<string, time_t>>> Show_Feed();
    string smart_search(const string& search_name);
    void Add_search(const string& search_name);
    MyVector<string> GetHistory();

    MyVector<string> Suggest_friends();
};



#endif //LOCALUSER_H
