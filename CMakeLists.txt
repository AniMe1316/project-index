cmake_minimum_required(VERSION 3.10)
project(CourseDesignsCPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(banker_deadlock   01-banker-deadlock/src/main.cpp)
add_executable(score_management  03-score-management/src/main.cpp)
add_executable(student_registry  04-student-registry/src/main.cpp)
