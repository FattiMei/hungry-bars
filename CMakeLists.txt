cmake_minimum_required(VERSION 3.20)
project(hungry-bars CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_executable(main main.cpp src/Monitor.cpp)
target_include_directories(main PRIVATE include)

