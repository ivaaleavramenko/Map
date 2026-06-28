cmake_minimum_required(VERSION 3.10)

project(Lab-12)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Компиляция по 98 стандарту
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++98 -Wall -Werror -pedantic -lm")

find_package(GTest REQUIRED)

add_executable(main main.cpp)

target_link_libraries(main GTest::GTest GTest::Main GTest::gmock GTest::gmock_main)

