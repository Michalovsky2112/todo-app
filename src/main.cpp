#include "task.hpp"
#include "storage.hpp"
#include "utils.hpp"
#include "app.hpp"

#include <iostream>
#include <vector>


int main() {
    // std::vector <Task> tasks; // Vector to store tasks
    // // Task task1;
    // // task1.id = 1;
    // // task1.name = "Task 1";
    // // task1.dueDate = "2023-10-01";
    // // task1.completed = true;
    // //tasks.push_back(makeTask(1, "Task 1", 2023, 10, 1)); // Create a task using the makeTask function
    // //saveTasks("tasks.txt", tasks); // Save the task to a file
    // std::vector <Task> loadedTasks = loadTasks("tasks.txt"); // Load tasks from the file
    // for (const auto &task : loadedTasks) { // Iterate through the loaded tasks
    //     printTask(task); // Print each task using the printTask function
    // }
    // updateLastID("tasks.txt"); // Update the last ID in the file
    // std::cout << "Last ID: " << lastID << std::endl; // Print the last ID
    // deleteTask("tasks.txt", "Task1");
    // loadTasks("tasks.txt"); // Load tasks from the file
    // for (const auto &task : loadedTasks) { // Iterate through the loaded tasks
    //     printTask(task); // Print each task using the printTask function
    // }
    // return 0;

    App app;
    app.run();
    return 0;
}