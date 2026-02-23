#ifndef MYVECTOR_H
#define MYVECTOR_H

#include <iostream>
#include <stdexcept>
#include "Exceptions.h"
#include <initializer_list>

template <typename T>
class MyVector {
    T* data;
    int _size;
    int capacity;

    void reserve(int new_cap) {
        if (new_cap <= capacity) return;
        T* new_data = new T[new_cap];
        for (int i = 0; i < _size; i++) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity = new_cap;
    }

public:
    MyVector() : _size(0), capacity(10) {
        data = new T[10];
    }

    MyVector(initializer_list<T> list) { // برای اینکه تو خود پرانتز مقدار بهش بدم
        _size = list.size();
        capacity = _size > 10 ? _size : 10;
        data = new T[capacity];

        int i = 0;
        for (const T& item : list) {
            data[i++] = item;
        }
    }

    template <typename Iterator>
    MyVector(Iterator first, Iterator last) { //  برای تبدیل یک ایتریتور(ست) به یک وکتور
        _size = 0;
        auto temp = first;
        while (temp != last) {
            _size++;
            ++temp;
        }

        capacity = (_size > 10) ? _size : 10;
        data = new T[capacity];

        int i = 0;
        for (auto it = first; it != last; ++it) {
            data[i++] = *it;
        }
    }

    ~MyVector() { delete[] data; }

    MyVector(const MyVector& other) {
        _size = other._size;
        capacity = other.capacity;
        data = new T[capacity];
        for (int i = 0; i < _size; i++) data[i] = other.data[i];
    }

    MyVector& operator=(const MyVector& other) {
        if (this != &other) {
            delete[] data;
            _size = other._size;
            capacity = other.capacity;
            data = new T[capacity];
            for (int i = 0; i < _size; i++) data[i] = other.data[i];
        }
        return *this;
    }

    void push_back(const T& value) {
        if (_size == capacity) {
            reserve(2 * capacity);
        }
        data[_size] = value;
        _size++;
    }

    void pop_back() {
        if (_size > 0) _size--;
        else throw myvector_exception("vector is empty!");
    }

    T& back() {
        if (_size == 0) throw myvector_exception("Vector is empty");
        return data[_size - 1];
    }

    int size() const { return _size; }
    bool empty() const { return _size == 0; }

    T& operator[](int index) {
        if (index < 0 || index >= _size) {
            throw myvector_exception("index out of range");
        }
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= _size) {
            throw myvector_exception("index out of range");
        }
        return data[index];
    }

    T* begin() { return data; }
    T* end() { return data + _size; }
    const T* begin() const { return data; }
    const T* end() const { return data + _size; }
};

#endif