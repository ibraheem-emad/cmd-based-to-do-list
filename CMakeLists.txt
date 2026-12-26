cmake_minimum_required(VERSION 3.23)
project(cmd-based-to-do-list CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(todo main.cpp date.cpp tasks.cpp)