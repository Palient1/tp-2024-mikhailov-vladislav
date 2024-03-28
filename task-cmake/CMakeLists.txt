cmake_minimum_required(VERSION 3.11)

project(train_your_dragon)

set(CMAKE_C_STANDARD  17)
set(CMAKE_CXX_STANDARD 17)
message(STATUS "C standard ${CMAKE_C_STANDARD}")
message(STATUS "C++ standard ${CMAKE_CXX_STANDARD}")

set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/results)

set(
        SOURCES ${CMAKE_SOURCE_DIR}/train/trench.cpp train/train.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/icy/blue_dragon.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/icy/blue_dragon.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/fury/toothless.c
        ${CMAKE_SOURCE_DIR}/drachenland/fiery/orange_dragon.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/fiery/red_dragon.cpp
        #${CMAKE_SOURCE_DIR}/arena/battle.cpp
)
add_executable(train ${SOURCES})

target_include_directories(
        train PUBLIC
        ${CMAKE_SOURCE_DIR}/utils
        ${CMAKE_SOURCE_DIR}/drachenland/fiery
        ${CMAKE_SOURCE_DIR}/drachenland/icy
        ${CMAKE_SOURCE_DIR}/drachenland/fury
)