#include <task.hpp>

#include <iostream>


int main() {
    Task task1;
    // task1.id = 1;
    // task1.name = "Task 1";
    // task1.dueDate = "2023-10-01";
    // task1.completed = true;
    task1 = makeTask(1, "Task 1", 2023, 10, 1); // Create a task using the makeTask function
    printTask(task1);
    return 0;
}