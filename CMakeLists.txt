cmake_minimum_required(VERSION 3.25)

project(cli_todo
    VERSION 0.1.0
    DESCRIPTION "A command-line todo application"
    LANGUAGES CXX
)

include(FetchContent)
include(CTest)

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

# Compiler options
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

# Shared application library
add_library(${PROJECT_NAME}_lib
    src/commands/init.cpp
)

target_include_directories(${PROJECT_NAME}_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME}_lib
    PUBLIC
        project_options
)

# CLI application
add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        ${PROJECT_NAME}_lib
)

# Generate CLI run path
file(GENERATE
    OUTPUT "${CMAKE_BINARY_DIR}/run-path.txt"
    CONTENT "$<TARGET_FILE:${PROJECT_NAME}>\n"
)

# Tests
if(BUILD_TESTING)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.8.1
        GIT_SHALLOW TRUE
    )

    FetchContent_MakeAvailable(Catch2)

    add_executable(${PROJECT_NAME}_tests
        tests/init_test.cpp
    )

    target_link_libraries(${PROJECT_NAME}_tests
        PRIVATE
            ${PROJECT_NAME}_lib
            Catch2::Catch2WithMain
    )

    include(Catch)

    catch_discover_tests(
        ${PROJECT_NAME}_tests
        EXTRA_ARGS --verbosity high
    )
endif()
