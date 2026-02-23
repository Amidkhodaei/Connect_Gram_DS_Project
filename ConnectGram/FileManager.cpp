#include "FileManager.h"
#include "PostManager.h"
#include "UserManager.h"

FileManager& FileManager::getInstance() {
    static FileManager instance;
    return instance;
}

string FileManager::toLower(string str) {
    transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c) { return tolower(c); });
    return str;
}

bool FileManager::usernameExists(string& username) {
    ifstream file("Users.txt");

    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    string line;
    while (getline(file, line)) {
        if (line.find('|') == string::npos)
            continue;

        stringstream ss(line);
        string id, user, pass;

        getline(ss, id, '|');
        getline(ss, user, '|');

        if (toLower(user) == toLower(username))
            return true;
    }

    file.close();
    return false;
}

void FileManager::Save_User_File(MyVector<string> data) {
    ifstream count("Counter.txt");
    if (!count.is_open())
        throw runtime_error("something bad happened, try again!");

    string line;
    stringstream ss(line);
    getline(count, line);
    int userCount = stoi(line.substr(line.find(':') + 1));
    userCount++;
    getline(count, line);
    count.close();

    ofstream file2("Users.txt", ios::app);
    if (!file2.is_open())
        throw runtime_error("something bad happened, try again!");

    file2 << userCount << '|' << data[0] << '|' << data[1] << '\n';
    file2.close();

    ofstream file3("Counter.txt", ios::trunc);
    if (!file3.is_open())
        throw runtime_error("something bad happened, try again!");
    file3 << "users: " << userCount << '\n';
    file3 << line << '\n';
    file3.close();
}

MyVector<string> FileManager::getUser_data(MyVector<string> data) {
    ifstream file("Users.txt");

    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    string line;
    while (getline(file, line)) {
        if (line.find('|') == string::npos)
            continue;
        stringstream ss(line);
        string id, user, pass;

        getline(ss, id, '|');
        getline(ss, user, '|');
        getline(ss, pass);

        if (toLower(user) == toLower(data[0])) {
            MyVector<string> tmp;
            tmp.push_back(id);
            tmp.push_back(user);
            tmp.push_back(pass);
            return tmp;
        }
    }

    file.close();
    throw runtime_error("something bad happened, try again!");
}

MyVector<string> FileManager::getAllUsernames() {
    ifstream file("Users.txt");
    if (!file.is_open())
        throw runtime_error("cannot open Users.txt");

    MyVector<string> users;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string id, username;

        getline(ss, id, '|');
        getline(ss, username, '|');

        users.push_back(username);
    }
    return users;
}

MyVector<int> FileManager::getFollowingByUsername(int userid) {
    ifstream file("Follows.txt");

    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    MyVector<int> Following;

    string line;
    while (getline(file, line)) {
        if (line.find('-') == string::npos)
            continue;

        stringstream ss(line);
        string user1_id, user2_id;

        getline(ss, user1_id, '-');
        getline(ss, user2_id);

        if (stoi(user1_id) == userid)
            Following.push_back(stoi(user2_id));
    }
    return Following;
}

void FileManager::Save_Follows_User_File(MyVector<string> data) {
    ofstream file("Follows.txt", ios::app);

    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    file << data[0] << '-' << data[1] << '\n';
    file.close();
}

void FileManager::Remove_Follow_User_File(const string& user1_id, const string& user2_id) {
    ifstream file("Follows.txt");
    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    MyVector<string> lines;
    string line;

    while (getline(file, line)) {
        if (line == (user1_id + "-" + user2_id))
            continue;
        lines.push_back(line);
    }
    file.close();

    ofstream file_out("Follows.txt", ios::trunc);
    for (auto& l : lines)
        file_out << l << '\n';
    file_out.close();
}

void FileManager::Save_Post_File(int userid, time_t CreateAt, const string &content, MyVector<string> &tags) {
    ifstream count("Counter.txt");
    if (!count.is_open())
        throw runtime_error("something bad happened, try again!");

    string line, line2;
    getline(count, line);
    getline(count, line2);
    int postCount = stoi(line2.substr(line2.find(':') + 1));
    postCount++;
    count.close();

    ofstream file2("Posts.txt", ios::app);
    if (!file2.is_open())
        throw runtime_error("something bad happened, try again!");

    file2 << postCount << '|' << userid << '|' << CreateAt << '|' << content << '|';
    for (int i = 0 ; i < tags.size(); i++) {
        if (i == 0) {
            file2 << tags[i];
        }
        else file2 << ',' << tags[i];
    }
    file2 << '\n';
    file2.close();

    ofstream file3("Counter.txt", ios::trunc);
    if (!file3.is_open())
        throw runtime_error("something bad happened, try again!");
    file3 << line << '\n';
    file3 << "posts: " << postCount << '\n';
    file3.close();
}

int FileManager::getLastPostId() {
    ifstream count("Counter.txt");
    if (!count.is_open())
        throw runtime_error("something bad happened, try again!");

    string line;
    getline(count, line);
    getline(count, line);
    int postCount = stoi(line.substr(line.find(':') + 1));
    return postCount;
}

