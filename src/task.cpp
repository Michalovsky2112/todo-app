#include "task.hpp"

#include <iostream>
#include <vector>
#include <string>

void printTask(const Task& task) { // Function to print a task
    // Print the task details in a formatted way
    // The task is printed with its completion status, ID, name, and due date
    // The completion status is represented as 'x' for completed and ' ' for not completed
    // The task ID is printed in parentheses, followed by the task name and due date
    // The due date is printed in the format "due: YYYY-MM-DD"
    // The task name is printed with a tab character for better alignment

    std::cout << "[" << (task.completed ? "x" : " ") << "] (" 
        << task.id << ") "
        << task.name
        << "\t\t(due: " << task.dueDate << ")\n";
}

Task makeTask (unsigned int id, std::string name, int year, int month, int day) { // Function to format and prepare to write a new task
    Task task; // create task object
    task.id = id; // Assign the ID to the task
    task.name = name; // Assign the name to the task
    // Format the due date as a string in the format "YYYY-MM-DD"
    std:: string date = std::to_string(year) + "-" +
        (month < 10 ? "0" : "") + std::to_string(month) + "-" +
        (day < 10 ? "0" : "") + std::to_string(day);
    task.dueDate = date; // Assign the formatted date to the task
    task.completed = false; // Set the task as not completed
    
    // The task is initialized with the provided ID, name, and due date
    // The completion status is set to false by default
    // The due date is formatted as a string in the format "YYYY-MM-DD"
    // The task ID is assigned to the task object
    // The task name is assigned to the task object

    return task; // Return the created Task object
}




