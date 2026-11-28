cmake_minimum_required(VERSION 3.16)
project(lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(LAB4_COVERAGE "Build with gcov coverage instrumentation" OFF)

add_library(lab4_core STATIC src/student.cpp)
target_include_directories(lab4_core PUBLIC include)
if(MSVC)
    target_compile_options(lab4_core PUBLIC /W4 /utf-8)
else()
    target_compile_options(lab4_core PUBLIC -Wall -Wextra -Wpedantic)
endif()

if(LAB4_COVERAGE AND NOT MSVC)
    target_compile_options(lab4_core PUBLIC -O0 -g --coverage)
    target_link_options(lab4_core PUBLIC --coverage)
endif()

add_executable(lab4 cli/main.cpp)
target_link_libraries(lab4 PRIVATE lab4_core)

# Catch2: берём установленный в системе, иначе скачиваем.
find_package(Catch2 3 QUIET)
if(NOT Catch2_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.2)
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
endif()

add_executable(lab4_tests tests/test1.cpp tests/test2.cpp)
target_link_libraries(lab4_tests PRIVATE lab4_core Catch2::Catch2WithMain)

# Каждый TEST_CASE регистрируется в CTest как отдельный тест.
enable_testing()
include(Catch)
catch_discover_tests(lab4_tests)