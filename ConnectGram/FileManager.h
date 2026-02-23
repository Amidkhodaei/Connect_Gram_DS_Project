#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "myset.h"
#include "myvector.h"

using namespace std;

class FileManager {
    FileManager() = default;
    ~FileManager() = default;

    FileManager(const FileManager&) = delete;
    FileManager& operator=(const FileManager&) = delete;
public:
    static FileManager& getInstance();
    static string toLower(string str);

    static bool usernameExists(string& username);
    static MyVector<string> getUser_data(MyVector<string> data);
    static MyVector<string> getAllUsernames();
    static MyVector<int> getFollowingByUsername(int userid);
    static int getLastPostId();
    static void getAllHashtags();
    static MyVector<pair<string, pair<int, int>>> getHashtags(MyVector<int> hashtags_Id);
    static void LoadLikes();
    static void LoadFollowing();
    static MyVector<pair<pair<int, int>, pair<int, string>>> getPostsByUsername(MySet<int> usernames);
    static string getUsernameById(int userid);
    static MyVector<string> getsearchhistory(int userid);

    static void Save_User_File(MyVector<string> data);
    static void Save_Follows_User_File(MyVector<string> data);
    static void Remove_Follow_User_File(const string& user1, const string& user2);
    static void Save_Post_File(int userid, time_t CreateAt, const string& content, MyVector<string>& tags);
    static void Save_Like_File(int postid, int userid);
    static void Remove_Like_User_File(int postid, int userid);
    static void Save_Search_History(int userid, MyVector<string> data);
};



#endif //FILEMANAGER_H
