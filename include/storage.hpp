#pragma once

#include <fstream>
#include <vector>
#include <string>
#include <iostream>

#include "task.hpp"

int lastId = 0; // Global variable to keep track of the last used task ID


std::vector<Task> loadTasks(const std::string &filename); // Load tasks from a file
void saveTasks(const std::string &filename, const std::vector<Task> &tasks); // Save tasks to a file


