#include <iostream>
#include <vector>
#include <ctime>
#include <iomanip>
#include <memory>

#include "AuthInput.h"
#include "PostManager.h"
#include "UserManager.h"
#include "LocalUser.h"
#define F_BLACK     "\033[30m"
#define F_RED       "\033[31m"
#define F_GREEN     "\033[32m"
#define F_YELLOW    "\033[33m"
#define F_BLUE      "\033[34m"
#define F_MAGENTA   "\033[35m"
#define F_CYAN      "\033[36m"
#define F_WHITE     "\033[37m"
#define F_BRIGHT_BLACK   "\033[90m"
#define F_BRIGHT_RED     "\033[91m"
#define F_BRIGHT_GREEN   "\033[92m"
#define F_BRIGHT_YELLOW  "\033[93m"
#define F_BRIGHT_BLUE    "\033[94m"
#define F_BRIGHT_MAGENTA "\033[95m"
#define F_BRIGHT_CYAN    "\033[96m"
#define F_BRIGHT_WHITE   "\033[97m"
#define F_RESET       "\033[0m"

using namespace std;

int main() {
    FileManager::getInstance().LoadFollowing();
    FileManager::getInstance().getAllHashtags();
    bool check = false;
    auto local_user = AuthInput::getInstance().login("login qualla admin1234 ");

    cout << "welcome to connectgram -- \n";

    while (true) {
        cout << "enter you operation :" << endl;
        string line;
        getline(cin, line);
        string op = ""; int i = 0;
        while(line[i] != ' ' && i < line.size())
            op += line[i++];
        if (op == "signup") {
            try {
                AuthInput::getInstance().signup(line + ' ');
                cout << "Signed in successfully!" << endl;
            } catch(const exception& e) {
                cerr << e.what() << endl;
            }
        }
        else if (op == "login") {
            try {
                local_user = AuthInput::getInstance().login(line + ' ');
                check = true;
                cout << "Login successfully!" << endl;
            } catch(const exception& e) {
                cout << e.what() << endl;
            }
        }
        else if (op == "search_user") {
            try {
                MyVector<string> users = AuthInput::getInstance().search_user(line + ' ');
                if (users.size() == 0) {
                    cout << "No users found!" << endl;
                }
                else {
                    cout << "Found " << users.size() << " users!" << endl;
                    for (int i = 0; i < users.size(); i++)
                        cout << users[i] << endl;
                }
            } catch(const exception& e) {
                cout << e.what() << endl;
            }
        }
        else if (op == "follow") {
            if (check == false) {
                cout << "you have to log in!" << endl;
            }
            else {
                MyVector<string> tokens;
                string token;
                for (int i = 0 ; i < line.length(); i++) {
                    if (line[i] == ' ') {
                        tokens.push_back(token);
                        token.clear();
                    }
                    else {
                        token += line[i];
                    }
                }
                tokens.push_back(token);
                if (tokens.size() != 2) {
                    cout << "Invalid input! Hint : follow [username]" << endl;
                }
                else {
                    try {
                        local_user.Follow(tokens[1]);
                        cout << "You followed " << tokens[1] << endl;
                    }
                    catch(const exception& e) {
                        cout << e.what() << endl;
                    }
                }
            }
        }
        else if (op == "unfollow") {
            if (check == false) {
                cout << "you have to log in!" << endl;
            }
            else {
                MyVector<string> tokens;
                string token;
                for (int i = 0 ; i < line.length(); i++) {
                    if (line[i] == ' ') {
                        tokens.push_back(token);
                        token.clear();
                    }
                    else {
                        token += line[i];
                    }
                }
                tokens.push_back(token);
                if (tokens.size() != 2) {
                    cout << "Invalid input! Hint : follow [username]" << endl;
                }
                else {
                    try {
                        local_user.Unfollow(tokens[1]);
                        cout << "You unfollowed " << tokens[1] << endl;
                    }
                    catch(const exception& e) {
                        cout << e.what() << endl;
                    }
                }
            }
        }
        else if (op == "post") {
            if (check == false)
                cout << "you have to log in!" << endl;
            else {
                try {
                    int i = 0;
                    while(line[i] != '\"' && i < line.size()) i++;
                    if (i == line.size()) {
                        cout << "Invalid input! Hint : post \"[username]\"" << endl;
                        continue;
                    }
                    string content = ""; i++;
                    while (line[i] != '\"' && i < line.size()) {
                        if (line[i] == '|') content += '-';
                        else content += line[i];
                        i++;
                    }
                    if (i == line.length()) {
                        cout << "Invalid input! Hint : post \"[username]\"" << endl;
                        continue;
                    }
                    else {
                        if (i + 1 != line.size()) {
                            cout << "Invalid input! Hint : post \"[username]\"" << endl;
                            continue;
                        }
                        else {
                            local_user.Post(content);
                            cout << "Post successfully!" << endl;
                        }
                    }
                } catch(const exception& e) {
                    cout << e.what() << endl;
                }
            }
        }
        else if (op == "trend") {
            MyVector<string> tokens;
            string token;
            for (int i = 0 ; i < line.length(); i++) {
                if (line[i] == ' ') {
                    tokens.push_back(token);
                    token.clear();
                }
                else {
                    token += line[i];
                }
            }
            tokens.push_back(token);
            if (tokens.size() != 2) {
                cout << "Invalid input! Hint : trend [hashtag]" << endl;
            }
            else {
                try {
                    MyVector<pair<string, pair<int, int>>> hashtags = PostManager::getInstance().Get_tred(tokens[1]);
                    MyVector<string> users = FileManager::getInstance().getAllUsernames();
                    if (hashtags.size() == 0) {
                        cout << "No Post found!" << endl;
                        continue;
                    }
                    for (int i = 0 ; i < hashtags.size(); i++) {
                        cout << users[hashtags[i].second.first - 1] << " :" << endl;
                        cout << hashtags[i].first << endl << endl;
                    }
                } catch(const exception& e) {
                    cout << e.what() << endl;
                }
            }
        }
        else if (op == "like") {
            if (check == false) {
                cout << "you have to log in!" << endl;
            }
            else {
                MyVector<string> tokens;
                string token;
                for (int i = 0 ; i < line.length(); i++) {
                    if (line[i] == ' ') {
                        tokens.push_back(token);
                        token.clear();
                    }
                    else {
                        token += line[i];
                    }
                }
                tokens.push_back(token);
                if (tokens.size() != 2) {
                    cout << "Invalid input! Hint : like [post_id]" << endl;
                }
                else {
                    try {
                        local_user.Like(stoi(tokens[1]));
                        cout << "You liked " << tokens[1] << endl;
                    } catch(const exception& e) {
                        cout << e.what() << endl;
                    }
                }
            }
        }
        else if (op == "unlike") {
            MyVector<string> tokens;
            string token;
            for (int i = 0 ; i < line.length(); i++) {
                if (line[i] == ' ') {
                    tokens.push_back(token);
                    token.clear();
                }
                else {
                    token += line[i];
                }
            }
            tokens.push_back(token);
            if (tokens.size() != 2) {
                cout << "Invalid input! Hint : like [post_id]" << endl;
            }
            else {
                try {
                    local_user.Unlike(stoi(tokens[1]));
                    cout << "You liked " << tokens[1] << endl;
                } catch(const exception& e) {
                    cout << e.what() << endl;
                }
            }
        }
        else if (op == "show_feed") {
            if (check == false) {
                cout << "you have to log in!" << endl;
            }
            else if (line != "show_feed") {
                cout << "Invalid input! Hint : show_feed" << endl;
            }
            else {
                try {
                    MyVector<pair<pair<string, double>, pair<string, time_t>>> feeds = local_user.Show_Feed();
                    for (auto& feed : feeds) {
                        cout << feed.second.first << endl;
                        cout << feed.first.first << endl;
                        struct tm *time = localtime(&feed.second.second);

                        char buffer[80];
                        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", time);

                        cout << buffer << endl;
                        cout << "score : " << feed.first.second << endl << endl;
                    }
                } catch(const exception& e) {
                    cout << e.what() << endl;
                }
            }
        }
        else if (op == "smart_search") {
            if (check == false) {
                cout << "you have to log in!" << endl;
            }
            else {
                try {
                    MyVector<string> tokens;
                    string token;
                    for (int i = 0 ; i < line.length(); i++) {
                        if (line[i] == ' ') {
                            tokens.push_back(token);
                            token.clear();
                        }
                        else {
                            token += line[i];
                        }
                    }
                    tokens.push_back(token);
                    if (tokens.size() != 2) {
                        cout << "Invalid input! Hint : like [post_id]" << endl;
                    }
                    else cout << "Did you mean " << local_user.smart_search(tokens[1]) << " ?" << endl;
                } catch(const exception& e) {
                    cout << e.what() << endl;
                }
            }
        }
        else if (op == "show_history") {
            if (check == false) {
                cout << "you have to log in!" << endl;
            }
            else {
                try {
                    if (line != "show_history") {
                        cout << "Invalid input! Hint : show_history" << endl;
                        continue;
                    }
                    else {
                        MyVector<string> history = local_user.GetHistory();
                        if (history.size() == 0) {
                            cout << "you have not search anything yet!";
                        }
                        for (int i = 0 ; i < history.size(); i++) {
                            cout << history[i] << endl;
                        }
                        cout << endl;
                    }
                } catch(const exception& e) {
                    cout << e.what() << endl;
                }
            }
        }
        else if (op == "suggest_friends") {
            if (check == false) {
                cout << "You need to login first!" << endl;
            } else {
                try {
                    MyVector<string> suggestions = local_user.Suggest_friends();

                    if (suggestions.empty()) {
                        cout << "No friend suggestions available." << endl;
                    } else {
                        cout << "Suggested friends:" << endl;
                        for (const auto& username : suggestions) {
                            cout << "- " << username << endl;
                        }
                    }
                }
                catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
            }
        }
        else if (op == "logout") {
            if (check == false) {
                cout << "you have not to login!" << endl;
            }
            else {
                check = false;
            }
        }
        else {
            cout << '\'' << op << '\'' << " isn't a command!" << endl;
        }
    }
    return 0;
}
