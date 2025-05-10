#pragma once

#include <fstream>
#include <vector>
#include <string>
#include <iostream>

#include "task.hpp"

extern int lastID; // Global variable to keep track of the last used task ID


std::vector<Task> loadTasks(const std::string &filename); // Load tasks from a file

void saveTasks(const std::string &filename, const std::vector<Task> &tasks); // Save tasks to a file

int readLastID(const std::string &filename); // Read the last task ID from a file

void deleteTask(const std::string &filename, std::string nameToDelete); // Delete a task from the file

