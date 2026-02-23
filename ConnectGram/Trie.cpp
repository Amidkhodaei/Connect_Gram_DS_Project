#include "Trie.h"
#include "FileManager.h"

Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    dfsDelete(root);
}

void Trie::dfsDelete(TrieNode* node) {
    if (!node) return;

    for (auto p : node->children) {
        dfsDelete(p.second);
    }

    delete node;
}


void Trie::insert(string word) {
    word = FileManager::getInstance().toLower(word);
    TrieNode* curr = root;
    for (char c : word) {
        if (!curr->children[c])
            curr->children[c] = new TrieNode();
        curr = curr->children[c];
    }
    curr->isEnd = true;
}

void Trie::dfs(TrieNode* node, string prefix, MyVector<string>& result) {
    if (node->isEnd)
        result.push_back(prefix);

    for (auto p : node->children)
        dfs(p.second, prefix + p.first, result);
}

MyVector<string> Trie::searchPrefix(string prefix) {
    prefix = FileManager::getInstance().toLower(prefix);
    TrieNode* curr = root;
    for (char c : prefix) {
        if (!curr->children.contains(c))
            return {};
        curr = curr->children[c];
    }

    MyVector<string> result;
    dfs(curr, prefix, result);
    return result;
}
