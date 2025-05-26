#pragma once

#include <string>

class App {
public:
    App();
    void run();
private:
    void printHelp();

    static constexpr const char* VERSION = "1.0.0";
    static constexpr const char* TASKFILE = "tasks.txt";
    unsigned long long LAST_ID; 

    std::string MOTD;

};
