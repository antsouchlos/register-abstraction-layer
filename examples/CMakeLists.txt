cmake_minimum_required(VERSION 3.1)

project(ral_examples)

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif (NOT CMAKE_BUILD_TYPE)


include_directories(../include)

add_executable(RegisterValue RegisterValue/main.cpp)

