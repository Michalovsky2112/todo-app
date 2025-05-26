#pragma once

#include <fstream>
#include <vector>
#include <string>
#include <iostream>

#include "task.hpp"

extern int lastID; // Global variable to keep track of the last used task ID


void printTasks (const std::string &filename, std::string type = "notdone"); // Load tasks from a file

void saveTask (const std::string &filename, Task toSave); // Save tasks to a file

int readLastID (const std::string &filename); // Read the last task ID from a file

void deleteTask (const std::string &filename, const std::string &nameToDelete); // Delete a task from the file

void markTaskDone (const std::string &filename, const std::string& taskName); // Mark the task done

