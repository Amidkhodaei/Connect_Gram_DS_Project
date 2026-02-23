#ifndef MYHASHTABLE_H
#define MYHASHTABLE_H
#include "Exceptions.h"
#include <iostream>
#include <string>

using namespace std;

template<typename K, typename T>
class MyHashTable {
    K* keys;
    T* values;
    int* status; // اگر -1 باشه یعنی مقدار دهی نشده اگر 0 باشه یعنی قبلا مقدار داده شده و بعد حذف شده و اگر 1 باشه یعنی مقدار داره.
    int capacity;
    int _size;

    unsigned int Convert_to_int(const K& key) {
        if constexpr (is_same_v<K, int>) {
            return (unsigned int)abs(key);
        } else if constexpr (is_same_v<K, string>) {
            unsigned int h = 0;
            for (char c : key) {
                h = (h * 31) + c;
            }
            return h;
        } else if constexpr (is_same_v<K, char>) {
            return (unsigned int)key;
        }
        return 0;
    }

    int h1(unsigned int k) {
        return k % capacity;
    }

    int h2(unsigned int k) {
        return 1 + (k % (capacity - 1));
    }

    int get_hash(unsigned int k, int i) {
        return (h1(k) + i * h2(k)) % capacity;
    }

public:
    struct Node {
        const K& first;
        T& second;

        Node* operator->() { return this; }
    };

    class Iterator {
    private:
        MyHashTable* table;
        int index;

        void Next_Cell() {
            while (index < table->capacity && table->status[index] != 1) {
                index++;
            }
        }

    public:
        Iterator(MyHashTable* t, int idx) : table(t), index(idx) {
            if (index < table->capacity) Next_Cell();
        }

        Node operator*() const {
            return {table->keys[index], table->values[index]};
        }

        Node operator->() const {
            return {table->keys[index], table->values[index]};
        }

        Iterator& operator++() {
            index++;
            Next_Cell();
            return *this;
        }

        bool operator!=(const Iterator& other) const { return index != other.index; }
        bool operator==(const Iterator& other) const { return index == other.index; }
    };

    MyHashTable(int cap = 10007) : capacity(cap), _size(0) {
        keys = new K[capacity];
        values = new T[capacity];
        status = new int[capacity];
        for (int i = 0; i < capacity; i++)
            status[i] = -1;
    }

    ~MyHashTable() {
        delete[] keys;
        delete[] values;
        delete[] status;
    }

    Iterator begin() { return Iterator(this, 0); }
    Iterator end() { return Iterator(this, capacity); }

    pair<int, bool> insert(K key, T value) {
        if (_size >= capacity)
            throw myhashtable_exception("HashTable is full!");

        unsigned int k = Convert_to_int(key);
        int first_deleted_index = -1;

        for (int i = 0; i < capacity; i++) {
            int index = get_hash(k, i);

            if (status[index] == 1) {
                if (keys[index] == key) {
                    values[index] = value;
                    return {index, false};
                }
            }

            else if (status[index] == 0 && first_deleted_index == -1)
                first_deleted_index = index;

            else if (status[index] == -1) {
                if (first_deleted_index != -1) index = first_deleted_index;
                keys[index] = key;
                values[index] = value;
                status[index] = 1;
                _size++;
                return {index, true};
            }
        }
        throw myhashtable_exception("something bad happened for Hash Table!");
    }

    T& operator[](K key) {
        unsigned int k = Convert_to_int(key);
        int first_deleted_index = -1;

        for (int i = 0; i < capacity; i++) {
            int index = get_hash(k, i);

            if (status[index] == 1 && keys[index] == key)
                return values[index];

            if (status[index] == 0 && first_deleted_index == -1)
                first_deleted_index = index;

            if (status[index] == -1) {
                if (_size >= capacity)
                    throw myhashtable_exception("HashTable is full!");

                if (first_deleted_index != -1) index = first_deleted_index;
                keys[index] = key;
                values[index] = T();
                status[index] = 1;
                _size++;
                return values[index];
            }
        }
        throw myhashtable_exception("Hash table error!");
    }

    Iterator find(K key) {
        unsigned int k = Convert_to_int(key);
        for (int i = 0; i < capacity; i++) {
            int index = get_hash(k, i);
            if (status[index] == -1) break;
            if (status[index] == 1 && keys[index] == key) return Iterator(this, index);
        }
        return end();
    }

    int erase(K key) {
        Iterator it = find(key);
        if (it != end()) {
            unsigned int k = Convert_to_int(key);
            for (int i = 0; i < capacity; i++) {
                int index = get_hash(k, i);
                if (status[index] == 1 && keys[index] == key) {
                    status[index] = 0;
                    _size--;
                    return 1;
                }
            }
        }
        return 0;
    }

    bool contains(const K& key) {
        return find(key) != end();
    }

    int size() const { return _size; }
};

#endif