
cmake_minimum_required(VERSION 3.25)

project(minigit
    VERSION 0.1.0
    DESCRIPTION "A Git implementation written in C++23"
    LANGUAGES CXX
)

include(FetchContent)
include(CTest)

# C++ configuration
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(
    ENABLE_SANITIZERS
    "Enable AddressSanitizer and UndefinedBehaviorSanitizer"
    OFF
)

option(
    PROJECT_WARNINGS_AS_ERRORS
    "Treat compiler warnings as errors"
    OFF
)

option(
    ENABLE_CLANG_TIDY
    "Enable clang-tidy"
    OFF
)

# Shared compiler options
add_library(project_options INTERFACE)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(project_options INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
        -Wshadow
        -Wformat=2
    )

    if(PROJECT_WARNINGS_AS_ERRORS)
        target_compile_options(project_options INTERFACE
            -Werror
        )
    endif()
endif()

# Sanitizers
if(ENABLE_SANITIZERS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(project_options INTERFACE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )

        target_link_options(project_options INTERFACE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )
    else()
        message(FATAL_ERROR
            "ENABLE_SANITIZERS requires Clang or GCC"
        )
    endif()
endif()

# clang-tidy
if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY clang-tidy REQUIRED)

    set(CMAKE_CXX_CLANG_TIDY
        "${CLANG_TIDY}"
    )
endif()

# Minigit library
add_library(minigit_lib
    src/commands/init.cpp
)

target_include_directories(minigit_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(minigit_lib
    PUBLIC
        project_options
)

# Minigit executable
add_executable(minigit
    src/main.cpp
)

target_link_libraries(minigit
    PRIVATE
        minigit_lib
        project_options
)

# Testing
if(BUILD_TESTING)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.8.1
        GIT_SHALLOW TRUE
    )

    FetchContent_MakeAvailable(Catch2)

    add_executable(minigit_tests
        tests/init_test.cpp
    )

    target_link_libraries(minigit_tests
        PRIVATE
            minigit_lib
            Catch2::Catch2WithMain
            project_options
    )

    include(Catch)

    catch_discover_tests(minigit_tests)
endif()

