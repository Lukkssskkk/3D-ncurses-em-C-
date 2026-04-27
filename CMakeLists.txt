cmake_minimum_required(VERSION 3.10)

project(3d-cpp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Curses REQUIRED)

file(GLOB SOURCES "src/*.cpp")

add_executable(3d-cpp ${SOURCES})

target_link_libraries(3d-cpp PRIVATE ${CURSES_LIBRARIES})
target_include_directories(3d-cpp PRIVATE ${CURSES_INCLUDE_DIRS})