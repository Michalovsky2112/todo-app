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

void printTasks(const std::string &filename, std::string type = "notdone")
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
    std::chrono::year_month_day ymd{today_days};

    // Format to YYYY-MM-DD string
    std::string today_str = std::format("{:%F}", ymd); // %F = ISO 8601 (YYYY-MM-DD)

    while (taskFile >> tempTask.id >> tempTask.name >> tempTask.dueDate >> tempTask.completed)
    {
        if (type == "all")
        {
            printTask(tempTask);
        }
        else if (type == "due")
        {
            if (tempTask.dueDate == today_str)
                printTask(tempTask);
        }
        else if (type == "notdone")
        {
            if (!tempTask.completed)
            {
                printTask(tempTask);
            }
        }
        else if (type == "done")
        {
            if (tempTask.completed)
            {
                printTask(tempTask);
            }
        }
        else if (type == "due-tom")
        {
            std::chrono::year_month_day tomorrow = std::chrono::year_month_day{today_days + std::chrono::days{1}};
            std::string tomorrow_str = std::format("{:%F}", tomorrow);
            if (tempTask.dueDate == tomorrow_str)
            {
                printTask(tempTask);
            }
        }
        else if (type == "past-due")
        {
            if (tempTask.dueDate > today_str)
            {
                printTask(tempTask);
            }
        }
        else if (type == "help")        // The help message
        {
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
    taskFile.close(); // Close the file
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
        std::cerr << "Error: File is empty." << std::endl;
        return -2; // Return -2 if the file is empty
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

void deleteTask(const std::string &filename, std::string nameToDelete)
{ // Delete a task from the file by name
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
        if (line == nameToDelete)
        {
            lineFound = true; // Line found, skipping it
            continue;         // Skip the line you want to delete
        }
        outFile << line << std::endl; // Write remaining lines to temp file
    }

    inFile.close();  // Close the original file
    outFile.close(); // Close the temporary file

    if (lineFound)
    {
        // If the line was found and deleted, replace the original file
        std::remove(filename.c_str());             // Delete the original file
        std::rename("temp.txt", filename.c_str()); // Rename temp file to original file name
        std::cout << "Line deleted successfully!" << std::endl;
    }
    else
    {
        std::remove("temp.txt"); // Remove temp file if no line was deleted
        std::cout << "Line not found!" << std::endl;
    }
}
