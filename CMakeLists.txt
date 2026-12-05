cmake_minimum_required(VERSION 3.20)
project(hungry-bars CXX)

add_executable(main main.cpp src/Monitor.cpp)
target_include_directories(main PRIVATE include)

