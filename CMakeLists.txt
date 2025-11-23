cmake_minimum_required(VERSION 3.29)
project(DSProject)

set(CMAKE_CXX_STANDARD 20)

add_executable(DSProject main.cpp
        Stack.cpp
        Stack.h
        Queue.cpp
        Queue.h
        List.cpp
        List.h
        Order.cpp
        Order.h
        MenuItem.cpp
        MenuItem.h
)
