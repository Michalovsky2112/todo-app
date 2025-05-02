#pragma once

#include <fstream>
#include <vector>
#include <string>
#include <iostream>

#include "task.hpp"

std::vector<Task> loadTasks(const std::string &filename); // Load tasks from a file
void saveTasks (const std::string &filename, const std::vector<Task> $tasks); // Save tasks to a file