void FileManager::getAllHashtags() {
    ifstream file("Posts.txt");
    if (!file.is_open())
        throw runtime_error("cannot open Posts.txt");

    string line;
    while (getline(file, line)) {
        if (line.empty())
            continue;

        stringstream ss(line);
        string post_id_str, user_id, time_str, content, tags_str;

        getline(ss, post_id_str, '|');
        getline(ss, user_id, '|');
        getline(ss, time_str, '|');
        getline(ss, content, '|');
        getline(ss, tags_str);

        MyVector<string> tags;
        string tag;
        stringstream tagStream(tags_str);

        while (getline(tagStream, tag, ',')) {
            if (!tag.empty())
                tags.push_back(tag);
        }

        PostManager::getInstance().Add_Hashtags(stoi(post_id_str), tags);
    }
}

MyVector<pair<string, pair<int, int> > > FileManager::getHashtags(MyVector<int> hashtags_Id) {
    int current = 0;
    ifstream file("Posts.txt");
    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    string line;
    MyVector<pair<string, pair<int, int>>> posts;
    while (getline(file, line)) {
        if (line.empty())
            continue;

        stringstream ss(line);
        string post_id_str, user_id, time_str, content, tags_str;
        getline(ss, post_id_str, '|');
        if (stoi(post_id_str) != hashtags_Id[current])
            continue;
        getline(ss, user_id, '|');
        getline(ss, time_str, '|');
        getline(ss, content, '|');
        getline(ss, tags_str);

        posts.push_back(make_pair(content, make_pair(stoi(user_id), stoi(time_str))));
        current++;
        if (current >= hashtags_Id.size())
            break;
    }
    file.close();
    return posts;
}

void FileManager::Save_Like_File(int postid, int userid) {
    ofstream file("Likes.txt", ios::app);
    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    file << userid << '|' << postid << '\n';
}

void FileManager::Remove_Like_User_File(int postid, int userid) {
    ifstream file("Likes.txt");
    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    MyVector<string> lines;
    string line;
    string target = to_string(userid) + "|" + to_string(postid);

    while (getline(file, line)) {
        if (line == target)
            continue;

        lines.push_back(line);
    }
    file.close();

    ofstream out("Likes.txt", ios::trunc);
    if (!out.is_open())
        throw runtime_error("cannot write Likes.txt");

    for (const auto& l : lines)
        out << l << '\n';

    out.close();
}

void FileManager::LoadLikes() {
    ifstream file("Likes.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string postId, userId;

        getline(ss, userId, '|');
        getline(ss, postId);

        PostManager::getInstance().AddLike(stoi(postId), stoi(userId));
    }
}

void FileManager::LoadFollowing() {
    ifstream file("Follows.txt");
    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string user1, user2;
        getline(ss, user1, '-');
        getline(ss, user2);

        UserManager::getInstance().Add_edge_to_follow(stoi(user1), stoi(user2));
    }
}

MyVector<pair<pair<int, int>, pair<int, string> > > FileManager::getPostsByUsername(MySet<int> followingIds) {
    ifstream file("Posts.txt");
    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    MyVector<pair<pair<int, int>, pair<int, string> > > result;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string postId, userId;
        getline(ss, postId, '|');
        getline(ss, userId, '|');
        if (followingIds.find(stoi(userId)) == followingIds.end())
            continue;

        string time, content;
        getline(ss, time, '|');
        getline(ss, content, '|');

        result.push_back(make_pair(make_pair(stoi(postId), stoi(userId)), make_pair(stoi(time), content)));
    }
    return result;
}

string FileManager::getUsernameById(int userid) {
    ifstream file("Users.txt");
    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string id, username;
        getline(ss, id, '|');
        getline(ss, username, '|');

        if (userid == stoi(id)) {
            file.close();
            return username;
        }
    }
    file.close();
    throw Login_Exception("there is problem with datas in file!");
}

void FileManager::Save_Search_History(int userid, MyVector<string> data) {
    ifstream file("Search_History.txt");
    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    string line;
    MyVector<string> lines;
    while (getline(file, line)) {
        stringstream ss(line);
        string line2 = line;
        string userId, search;
        getline(ss, userId, '|');
        if (userid != stoi(userId))
            lines.push_back(line2);
    }
    file.close();
    ofstream out("Search_History.txt", ios::trunc);
    if (!out.is_open())
        throw runtime_error("something bad happened, try again!");

    for (const auto& line : lines)
        out << line << '\n';
    for (const auto& line : data)
        out << to_string(userid) << '|' << line << '\n';
    out.close();
}

MyVector<string> FileManager::getsearchhistory(int userid) {
    ifstream file("Search_History.txt");
    if (!file.is_open())
        throw runtime_error("something bad happened, try again!");

    string line;
    MyVector<string> lines;
    while (getline(file, line)) {
        stringstream ss(line);
        string search, userId;
        getline(ss, userId, '|');
        getline(ss, search, '|');
        //cout << userId << " " << search << '\n';
        if (userid == stoi(userId))
            lines.push_back(search);
    }
    file.close();
    reverse(lines.begin(), lines.end());
    return lines;
}