cmake_minimum_required(VERSION 3.11)

project(train_your_dragon)

set(CMAKE_C_STANDARD  17)
set(CMAKE_CXX_STANDARD 17)
message(STATUS "C standard ${CMAKE_C_STANDARD}")
message(STATUS "C++ standard ${CMAKE_CXX_STANDARD}")


# Sets compilers and their options
SET(CMAKE_C_COMPILER gcc)
SET(CMAKE_CXX_COMPILER g++)
add_compile_options(-pthread)
if(DAY)
  add_compile_options(-Dday)
endif()
if(NIGHT)
  add_compile_options(-Dnight)
endif()
message(STATUS "Compilers set")

# Includes GTest
find_package(GTest)
message(STATUS "GTest included")
enable_testing()

# Sets output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/results)


# Downloads module and includes it
file(DOWNLOAD https://raw.githubusercontent.com/libevent/libevent/master/cmake/CodeCoverage.cmake
        ${CMAKE_SOURCE_DIR}/cmake/CodeCoverage.cmake)
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)
include(${CMAKE_SOURCE_DIR}/cmake/CodeCoverage.cmake)
message(STATUS "Module downloaded and set")

add_executable(
        train
        ${CMAKE_SOURCE_DIR}/train/trench.cpp
        ${CMAKE_SOURCE_DIR}/train/train.cpp
)

add_custom_target(
        lint ALL
        COMMAND python3 ${CMAKE_SOURCE_DIR}/utils/includeLint.py -d${CMAKE_SOURCE_DIR}
        COMMENT "Executing linter"
)

add_executable(
        tests
        ${CMAKE_SOURCE_DIR}/arena/battle.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/icy/blue_dragon.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/icy/blue_dragon.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/fury/toothless.c
        ${CMAKE_SOURCE_DIR}/drachenland/fiery/orange_dragon.cpp
        ${CMAKE_SOURCE_DIR}/drachenland/fiery/red_dragon.cpp
)

target_include_directories(
        tests PUBLIC
        ${CMAKE_SOURCE_DIR}/drachenland/fiery
        ${CMAKE_SOURCE_DIR}/drachenland/icy
        ${CMAKE_SOURCE_DIR}/drachenland/fury
        ${CMAKE_SOURCE_DIR}/utils
)

target_link_libraries(
        tests PUBLIC
        gtest
        gtest_main
)

# Tests coverage
set(CMAKE_CXX_FLAGS "-g -O0 -fprofile-arcs -ftest-coverage")
set(CMAKE_C_FLAGS "-g -O0 -fprofile-arcs -ftest-coverage")
SETUP_TARGET_FOR_COVERAGE(coverage tests coverage)
add_custom_command(
        TARGET coverage
        POST_BUILD
        COMMAND mv ${CMAKE_BINARY_DIR}/coverage ${CMAKE_SOURCE_DIR}
)
message(STATUS "Tests covered")

add_custom_target(
        clear
        COMMAND rm -rf ${CMAKE_SOURCE_DIR}/${BUILD_SOURCE_DIR}
        COMMAND rm ${CMAKE_SOURCE_DIR}/cmake/CmakeCoverage.cmake
        COMMAND rm -rf ${CMAKE_SOURCE_DIR}/coverage
        if(EXISTS ${CMAKE_SOURCE_DIR}/results)
          COMMAND rm -rf ${CMAKE_SOURCE_DIR}/results
        endif()
)
