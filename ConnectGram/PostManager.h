#ifndef POST_H
#define POST_H
#include <iostream>
#include <string>
#include "FileManager.h"
#include "myhashtable.h"

using namespace std;

class PostManager {
    PostManager() = default;
    ~PostManager() = default;
    PostManager(const PostManager&) = delete;
    PostManager& operator=(const PostManager&) = delete;

    static MyVector<string> extractHashtags(const string& text);
    static MySet<int> Get_UIDs(string hashtag);

    MyHashTable<string, MySet<int>> hashtags;
    MyHashTable<int, MySet<int>> likes;
public:
    static PostManager& getInstance();

    static void Add_Hashtags(int ostid, MyVector<string>& hashtags);
    static void CreatePost(int uid, const string& content);
    static MyVector<pair<string, pair<int, int>>> Get_tred(string hashtag);
    static void LikePost(int postId, int userId);
    static void UnlikePost(int postId, int userId);
    static void AddLike(int postId, int userId) {getInstance().likes[postId].insert(userId);}
    static int GetLikeCount(int postId) {return getInstance().likes[postId].size();}
};



#endif //POST_H
