#include "app.hpp"
#include "task.hpp"
#include "storage.hpp"

#include <iostream>
#include <sstream>
#include <string>

App::App()
{
    MOTD = std::string("TODO APP/tv.") + App::VERSION;
}

void App::run()
{
    std::cout << MOTD << '\n';

    bool run = true;
    do
    {
        unsigned long long *last_temp = new unsigned long long(readLastID(TASKFILE));
        if (*last_temp < 0)
        {
            std::cerr << std::string("There has been a problem opening: ") + TASKFILE + '\n';
            std::cerr << "Problem code: " + *last_temp << std::endl;
            delete last_temp;
            return;
        }
        LAST_ID = *last_temp;
        delete last_temp;
        std::string promptLine;

        std::cout << ">>> ";

        std::getline(std::cin, promptLine);

        std::stringstream iss;
        iss << promptLine;

        std::string command;
        if (!(iss >> command))
        {
            std::cerr << "Command not found. WHAT???\n";
        }
        else if (command == "add")
        {
            std::string name;
            std::string due_date;

            if (!(iss >> name))
            {
                std::cerr << "Task name not given.\n";
                continue;
            }
            else
            {
                if (iss >> due_date)
                {
                    saveTask(TASKFILE, makeTask(LAST_ID + 1, name, stoi(due_date.substr(0, 4)), stoi(due_date.substr(5, 2)), stoi(due_date.substr(8, 2))));
                    std::cout << "Succesfully saved task!\n";
                }
                else{
                    saveTask(TASKFILE, makeTask(LAST_ID + 1, name, 9999, 99, 99));
                    std::cout << "Succesfully saved task with no due date!\n";
                }
            }
        } else if (command == "list"){
            std::string mode;
            iss >> mode;
            if (mode.size() != 0){
                printTasks(TASKFILE, mode);
            }else{
                printTasks(TASKFILE);
            }
        }
        else if (command == "delete"){
            std::string name;
            if (iss >> name){
                deleteTask(TASKFILE, name);
            }
            else{
                std::cerr << "Missing task name.\n";
            }
        }
        else if (command == "done"){
            std::string name;
            if (iss >> name){
                markTaskDone(TASKFILE, name);
            }
        }
        else if (command == "help"){
            printHelp();
        }
        else if (command == "version"){
            std::cout << "TODO APP - version " << VERSION << "\n";
        }
        else if (command == "exit"){
            run = false;
        }
        else{
            std::cerr << "Unknown command. Try \"help\" for list of all commands.\n";
        }

    } while (run);
}

void App::printHelp() {
    std::cout <<
        "TODO APP - Commands Help\n\n"
        "add <TaskName> [DueDate]      Add a new task with optional due date (format: YYYY-MM-DD)\n"
        "remove <TaskName>             Remove a task by name\n"
        "done <TaskName>               Mark a task as done\n"
        "list all                     List all tasks\n"
        "list done                    List tasks marked as done\n"
        "list notdone                 List tasks not done yet\n"
        "list past-due                List tasks past their due date\n"
        "list due-tom                 List tasks due tomorrow\n"
        "help                         Show this help message\n"
        "version                      Show app version\n"
        "exit                         Exit the application\n"
        << std::endl;
}