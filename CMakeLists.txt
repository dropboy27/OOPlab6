cmake_minimum_required(VERSION 3.20)
project(lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

add_compile_options(-Wall -Wextra -Wpedantic -fsanitize=address,undefined -fno-omit-frame-pointer)
add_link_options(-fsanitize=address,undefined)

add_library(cinema STATIC
    src/pass.cpp
    src/monthly_pass.cpp
    src/yearly_pass.cpp
    src/criterion.cpp
    src/cinema_commands.cpp
    src/cinema_queries.cpp
    src/registry.cpp
)
target_include_directories(cinema PUBLIC include)

add_executable(lab6
    src/main.cpp
    src/menu.cpp
)
target_link_libraries(lab6 PRIVATE cinema)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.15.2
)
FetchContent_MakeAvailable(googletest)

add_executable(lab6_tests tests/test_cinema.cpp)
target_link_libraries(lab6_tests PRIVATE cinema gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(lab6_tests)