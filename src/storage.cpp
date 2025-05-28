#include <fstream>
#include <vector>
#include <string>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <chrono>
#include <format>

#include "storage.hpp"
#include "task.hpp"

int lastID = 0;

void printTasks(const std::string &filename, std::string type)
{ // Load tasks from a file
    std::ifstream taskFile(filename);
    if (!taskFile.is_open())
    {                                                                 // Check if the file is open
        std::cerr << "Error opening file: " << filename << std::endl; // Print error message
        return;                                                       // Return an empty vector if the file cannot be opened
    }
    Task tempTask;

    std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
    std::chrono::sys_days today_days = std::chrono::floor<std::chrono::days>(now);
    // Extracts the current date in YYYY-MM-DD format
    std::chrono::year_month_day ymd{today_days};

    // Format to YYYY-MM-DD string
    std::string today_str = std::format("{:%F}", ymd); // %F = ISO 8601 (YYYY-MM-DD)

    while (taskFile >> tempTask.id >> tempTask.name >> tempTask.dueDate >> tempTask.completed)
    {
        if (type == "all")
        {
            // Prints all tasks
            printTask(tempTask);
        }
        else if (type == "due")
        {
            // Prints tasks due today
            if (tempTask.dueDate == today_str)
                printTask(tempTask);
        }
        else if (type == "notdone")
        {
            // Prints tasks that are not completed
            if (!tempTask.completed)
            {
                printTask(tempTask);
            }
        }
        else if (type == "done")
        {
            // Prints tasks that are completed
            if (tempTask.completed)
            {
                printTask(tempTask);
            }
        }
        else if (type == "due-tom")
        {
            // Prints tasks due tomorrow
            std::chrono::year_month_day tomorrow = std::chrono::year_month_day{today_days + std::chrono::days{1}};
            std::string tomorrow_str = std::format("{:%F}", tomorrow);
            if (tempTask.dueDate == tomorrow_str)
            {
                printTask(tempTask);
            }
        }
        else if (type == "past-due")
        {
            // Prints tasks that are past their due date
            if (tempTask.dueDate > today_str)
            {
                printTask(tempTask);
            }
        }
        else if (type == "help") // The help message
        {
            // Prints available list modes
            std::cout << "Available list modes:" << "all - lists all tasks,\n"
                      << "due - lists tasks due today,\n"
                      << "due-tom - lists tasks due tomorrow,\n"
                      << "past-due - lists all past due tasks,\n"
                      << "done - lists all completed tasks,\n"
                      << "notdone - lists all not yet completed tasks,\n"
                      << "help - shows this message.\n";
        }

        else
        {
            // Handles unknown list modes
            std::cerr << "Specified type not known. Try \"list help\" for all availble modes.\n";
        }
    }
    taskFile.close(); // Close the file
}

void saveTask(const std::string &filename, Task toSave)
{ // Save tasks to a file

    std::fstream taskFile(filename, std::ios::app);
    if (!taskFile.is_open())
    {                                                                 // Check if the file is open
        std::cerr << "Error opening file: " << filename << std::endl; // Print error message
        return;                                                       // Return if the file cannot be opened
    }
    // Iterate through the vector of tasks
    taskFile << toSave.id << ' ' << toSave.name << ' ' << toSave.dueDate << ' ' << toSave.completed << '\n'; // Write each task to the file
    taskFile.close();                                                                                        // Close the file
}

// Function to read the first segment of the last line from a file
int readLastID(const std::string &filename)
{
    std::ifstream file(filename, std::ios::ate); // Open at the end
    if (!file.is_open())
    {
        std::cerr << "Error: Cannot open file." << std::endl;
        return -1; // Return -1 if the file cannot be opened
    }

    std::streampos fileSize = file.tellg();
    if (fileSize == 0)
    {
        // std::cerr << "Error: File is empty." << std::endl;
        return 0; // Return -2 if the file is empty
    }

    std::string line;
    char ch;

    // Seek backwards to find the beginning of the last line
    bool foundNewline = false;
    for (std::streamoff i = 1; i <= fileSize; ++i)
    {
        file.seekg(-i, std::ios::end);
        file.get(ch);

        if (ch == '\n' && i != 1)
        { // Found a newline but not at the end of the file
            foundNewline = true;
            break;
        }
    }

    // If no newline was found, set to the beginning of the file
    if (!foundNewline)
    {
        file.seekg(0, std::ios::beg);
    }

    // Read the last line
    std::getline(file, line);

    // Extract the first segment (up to the first space)
    size_t spacePos = line.find(' ');
    if (spacePos != std::string::npos)
    {
        return std::stoi(line.substr(0, spacePos)); // Convert to integer and return
    }
    return -3; // Return -3 if no space is found
}

void deleteTask(const std::string &filename, const std::string &nameToDelete)
{
    std::ifstream inFile(filename);
    std::ofstream outFile("temp.txt");

    if (!inFile || !outFile)
    {
        std::cerr << "File open error.\n";
        return;
    }

    std::string line;
    bool lineFound = false;

    while (std::getline(inFile, line))
    {
        std::istringstream iss(line);
        int id;
        std::string name;
        std::string dueDate;
        int done;

        if (!(iss >> id >> name >> dueDate >> done))
        {
            // Line format incorrect, write as is
            outFile << line << '\n';
            continue;
        }

        if (name == nameToDelete)
        {
            lineFound = true; // Found the task, skip writing to output (deleting)
            continue;
        }

        // Write the line back if not deleting
        outFile << line << '\n';
    }

    inFile.close();
    outFile.close();

    if (lineFound)
    {
        std::remove(filename.c_str());
        std::rename("temp.txt", filename.c_str());
        std::cout << "Task '" << nameToDelete << "' deleted successfully!" << std::endl;
    }
    else
    {
        std::remove("temp.txt");
        std::cout << "Task '" << nameToDelete << "' not found!" << std::endl;
    }
}

void markTaskDone(const std::string &filename, const std::string &taskName)
{
    std::ifstream inFile(filename);
    if (!inFile.is_open())
    {
        std::cerr << "Error opening file for reading.\n";
        return;
    }
    std::ofstream outFile("temp.txt");
    if (!outFile.is_open())
    {
        std::cerr << "Error opening temp file for writing.\n";
        return;
    }

    std::string line;
    bool found = false;

    while (std::getline(inFile, line))
    {
        std::istringstream iss(line);
        int id;
        std::string name, dueDate;
        int done;

        iss >> id;
        iss >> name; // Read first word of task name

        // If taskName can have spaces, read until dueDate detected (assuming dueDate format YYYY-MM-DD)
        // So read words until next token matches date format
        std::string word;
        while (iss >> word)
        {
            if (word.size() == 10 && word[4] == '-' && word[7] == '-')
            {
                dueDate = word;
                break;
            }
            name += " " + word;
        }

        iss >> done;

        // Now compare names exactly
        if (name == taskName)
        {
            done = 1; // Mark as done
            found = true;
        }

        outFile << id << ' ' << name << ' ' << dueDate << ' ' << done << '\n';
    }

    inFile.close();
    outFile.close();

    if (!found)
    {
        std::cout << "Task '" << taskName << "' not found.\n";
        std::remove("temp.txt"); // clean up temp file
        return;
    }

    // Replace original file with the updated temp file
    std::remove(filename.c_str());
    std::rename("temp.txt", filename.c_str());

    std::cout << "Task '" << taskName << "' marked as done.\n";
}
