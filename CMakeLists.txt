cmake_minimum_required(VERSION 3.14)
project(lab4_forward_list LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_SOURCE_DIR}/include)

add_subdirectory(gtest)
add_subdirectory(samples)
add_subdirectory(test)