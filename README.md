# CMD To-Do List

A command-line to-do list app written in C++17.
You can add tasks, view them in a table, mark them as done, and delete them. Tasks are saved to a JSON file, so they stay after you close the program.

## Features

- Add a task with a name, an optional description, and a target date
- View all tasks in a formatted table
- Read a task's description
- Mark a task as completed or not completed
- Delete one task, or delete all completed tasks at once
- Tasks are saved automatically to `data.json`
- Safe saving: the file is written to a temp file first, so closing the program mid-save can't corrupt your tasks
- If the saved file is damaged, the program keeps a copy and starts fresh instead of crashing
- Works on Windows, Linux, and macOS

## Built with

- C++17 (classes, STL containers and algorithms, `std::filesystem`)
- [nlohmann/json](https://github.com/nlohmann/json) for saving and loading tasks
- CMake for building on Windows, Linux, and macOS

## Building

Requires a C++17 compiler and CMake 3.23 or newer.

```
cmake -B build
cmake --build build
```

Then run the program:

- Linux and macOS: `./build/todo`
- Windows (Visual Studio): `build\Debug\todo.exe`

**Without CMake**, using g++:

```
g++ -std=c++17 -O2 main.cpp date.cpp tasks.cpp -o todo
```

## Project structure

| File | Purpose |
|------|---------|
| `main.cpp` | Menus, program flow, saving and loading |
| `tasks.h` / `tasks.cpp` | The task class |
| `date.h` / `date.cpp` | The date class |
| `console.h` | Clear-screen and pause helpers for each OS |
| `CMakeLists.txt` | Build configuration |