cmake_minimum_required(VERSION 3.10)
project(LinuxTaskRunner)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add include directory
include_directories(include)

# Find threads library
find_package(Threads REQUIRED)

# Executable
add_executable(task_runner src/main.cpp src/TaskQueue.cpp)
target_link_libraries(task_runner Threads::Threads)
