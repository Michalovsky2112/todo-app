#include "app.hpp"
#include "task.hpp"

#include <iostream>
#include <sstream>
#include <string>



App::App() {
    MOTD = std::string("TODO APP/tv.") + App::VERSION;

}

void App::run (){
    std::cout << MOTD << '\n';
    
    bool run = true;
    do {
        std::string promptLine;

        std::getline (std::cin, promptLine);
        
        std::stringstream iss;
        iss << promptLine;

        std::string command;
        if (!(iss >> command)){
            std::cerr << "Command not found. WHAT???\n";
        }
        if (command == "add"){
            std::string name;
            std::string due_date;

            if (!(iss >> name)){
                std::cerr << "Task name not given.\n";
                continue;
            }else{
                if (iss >> due_date){

                }
            }
        }

    }
    
}

void App::add(){

}