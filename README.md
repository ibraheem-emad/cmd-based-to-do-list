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

## Building

Requires a C++17 compiler.

**Visual Studio:** create an empty C++ console project, add all the code files and headers (Project > Add Existing Item), then build and run.

**g++:**

```
g++ -O2 main.cpp date.cpp tasks.cpp -o todo
```

Then run `todo.exe` on Windows or `./todo` on Linux and macOS.

## Project structure

| File | Purpose |
|------|---------|
| `main.cpp` | Menus, program flow, saving and loading |
| `tasks.h` / `tasks.cpp` | The task class |
| `date.h` / `date.cpp` | The date class |
| `console.h` | Clear-screen and pause helpers for each OS |
