#include "UserManager.h"
#include <iostream>
#include <queue>

#include "LocalUser.h"

UserManager::UserManager() {
    FileManager::getInstance().LoadLikes();
    MyVector<string> users = FileManager::getInstance().getAllUsernames();
    for (auto u : users)
        trie_tree.insert(u);
}

UserManager &UserManager::getInstance() {
    static UserManager instance;
    return instance;
}

string UserManager::Encrypt(const string& str) {
    string result = str;
    int c = str[0] ^ str[str.length() - 1];
    c = abs(c);
    c %= 94;
    c += 33;
    result[0] = c;

    for (int i = 1; i < str.length(); i++) {
        c = str[i] ^ str[i - 1];
        c = abs(c);
        c %= 94;
        c += 33;
        result[i] = c;
    }
    return result;
}

void UserManager::Validate(MyVector<string> data) {
    if (data.size() != 2)
        throw Sign_Up_Exception("SignUp: not a valid input. Enter username and password without space!");

    string username = data[0];
    string password = data[1];
    for (int i = 0 ; i < username.size(); i++) {
        if (username[i] >= '0' && username[i] <= '9') {}
        else if (username[i] >= 'A' && username[i] <= 'Z') {}
        else if (username[i] >= 'a' && username[i] <= 'z') {}
        else if (username[i] == '_' || username[i] == '.') {}
        else {
            throw Sign_Up_Exception("SignUp: not a valid input for username! Hint: you can only use alphabet, number, underline(_) ans dot(.).");
        }
    }

    if (username.size() < 3 || username.size() > 20) {
        throw Sign_Up_Exception("SignUp: not a valid input for username! your username should between 3 and 20 character.");
    }

    if (password.size() < 6 )
        throw Sign_Up_Exception("SignUp: Week password! Your password should at least 6 character.");
}

void UserManager::SignUp(MyVector<string> data) {
    Validate(data);

    if (FileManager::getInstance().usernameExists(data[0]))
        throw Sign_Up_Exception("This username is already taken!");

    data[1] = Encrypt(data[1]);
    FileManager::getInstance().Save_User_File(data);

    UserManager::getInstance().trie_tree.insert(data[0]);
}

LocalUser UserManager::Login(MyVector<string> data) {
    Validate(data);

    if (!FileManager::getInstance().usernameExists(data[0])) {
        throw Login_Exception("There is no such username!");
    }

    data[1] = Encrypt(data[1]);
    MyVector<string> validated_data = FileManager::getInstance().getUser_data(data);
    if (data[1] != validated_data[2]) {
        throw Login_Exception("Invalid password, try again!");
    }

    LocalUser local_user(stoi(validated_data[0]), validated_data[1]);


    MyVector<int> Following = FileManager::getInstance().getFollowingByUsername(stoi(validated_data[0]));


    for (auto str : Following) {
        local_user.AddFollowing(str);
    }

    MyVector<string> search_history = FileManager::getInstance().getsearchhistory(stoi(validated_data[0]));

    for (auto str : search_history) {
        local_user.Add_search(str);
    }

    //cout << "passsss\n";

    return local_user;
}

MyVector<string> UserManager::Search_Prefix(string prefix) {
    return trie_tree.searchPrefix(prefix);
}

void UserManager::Add_edge_to_follow(int user1, int user2) {
    getInstance().following[user1].insert(user2);
    getInstance().followers[user2].insert(user1);
}

void UserManager::Remove_edge_from_follow(int user1, int user2) {
    getInstance().following[user1].erase(user2);
    getInstance().followers[user2].erase(user1);
}

int UserManager::Hamming_Distance(const string& s1,const string& s2) {
    if (s1.size() == s2.size()) {
        int result = 0;
        for (int i = 0; i < s1.size(); i++)
            if (tolower(s1[i]) != tolower(s2[i]))
                result++;
        return result;
    }
    else {
        int result = s1.size() - s2.size();
        if (result < 0) result = -result;
        for (int i = 0 ; i < min(s1.size() , s2.size()) ; i++)
            if (s1[i] != s2[i]) result++;
        return result;
    }
}

string UserManager::Smart_search(const string& search_name,const string& local_user_name) {
    MyVector<string> users = FileManager::getInstance().getAllUsernames();
    int min_dist = 10000;
    string result = "";
    for (auto str : users) {
        if (str != local_user_name) {
            if (getInstance().Hamming_Distance(str, search_name) < min_dist) {
                min_dist = getInstance().Hamming_Distance(str, search_name);
                result = str;
            }
        }
    }
    return result;
}

MyVector<string> UserManager::suggest_Friends(int userid) {
    struct Candidate {
        int userId;
        int score;
        int level;
    };

    MyVector<Candidate> candidates;
    MySet<int> visited;
    MyHashTable<int, int> levelMap;

    queue<pair<int, int>> q;
    q.push({userid, 0});
    visited.insert(userid);

    while (!q.empty() && candidates.size() < 100) {
        auto [currentId, currentLevel] = q.front();
        q.pop();

        auto followingIt = getInstance().following.find(currentId);
        if (followingIt != getInstance().following.end()) {
            for (int neighborId : followingIt->second) {
                if (!visited.contains(neighborId)) {
                    visited.insert(neighborId);

                    int newLevel = currentLevel + 1;

                    if (newLevel >= 2 && newLevel <= 5) {
                        int levelScore = 0;
                        switch (newLevel) {
                            case 2: levelScore = 20; break;
                            case 3: levelScore = 15; break;
                            case 4: levelScore = 10; break;
                            case 5: levelScore = 5; break;
                        }

                        int hashtagScore = 0;

                        Candidate cand;
                        cand.userId = neighborId;
                        cand.score = levelScore + hashtagScore;
                        cand.level = newLevel;

                        candidates.push_back(cand);
                    }

                    if (newLevel < 5) {
                        q.push({neighborId, newLevel});
                    }
                }
            }
        }
    }

    sort(candidates.begin(), candidates.end(),
         [](const Candidate& a, const Candidate& b) {
             if (a.score != b.score) return a.score > b.score;
             return a.level < b.level;
         });

    MySet<int> addedUsers;
    MyVector<string> result;

    for (const auto& cand : candidates) {
        if (result.size() >= 10) break;

        if (!addedUsers.contains(cand.userId) && cand.userId != userid) {
            auto userFollowingIt = getInstance().following.find(userid);
            if (userFollowingIt != getInstance().following.end()) {
                if (userFollowingIt->second.contains(cand.userId)) {
                    continue;
                }
            }

            try {
                string username = FileManager::getInstance().getUsernameById(cand.userId);
                result.push_back(username);
                addedUsers.insert(cand.userId);
            } catch (...) {
                continue;
            }
        }
    }

    return result;
}
