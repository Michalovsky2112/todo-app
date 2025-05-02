#include <fstream>
#include <vector>
#include <string>
#include <iostream>

#include "storage.hpp"
#include "task.hpp"

std::vector <Task> loadTasks(const std::string &filename){ // Load tasks from a file
    std::ifstream taskFile (filename);
    if (!taskFile.is_open()){ // Check if the file is open
        std::cerr << "Error opening file: " <<filename << std::endl; // Print error message
        return {};  // Return an empty vector if the file cannot be opened
    }
    std::vector <Task> tasks;
    Task tempTask;
    while (taskFile >> tempTask.id >> tempTask.name >> tempTask.dueDate >> tempTask.completed){
        tasks.push_back(tempTask); // Read tasks from the file and add them to the vector
    }
    taskFile.close(); // Close the file
    return tasks;   // Return the vector of tasks
}

void saveTasks (const std::string &filename, const std::vector <Task> &tasks){ // Save tasks to a file

    std::fstream taskFile (filename, std::ios::app);
    if (!taskFile.is_open()){ // Check if the file is open
        std::cerr << "Error opening file: " << filename << std::endl; // Print error message
        return; // Return if the file cannot be opened
    }
    for (const auto &task : tasks){ // Iterate through the vector of tasks
        taskFile << task.id << ' ' << task.name << ' ' << task.dueDate << ' ' << task.completed << '\n'; // Write each task to the file
    }
    taskFile.close(); // Close the file
}
