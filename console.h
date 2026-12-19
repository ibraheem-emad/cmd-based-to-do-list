#pragma once
#include <iostream>
#include <limits>
#include <cstdlib>


inline void clear_screen()
{
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[H" << std::flush;
#endif
}

inline void pause_screen(bool skip_leftover_line = true)
{
#ifdef _WIN32
    (void)skip_leftover_line;
    std::system("pause");
#else
    std::cout << "Press Enter to continue..." << std::flush;
    if (skip_leftover_line)
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.get();
#endif
}
