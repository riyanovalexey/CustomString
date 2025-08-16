cmake_minimum_required(VERSION 3.10)

project(CustomString VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CustomString 
    src/main.cpp
    src/String.cpp
    include/String.h
)