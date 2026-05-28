cmake_minimum_required(VERSION 3.14)
project(LibraryManagementSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SRC_FILES "src/*.cpp")
list(APPEND SRC_FILES src/UserUtils.cpp)
file(GLOB_RECURSE HEADER_FILES "include/*.h")

add_executable(LibrarySystem main.cpp ${SRC_FILES} ${HEADER_FILES})
target_include_directories(LibrarySystem PRIVATE include)

# Test target using local catch.hpp
file(GLOB_RECURSE TEST_FILES "test/*.cpp")
add_executable(Tests ${TEST_FILES} ${SRC_FILES})
target_include_directories(Tests PRIVATE include)
