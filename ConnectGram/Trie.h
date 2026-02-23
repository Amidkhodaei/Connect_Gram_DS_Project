#ifndef TRIE_H
#define TRIE_H
#include <string>
#include <algorithm>
#include "myhashtable.h"
#include "myvector.h"

using namespace std;

struct TrieNode {
    bool isEnd;
    MyHashTable<char, TrieNode*> children;

    TrieNode() : isEnd(false) {}
};

class Trie {
private:
    TrieNode* root;

    void dfs(TrieNode* node, string prefix, MyVector<string>& result);
    void dfsDelete(TrieNode* node);
public:
    Trie();
    ~Trie();

    void insert(string word);
    MyVector<string> searchPrefix(string prefix);
};

#endif //TRIE_H
