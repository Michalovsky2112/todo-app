#pragma once

#include <iostream>
#include <vector>
#include <string>

struct Task { // Structure representing a task
    unsigned int id; // Unique identifier for the task, continuously incremented to avoid duplicates
    std::string name; // Name of the task
    std::string dueDate; // Due date of the task in YYYY-MM-DD format
    bool completed; // Completion status of the task
};

void printTask(const Task& task); // Function to print a task
Task makeTask(unsigned int id, std::string name, int year, int month, int day); // Function to format and prepare to write a new task

