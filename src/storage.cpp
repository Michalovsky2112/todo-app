#include <fstream>
#include <vector>
#include <string>
#include <cstdio>
#include <iostream>
#include <sstream>

#include "storage.hpp"
#include "task.hpp"

int lastID = 0; 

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

// Function to read the first segment of the last line from a file
int readLastID(const std::string& filename) {
    std::ifstream file(filename, std::ios::ate); // Open at the end
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file." << std::endl;
        return -1; // Return -1 if the file cannot be opened
    }

    std::streampos fileSize = file.tellg();
    if (fileSize == 0) {
        std::cerr << "Error: File is empty." << std::endl;
        return -2; // Return -2 if the file is empty
    }

    std::string line;
    char ch;

    // Seek backwards to find the beginning of the last line
    bool foundNewline = false;
    for (std::streamoff i = 1; i <= fileSize; ++i) {
        file.seekg(-i, std::ios::end);
        file.get(ch);

        if (ch == '\n' && i != 1) { // Found a newline but not at the end of the file
            foundNewline = true;
            break;
        }
    }

    // If no newline was found, set to the beginning of the file
    if (!foundNewline) {
        file.seekg(0, std::ios::beg);
    }

    // Read the last line
    std::getline(file, line);

    // Extract the first segment (up to the first space)
    size_t spacePos = line.find(' ');
    if (spacePos != std::string::npos) {
        return std::stoi(line.substr(0, spacePos)); // Convert to integer and return
    }
    return -3; // Return -3 if no space is found
}

void deleteTask(const std::string &filename, std::string nameToDelete) { // Delete a task from the file by name
    std::ifstream inFile(filename);
    std::ofstream outFile ("temp.txt");

    if (!inFile || !outFile) {
        std::cerr << "File open error.\n";
        return;
    }

    std::string line;
    bool lineFound = false;

    while (std::getline(inFile, line)) {
        if (line == nameToDelete) {
            lineFound = true; // Line found, skipping it
            continue; // Skip the line you want to delete
        }
        outFile << line << std::endl; // Write remaining lines to temp file
    }

    inFile.close();  // Close the original file
    outFile.close();   // Close the temporary file

    if (lineFound) {
        // If the line was found and deleted, replace the original file
        std::remove(filename.c_str());  // Delete the original file
        std::rename("temp.txt", filename.c_str()); // Rename temp file to original file name
        std::cout << "Line deleted successfully!" << std::endl;
    } else {
        std::remove("temp.txt"); // Remove temp file if no line was deleted
        std::cout << "Line not found!" << std::endl;
    }
}

