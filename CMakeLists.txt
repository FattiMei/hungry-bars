cmake_minimum_required(VERSION 3.20)
project(hungry-bars CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_library(Monitor Monitor.cpp)

add_executable(demo demo.cpp)
target_link_libraries(demo PRIVATE Monitor)

