cmake_minimum_required(VERSION 3.10)
project(todo_app)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

file(GLOB SOURCES "src/*.cpp")

add_executable(todo ${SOURCES})
