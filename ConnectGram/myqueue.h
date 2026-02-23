#ifndef MYQUEUE_H
#define MYQUEUE_H
#include "myvector.h"

class MyQueue {
    MyVector<string> searches;
    int capacity = 5;

public:
    MyQueue() {
        for (int i = 0; i < capacity; i++) {
            searches.push_back("");
        }
    }

    void insert(string word) {
        for (int i = 0 ; i < capacity; i++) {
            if (searches[i] == word) {
                for (int j = i ; j > 0; j--) {
                    searches[j] = searches[j - 1];
                }
                searches[0] = word;
                return;
            }
        }

        for (int i = 0 ; i < capacity; i++) {
            if (searches[i] == "") {
                for (int j = i ; j > 0; j--) {
                    searches[j] = searches[j - 1];
                }
                searches[0] = word;
                return;
            }
        }

        for (int i = 4 ; i > 0; i--) {
            searches[i] = searches[i - 1];
        }
        searches[0] = word;
    }

    const MyVector<string>& getHistory() const {
        return this->searches;
    }
};

#endif //MYQUEUE_H
