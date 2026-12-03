cmake_minimum_required(VERSION 3.16)
project(CourseProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Test)

add_subdirectory(src)
add_subdirectory(tests)
