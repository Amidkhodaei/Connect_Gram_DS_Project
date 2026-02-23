#include "PostManager.h"
#include <unordered_set>
#include "Exceptions.h"
#include "FileManager.h"

PostManager &PostManager::getInstance() {
    static PostManager instance;
    return instance;
}

MyVector<string> PostManager::extractHashtags(const string& text) {
    unordered_set<string> uniqueTags;
    string tag;

    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == '#') {
            tag.clear();
            i++;

            while (i < text.size() && isalnum(text[i])) {
                tag += tolower(text[i]);
                i++;
            }

            if (!tag.empty())
                uniqueTags.insert(tag);
        }
    }

    return MyVector<string>(uniqueTags.begin(), uniqueTags.end());
}

void PostManager::Add_Hashtags(int postid, MyVector<string> &hashtags) {
    for (const auto& tag : hashtags) {
        PostManager::getInstance().hashtags[tag].insert(postid);
    }
}

void PostManager::CreatePost(int uid, const string &content) {
    if (content.size() == 0) {
        throw runtime_error("Post content is empty");
    }
    MyVector<string> tags = extractHashtags(content);
    time_t now = time(nullptr);
    FileManager::getInstance().Save_Post_File(uid, now, content, tags);

    int postid = FileManager::getInstance().getLastPostId();
    Add_Hashtags(postid, tags);
}

MySet<int> PostManager::Get_UIDs(string hashtag) {
    auto it = PostManager::getInstance().hashtags.find(hashtag);
    if (it == PostManager::getInstance().hashtags.end())
        throw runtime_error("There isn't any post with this hashtag");

    return PostManager::getInstance().hashtags[hashtag];
}

MyVector<pair<string, pair<int, int> > > PostManager::Get_tred(string hashtag) {
    if (hashtag.empty())
        throw runtime_error("hashtag is empty");


    MySet<int> s = Get_UIDs(FileManager::getInstance().toLower(hashtag));
    MyVector<int> v(s.begin(), s.end());
    MyVector<pair<string, pair<int, int> > > res = FileManager::getInstance().getHashtags(v);
    return res;
}

void PostManager::LikePost(int postId, int userId) {
    if (postId > FileManager::getInstance().getLastPostId() || postId < 0)
        throw Post_Exception("postId is out of range");
    if (!getInstance().likes[postId].insert(userId).second)
        throw Post_Exception("You have already liked this");

    FileManager::getInstance().Save_Like_File(postId, userId);
}

void PostManager::UnlikePost(int postId, int userId) {
    if (postId > FileManager::getInstance().getLastPostId() || postId < 0)
        throw Post_Exception("postId is out of range");
    auto it = getInstance().likes.find(postId);
    if (it == getInstance().likes.end() || it->second.erase(userId) == 0)
        throw Post_Exception("You have not like this");

    FileManager::getInstance().Remove_Like_User_File(postId, userId);
}