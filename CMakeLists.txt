cmake_minimum_required(VERSION 3.20)
project(hungry-bars CXX)

add_library(Monitor STATIC)
target_sources(Monitor
	PRIVATE Monitor.cpp
	PUBLIC FILE_SET HEADERS FILES Monitor.hpp
)

add_executable(demo demo.cpp)
target_link_libraries(demo PRIVATE Monitor)

add_subdirectory(tests)

