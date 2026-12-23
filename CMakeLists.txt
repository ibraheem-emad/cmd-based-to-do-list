cmake_minimum_required(VERSION 3.23)

project(cmd-based-to-do-list)

add_executable(todo)

target_sources(todo
  PRIVATE
    main.cpp
    date.h
    date.cpp
    tasks.h
    tasks.cpp
    console.h
    nlohmann/json.hpp
)