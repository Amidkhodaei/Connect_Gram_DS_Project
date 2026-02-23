#ifndef USERMANAGER_H
#define USERMANAGER_H
#include <string>
#include <algorithm>
#include "Exceptions.h"
#include "FileManager.h"
//#include "LocalUser.h"
#include "Trie.h"

class LocalUser;

using namespace std;

class UserManager {
    Trie trie_tree;

    UserManager();
    ~UserManager() = default;

    UserManager(const UserManager&) = delete;
    UserManager& operator=(const UserManager&) = delete;

    static string Encrypt(const string& str);

    static void Validate(MyVector<string> data);

    int Hamming_Distance(const string& s1, const string& s2);

    MyHashTable<int, MySet<int>> following; // <a, set<int>> a followed persons in set
    MyHashTable<int, MySet<int>> followers; // <a, set<int>> persons in set followed a
public:
    static UserManager& getInstance();

    static void SignUp(MyVector<string> data);
    static LocalUser Login(MyVector<string> data);
    MyVector<string> Search_Prefix(string prefix);
    static void Add_edge_to_follow(int user1, int user2);
    static void Remove_edge_from_follow(int user1, int user2);
    static int Get_Followers_Count(int userid) {return getInstance().followers[userid].size();}
    static string Smart_search(const string& search_name,const string& local_user_name);
    static MyVector<string> suggest_Friends(int userid);
};



#endif //USERMANAGER_H
