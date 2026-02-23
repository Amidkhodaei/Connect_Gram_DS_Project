#include "LocalUser.h"
#include <iostream>
#include "FileManager.h"
#include "MaxHeap.h"
#include "PostManager.h"
#include "UserManager.h"

LocalUser::LocalUser(int id, string username) : Id(id), UserName(username) {}

void LocalUser::AddFollowing(int username_id) {
    auto result = Following.insert(username_id);
    if (!result.second) {
        throw Following_Exception("You have already followed!");
    }
}

void LocalUser::Follow(string username) {
    if (!FileManager::getInstance().usernameExists(username))
        throw Following_Exception("There is no such username!");

    MyVector<string> username_data = FileManager::getInstance().getUser_data({username});

    if (stoi(username_data[0]) == this->Id)
        throw Following_Exception("Invalid operation!");

    AddFollowing(stoi(username_data[0]));

    MyVector<string> data;
    data.push_back(to_string(this->Id));
    data.push_back(username_data[0]);
    FileManager::getInstance().Save_Follows_User_File(data);
    UserManager::getInstance().Add_edge_to_follow(this->Id, stoi(username_data[0]));
}

void LocalUser::Unfollow(string username) {
    if (!FileManager::getInstance().usernameExists(username))
        throw Following_Exception("There is no such username!");

    MyVector<string> username_data = FileManager::getInstance().getUser_data({username});

    if (stoi(username_data[0]) == this->Id)
        throw Following_Exception("Invalid operation!");

    if (Following.find(stoi(username_data[0])) == Following.end())
        throw Following_Exception("You are not following this user!");

    Following.erase(stoi(username_data[0]));

    FileManager::getInstance().Remove_Follow_User_File(to_string(this->Id), username_data[0]);
    UserManager::getInstance().Remove_edge_from_follow(this->Id, stoi(username_data[0]));
}

void LocalUser::Post(const string &content) {
    PostManager::getInstance().CreatePost(this->Id, content);
}

void LocalUser::Like(int postid) {
    PostManager::getInstance().LikePost(postid, this->Id);
}

void LocalUser::Unlike(int postid) {
    PostManager::getInstance().UnlikePost(postid, this->Id);
}

MyVector<pair<pair<string, double>, pair<string, time_t>>> LocalUser::Show_Feed() {
    MyVector<pair<pair<int, int>, pair<int, string>>> posts = FileManager::getInstance().getPostsByUsername(Following);
    MaxHeap heap;
    time_t now = time(nullptr);

    for (auto& post : posts) {
        time_t createdAt = static_cast<time_t>(post.second.first);
        double timeElapsed = difftime(now, createdAt);
        if (timeElapsed == 0) timeElapsed = 1;
        double score = (PostManager::getInstance().GetLikeCount(post.first.first) * 2)
                    + (UserManager::getInstance().Get_Followers_Count(post.first.second) * 0.5)
                    + (1000.0 / timeElapsed);


        FeedNode node {post.first.first,
                        post.first.second,
                        post.second.first,
                        post.second.second,
                        score};
        heap.insert(node);
    }

    MyVector<pair<pair<string, double>, pair<string, time_t>>> feeds;

    for (int i = 0; i < 10 && !heap.empty(); i++) {
        FeedNode top = heap.extractMax();
        string username = FileManager::getInstance().getUsernameById(top.authorId);
        feeds.push_back(make_pair(make_pair(top.content, top.score), make_pair(username, top.publishtime)));
    }

    return feeds;
}

string LocalUser::smart_search(const string &search_name) {
    string name = UserManager::getInstance().Smart_search(search_name, this->UserName);
    Add_search(name);
    return name;
}

void LocalUser::Add_search(const string &search_name) {
    this->SearchHistory.insert(search_name);
    MyVector<string> data = SearchHistory.getHistory();
    for (int i = 4 ; i >= 0 ; i--) {
        if (data[i].length() == 0) {
            data.pop_back();
        }
    }
    FileManager::getInstance().Save_Search_History(this->Id, data);
}

MyVector<string> LocalUser::GetHistory() {
    MyVector<string> data =  SearchHistory.getHistory();
    for (int i = 4 ; i >= 0 ; i--) {
        if (data[i].length() == 0) {
            data.pop_back();
        }
    }
    return data;
}

MyVector<string> LocalUser::Suggest_friends() {
    return UserManager::getInstance().suggest_Friends(Id);
}
