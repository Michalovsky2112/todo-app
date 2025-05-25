#pragma once

#include <string>

class App {
public:
    App();
    void run();
private:
    void add();

    static constexpr const char* VERSION = "v1.2.3";

    std::string MOTD;

};
