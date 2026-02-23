cmake_minimum_required(VERSION 3.29)
project(ConnectGram)

set(CMAKE_CXX_STANDARD 20)

add_executable(ConnectGram main.cpp
        FileManager.cpp
        FileManager.h
        Exceptions.h
        UserManager.cpp
        UserManager.h
        Trie.cpp
        Trie.h
        LocalUser.cpp
        LocalUser.h
        PostManager.cpp
        PostManager.h
        MaxHeap.cpp
        MaxHeap.h
        myvector.h
        myhashtable.h
        myset.h
        myqueue.h
        AuthInput.cpp
        AuthInput.h)
