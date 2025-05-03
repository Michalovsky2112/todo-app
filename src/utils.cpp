#include "utils.hpp"
#include "storage.hpp"

#include <iostream>
#include <string>

void updateLastID(const std::string &filename)
{
    int tempID = readLastID(filename);
    if (tempID == -1)
    {
        std::cerr << "Error: Cannot read last ID." << std::endl;
        return; // Return if the last ID cannot be read
    }
    if (tempID == -2)
    {
        std::cerr << "Error: File is empty." << std::endl;
        return; // Return if the file is empty
    }
    if (tempID == -3)
    {
        std::cerr << "Error: No space found." << std::endl;
        return; // Return if the file cannot be opened
    }
    lastID = tempID;
}