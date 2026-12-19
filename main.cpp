#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <filesystem>
#include "console.h"
#include "nlohmann/json.hpp"
#include "tasks.h"

using json = nlohmann::json;

int read_int(int min, int max, const std::string& retry_message)
{
    int value{};
    while (true)
    {
        if (std::cin >> value && value >= min && value <= max)
        {
            return value;
        }
        if (std::cin.eof())
        {
            std::exit(0);
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << retry_message;
    }
}

void save_tasks_to_json(const std::vector<tasks> &tasks_list)
{
    std::ofstream output("data.json.tmp");
    if (output.is_open())
    {
        nlohmann::json j(tasks_list);
        output << std::setw(4) << j << std::endl;
        output.close();

        std::error_code ec;
        std::filesystem::rename("data.json.tmp", "data.json", ec);
        if (ec)
        {
            std::cerr << "Error saving 'data.json': " << ec.message() << std::endl;
        }
    }
    else
    {
        std::cerr << "Error opening 'data.json' for writing" << std::endl;
    }
}

void load_tasks_from_json(std::vector<tasks> &tasks_list)
{
    std::ifstream input("data.json");
    if (input.is_open())
    {
        try
        {
            nlohmann::json loaded_json;
            input >> loaded_json;
            input.close();

            tasks_list.clear();
            for (const auto &element : loaded_json)
            {
                tasks task;
                element.get_to(task);
                tasks_list.push_back(task);
            }
        }
        catch (const nlohmann::json::exception &)
        {

            input.close();
            tasks_list.clear();
            std::error_code ec;
            std::filesystem::rename("data.json", "data_damaged.json", ec);

            clear_screen();
            std::cout << "Your saved tasks file was damaged and could not be read.\n"
                      << "A copy was kept as 'data_damaged.json'. Starting with an empty list.\n\n";
            pause_screen(false);

            save_tasks_to_json(tasks_list);
        }
    }
    else
    {
        save_tasks_to_json(tasks_list);
    }
}

int get_longest_name_length(const std::vector<tasks>& list)
{
    int length{0};

    for (int c{0}; c < list.size(); c++)
    {

        if (list[c].get_name().length() > length)
        {
            length = list[c].get_name().length();
        }
    }

    return length;
}

bool check_empty_list(const std::vector<tasks>& list)
{

    if (list.size() == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void draw_list(const std::vector<tasks>& list)
{
    clear_screen();

    if (check_empty_list(list))
    {

        std::cout << "you have no tasks to do.\n\n";
        pause_screen();
    }
    else
    {

        int longest_name_length{get_longest_name_length(list)};

        std::cout << "|   Num   " << '|' << "    Status           " << '|' << "    " << "Name";
        if (longest_name_length > 4)
        {
            for (int c{0}; c < longest_name_length - 4; c++)
            {

                std::cout << ' ';
            }

            std::cout << "     |";
        }
        else
        {

            std::cout << "    |";
        }

        std::cout << "    Date    \n\n";

        for (int c{0}; c < list.size(); c++)
        {

            if (c + 1 < 10)
            {
                std::cout << "|    " << c + 1 << "    " << '|';
            }
            else if (c + 1 >= 10 && c + 1 < 100)
            {
                std::cout << "|    " << c + 1 << "   " << '|';
            }
            else
            {
                std::cout << "|    " << c + 1 << "  " << '|';
            }

            if (list[c].is_complete())
            {
                std::cout << "    " << "completed" << "    " << "    " << '|';
            }
            else
            {
                std::cout << "    " << "not completed" << "    " << '|';
            }

            std::cout << "    " << list[c].get_name();

            if (longest_name_length > 4)
            {
                for (int i{0}; i < longest_name_length - list[c].get_name().length(); i++)
                {
                    std::cout << ' ';
                }
            }
            else
            {

                for (int i{0}; i < longest_name_length - list[c].get_name().length(); i++)
                {

                    std::cout << ' ';
                }
            }

            std::cout << "     " << '|' << "    ";
            list[c].display_implementation_date();
            std::cout << '\n';
        }
    }
}

void show_description(const std::vector<tasks>& list, int choice)
{

    clear_screen();

    list[choice - 1].display_description();

    pause_screen();
}

void view_tasks(std::vector<tasks> &tasks_list)
{
    int choice1{0}, choice2{0};
    do
    {
        draw_list(tasks_list);
        if (check_empty_list(tasks_list))
        {

            break;
        }

        if (!check_empty_list(tasks_list))
        {

            std::cout << "\nwhat do you want to do? \n1- read the description of one of the tasks \n2- change a task state to completed or to not completed \n3- go back to main menu \nchoose by number: ";
            choice1 = read_int(1, 3, "Please choose 1, 2 or 3: ");

            switch (choice1)
            {
            case 1:
                std::cout << "\nenter the number of the task that you want to see its description: ";
                choice2 = read_int(1, static_cast<int>(tasks_list.size()), "There is no task with this number, try again: ");

                show_description(tasks_list, choice2);
                break;

            case 2:
                clear_screen();
                draw_list(tasks_list);
                std::cout << "\nenter the number of the task that you want to change its completion state: ";
                choice2 = read_int(1, static_cast<int>(tasks_list.size()), "There is no task with this number, try again: ");

                tasks_list[choice2 - 1].change_completion_state();

                save_tasks_to_json(tasks_list);

                break;
            }
        }

    } while (choice1 != 3);

    choice2 = 0;
    std::cout << '\n';
}

void add_task(std::vector<tasks> &list)
{

    clear_screen();

    std::string temp_name{};
    std::cout << "enter the name of the task: ";
    std::getline(std::cin >> std::ws, temp_name);

    clear_screen();
    std::string temp_description{"no_description"};
    std::cout << "do you want to add a description to your task? \n1- Yes \n2- No \n(choose by number): ";
    int decision = read_int(1, 2, "Please choose 1 or 2: ");

    if (decision == 1)
    {
        clear_screen();
        std::cout << "write down the task description:\n";
        std::getline(std::cin >> std::ws, temp_description);
    }

    int temp_year{};
    int temp_month{};
    int temp_day{};

    clear_screen();
    std::cout << "now add the date that you aim to achieve your task in \nfirst the year: ";
    temp_year = read_int(1900, 2100, "Year must be 1900 to 2100, try again: ");

    clear_screen();
    std::cout << "now the month: ";
    temp_month = read_int(1, 12, "Month must be 1 to 12, try again: ");

    clear_screen();
    std::cout << "finally the day: ";
    temp_day = read_int(1, 31, "Day must be 1 to 31, try again: ");

    date temp_date(temp_year, temp_month, temp_day);

    tasks temp_task(temp_name, temp_description, temp_date);

    list.push_back(temp_task);
    save_tasks_to_json(list);

    clear_screen();
    std::cout << "the task has been added successfully\n";
    pause_screen();
}

void remove_task(std::vector<tasks> &list)
{

    int choice{0}, index{-1};

    draw_list(list);

    std::cout << "\nwhat do you want to do?\n \n1- delete a specific task \n2- delete all completed tasks \n3- return to main menu \n\nenter the number of your choice: ";
    choice = read_int(1, 3, "Please choose 1, 2 or 3: ");

    switch (choice)
    {

    case 1:

        clear_screen();

        draw_list(list);
        std::cout << "\nenter the number of the task that you want to delete: ";
        index = read_int(1, static_cast<int>(list.size()), "There is no task with this number, try again: ");

        list.erase(list.begin() + index - 1);
        save_tasks_to_json(list);
        break;

    case 2:

        list.erase(std::remove_if(list.begin(), list.end(),
                                  [](tasks &t)
                                  { return t.is_complete(); }),
                   list.end());

        save_tasks_to_json(list);

        break;
    }
}

int main()
{

    std::vector<tasks> tasks_list{};

    load_tasks_from_json(tasks_list);

    int choice{0};

    do
    {
        clear_screen();
        std::cout << "1- see my tasks \n2- add a new task \n3- delete a task \n4- exit the program \nenter the number of the operation that you want to do: ";
        choice = read_int(1, 4, "Please choose 1 to 4: ");

        switch (choice)
        {

        case 1: // showing tasks list

            view_tasks(tasks_list);
            choice = 0;
            break;

        case 2: // add new tasks.

            add_task(tasks_list);

            break;

        case 3: // remove a task.

            if (check_empty_list(tasks_list) == true)
            {

                clear_screen();
                std::cout << "there are no tasks to delete!\n\n";
                pause_screen();
                break;
            }
            remove_task(tasks_list);
            break;
        }

    } while (choice != 4);

    save_tasks_to_json(tasks_list);

    return 0;
}