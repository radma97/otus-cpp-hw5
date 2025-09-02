cmake_minimum_required(VERSION 3.5)

project(homework5)

add_executable(statistics statistics.hpp main.cpp)
set_target_properties(statistics PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
