cmake_minimum_required(VERSION 3.11)

project(train_your_dragon)

set(CMAKE_C_STANDARD  17)
set(CMAKE_CXX_STANDARD 17)
message(STATUS "C standard ${CMAKE_C_STANDARD}")
message(STATUS "C++ standard ${CMAKE_CXX_STANDARD}")

SET(CMAKE_C_COMPILER gcc)
SET(CMAKE_CXX_COMPILER g++)
add_compile_options(-pthread)
if(DAY)
  ADD_COMPILE_OPTIONS(-Dday)
endif()
if(NIGHT)
  ADD_COMPILE_OPTIONS(COMPILE_FLAGS -Dnight)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/results)

file(DOWNLOAD https://raw.githubusercontent.com/libevent/libevent/master/cmake/CodeCoverage.cmake
        ${CMAKE_SOURCE_DIR}/cmake/CodeCoverage.cmake)
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)
include(${CMAKE_SOURCE_DIR}/cmake/CodeCoverage.cmake)
set(CMAKE_CXX_FLAGS "-g -O0 -fprofile-arcs -ftest-coverage")
set(CMAKE_C_FLAGS "-g -O0 -fprofile-arcs -ftest-coverage")
SETUP_TARGET_FOR_COVERAGE(coverage test ${CMAKE_SOURCE_DIR}/coverage)

set(
        SOURCES ${CMAKE_SOURCE_DIR}/train/trench.cpp train/train.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/icy/blue_dragon.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/icy/blue_dragon.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/fury/toothless.c
        ${CMAKE_SOURCE_DIR}/drachenland/fiery/orange_dragon.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/fiery/red_dragon.cpp
)
add_executable(train ${SOURCES})

target_include_directories(
        train PUBLIC
        ${CMAKE_SOURCE_DIR}/utils
        ${CMAKE_SOURCE_DIR}/drachenland/fiery
        ${CMAKE_SOURCE_DIR}/drachenland/icy
        ${CMAKE_SOURCE_DIR}/drachenland/fury
)

add_custom_target(
        lint ALL
        COMMAND python3 ${CMAKE_SOURCE_DIR}/utils/includeLint.py -d${CMAKE_SOURCE_DIR}
)


add_executable(test ${CMAKE_SOURCE_DIR}/arena/battle.cpp)
target_include_directories(
        test PUBLIC
        ${CMAKE_SOURCE_DIR}/drachenland/fiery
        ${CMAKE_SOURCE_DIR}/drachenland/icy
        ${CMAKE_SOURCE_DIR}/drachenland/fury
)
